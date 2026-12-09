#include "carbon.h"
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

CarbonState carbon = {};

static const SparkConfig *cfgPtr = nullptr;
static time_t nextFetchAt = 0;        // 0 = as soon as the clock is set
static uint16_t retryS = RETRY_MIN_S;

static const char *const LEVEL_NAMES[LEVEL_COUNT] = {
    "very low", "low", "moderate", "high", "very high"
};

const char *levelName(uint8_t level) {
    return level < LEVEL_COUNT ? LEVEL_NAMES[level] : "unknown";
}

static uint8_t levelFromIndex(const char *index) {
    if (!index) return LEVEL_UNKNOWN;
    for (uint8_t i = 0; i < LEVEL_COUNT; i++) {
        if (strcmp(index, LEVEL_NAMES[i]) == 0) return i;
    }
    return LEVEL_UNKNOWN;
}

// "2026-11-29T20:30Z" → UTC epoch seconds (days-from-civil, no timezone involved)
static time_t parseUtc(const char *s) {
    int y, mo, d, h, mi;
    if (!s || sscanf(s, "%d-%d-%dT%d:%dZ", &y, &mo, &d, &h, &mi) != 5) return 0;
    y -= mo <= 2;
    const int era = (y >= 0 ? y : y - 399) / 400;
    const unsigned yoe = (unsigned)(y - era * 400);
    const unsigned doy = (153 * (mo + (mo > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    const long days = (long)era * 146097 + (long)doe - 719468;
    return (time_t)days * 86400 + h * 3600 + mi * 60;
}

static void setError(const char *msg) {
    strncpy(carbon.error, msg, sizeof(carbon.error) - 1);
    carbon.error[sizeof(carbon.error) - 1] = '\0';
}

static bool fetch() {
    const time_t now = time(nullptr);
    struct tm t;
    gmtime_r(&now, &t);
    char from[20];
    strftime(from, sizeof(from), "%Y-%m-%dT%H:%MZ", &t);

    const bool regional = cfgPtr->postcode[0] != '\0';
    String url = "https://api.carbonintensity.org.uk";
    if (regional) {
        url += String("/regional/intensity/") + from + "/fw24h/postcode/" + cfgPtr->postcode;
    } else {
        url += String("/intensity/") + from + "/fw24h";
    }

    // Public, read-only data and nothing sent but a postcode district, so the
    // certificate isn't pinned (it would break whenever the API renews it).
    WiFiClientSecure client;
    client.setInsecure();
    HTTPClient http;
    http.useHTTP10(true);             // no chunked encoding, so the stream parses directly
    http.setConnectTimeout(6000);
    http.setTimeout(8000);
    if (!http.begin(client, url)) {
        setError("could not start the request");
        return false;
    }
    http.addHeader("Accept", "application/json");
    const int code = http.GET();
    if (code != 200) {
        setError(code == 400 && regional ? "postcode not recognised" : "API unavailable");
        Serial.printf("Carbon: HTTP %d for %s\n", code, url.c_str());
        http.end();
        return false;
    }

    // Keep only what the light needs: the regional reply carries a generation
    // mix per slot, ~18KB in all, which the filter drops as it streams.
    JsonDocument filter;
    JsonObject slotFilter;
    if (regional) {
        filter["data"]["shortname"] = true;
        slotFilter = filter["data"]["data"].add<JsonObject>();
    } else {
        slotFilter = filter["data"].add<JsonObject>();
    }
    slotFilter["from"] = true;
    slotFilter["intensity"]["forecast"] = true;
    slotFilter["intensity"]["index"] = true;

    JsonDocument doc;
    const DeserializationError err = deserializeJson(doc, http.getStream(),
                                                     DeserializationOption::Filter(filter));
    http.end();
    if (err) {
        setError("could not read the API's reply");
        Serial.printf("Carbon: JSON %s\n", err.c_str());
        return false;
    }

    JsonArray data = regional ? doc["data"]["data"].as<JsonArray>() : doc["data"].as<JsonArray>();
    uint8_t n = 0;
    for (JsonObject s : data) {
        if (n >= FORECAST_SLOTS) break;
        const time_t f = parseUtc(s["from"]);
        const uint8_t level = levelFromIndex(s["intensity"]["index"]);
        if (!f || level == LEVEL_UNKNOWN) continue;
        carbon.slots[n++] = {f, s["intensity"]["forecast"].as<uint16_t>(), level};
    }
    if (n == 0) {
        setError("no forecast in the API's reply");
        return false;
    }

    carbon.count = n;
    carbon.fetchedAt = now;
    const char *region = regional ? (const char *)doc["data"]["shortname"] : "Great Britain";
    strncpy(carbon.region, region ? region : "Your region", sizeof(carbon.region) - 1);
    carbon.region[sizeof(carbon.region) - 1] = '\0';
    carbon.error[0] = '\0';
    Serial.printf("Carbon: %s, %u g/kWh (%s), %u slots\n", carbon.region,
                  carbon.slots[0].g, levelName(carbon.slots[0].level), n);
    return true;
}

void carbonBegin(const SparkConfig &cfg) {
    cfgPtr = &cfg;
    strncpy(carbon.region, "Great Britain", sizeof(carbon.region) - 1);
}

void carbonRequestRefresh() {
    nextFetchAt = 0;
    retryS = RETRY_MIN_S;
}

bool carbonLoop() {
    const time_t now = time(nullptr);
    if (now < 1700000000) return false;              // clock not set by NTP yet
    if (WiFi.status() != WL_CONNECTED) return false;
    if (nextFetchAt && now < nextFetchAt) return false;

    if (fetch()) {
        retryS = RETRY_MIN_S;
        nextFetchAt = (now / 1800 + 1) * 1800 + FETCH_AFTER_SLOT_S;
        return true;
    }
    nextFetchAt = now + retryS;
    retryS = min<uint16_t>(retryS * 2, RETRY_MAX_S);
    return false;
}

const Slot *carbonCurrent() {
    const time_t now = time(nullptr);
    for (uint8_t i = 0; i < carbon.count; i++) {
        if (now >= carbon.slots[i].from && now < carbon.slots[i].from + 1800) return &carbon.slots[i];
    }
    return nullptr;
}

bool carbonStale() {
    return carbon.fetchedAt == 0 || time(nullptr) - carbon.fetchedAt > STALE_AFTER_S;
}
