#include "web_server.h"
#include "html_pages_gz.h"
#include "persistence.h"
#include "carbon.h"
#include "neon.h"
#include <WebServer.h>
#include <WiFi.h>
#include <Update.h>
#include <ArduinoJson.h>
#include <esp_task_wdt.h>

// The app is open to anyone on the home network, as a lamp's controls are;
// only firmware updates need the OTA password.

static WebServer server(80);
static SparkConfig *cfgPtr = nullptr;
static void (*changed)() = nullptr;
static bool otaAllowed = false;

static void sendGzPage(const uint8_t *data, size_t len) {
    server.sendHeader("Content-Encoding", "gzip");
    server.sendHeader("Cache-Control", "no-cache");
    server.send_P(200, "text/html", (const char *)data, len);
}

static void sendJson(int code, const JsonDocument &doc) {
    String body;
    serializeJson(doc, body);
    server.send(code, "application/json", body);
}

static void sendError(int code, const char *msg) {
    JsonDocument doc;
    doc["error"] = msg;
    sendJson(code, doc);
}

static String hhmm(uint16_t minutes) {
    char s[6];
    snprintf(s, sizeof(s), "%02u:%02u", minutes / 60, minutes % 60);
    return s;
}

// "22:00" → 1320, or -1
static int parseHhmm(const char *s) {
    unsigned h, m;
    if (!s || sscanf(s, "%u:%u", &h, &m) != 2 || h > 23 || m > 59) return -1;
    return h * 60 + m;
}

// Any form of postcode → its outward code ("rg10 4ab" → "RG10"), or "" if it can't be one
static String outwardCode(String pc) {
    pc.trim();
    pc.toUpperCase();
    const int space = pc.indexOf(' ');
    if (space > 0) pc = pc.substring(0, space);
    else if (pc.length() > 4) pc = pc.substring(0, pc.length() - 3);   // "RG104AB"
    if (pc.length() < 2 || pc.length() > 4 || !isAlpha(pc[0])) return "";
    for (char c : pc) if (!isAlphaNumeric(c)) return "";
    return pc;
}

static const char *const PATTERNS[] = {"steady", "breathe", "flow", "flicker"};

static void addLight(JsonDocument &doc) {
    const NeonView v = neonView();
    char rgb[8];
    snprintf(rgb, sizeof(rgb), "#%02x%02x%02x", v.r, v.g, v.b);
    JsonObject l = doc["light"].to<JsonObject>();
    l["rgb"] = rgb;
    l["level"] = roundf(v.level * 1000) / 1000;
    l["breathing"] = v.breathing;
    l["pattern"] = PATTERNS[v.pattern];
    l["sparks"] = v.sparks;
    l["leds"] = NUM_LEDS;
}

// Polled every couple of seconds by the app's live bolt, so kept tiny.
static void handleLight() {
    JsonDocument doc;
    addLight(doc);
    sendJson(200, doc);
}

static void handleState() {
    JsonDocument doc;
    doc["fw"] = FW_VERSION;
    doc["now"] = (uint32_t)time(nullptr);
    doc["region"] = carbon.region;
    doc["fetchedAt"] = (uint32_t)carbon.fetchedAt;
    doc["stale"] = carbonStale();
    if (carbon.error[0]) doc["error"] = carbon.error;
    doc["rssi"] = WiFi.RSSI();
    doc["uptime"] = millis() / 1000;
    addLight(doc);

    const Slot *cur = carbonCurrent();
    if (cur) {
        JsonObject c = doc["current"].to<JsonObject>();
        c["from"] = (uint32_t)cur->from;
        c["g"] = cur->g;
        c["level"] = cur->level;
    }
    JsonArray slots = doc["slots"].to<JsonArray>();
    for (uint8_t i = 0; i < carbon.count; i++) {
        JsonArray s = slots.add<JsonArray>();
        s.add((uint32_t)carbon.slots[i].from);
        s.add(carbon.slots[i].g);
        s.add(carbon.slots[i].level);
    }

    JsonObject st = doc["settings"].to<JsonObject>();
    static const char *const MODES[] = {"grid", "fixed", "off"};
    char colour[8];
    snprintf(colour, sizeof(colour), "#%02x%02x%02x", cfgPtr->fixedR, cfgPtr->fixedG, cfgPtr->fixedB);
    st["mode"] = MODES[cfgPtr->mode];
    st["pattern"] = PATTERNS[cfgPtr->pattern];
    st["brightness"] = cfgPtr->brightness;
    st["colour"] = colour;
    st["sparkOnUpdate"] = cfgPtr->sparkOnUpdate;
    st["quietOn"] = cfgPtr->quietOn;
    st["quietStart"] = hhmm(cfgPtr->quietStart);
    st["quietEnd"] = hhmm(cfgPtr->quietEnd);
    st["quietLevel"] = cfgPtr->quietLevel;
    st["postcode"] = cfgPtr->postcode;
    sendJson(200, doc);
}

static void handleSettings() {
    JsonDocument in;
    if (deserializeJson(in, server.arg("plain")) || !in.is<JsonObject>()) {
        sendError(400, "Send the settings as a JSON object.");
        return;
    }
    SparkConfig next = *cfgPtr;

    if (in["mode"].is<const char *>()) {
        const String m = in["mode"].as<String>();
        if (m == "grid") next.mode = MODE_GRID;
        else if (m == "fixed") next.mode = MODE_FIXED;
        else if (m == "off") next.mode = MODE_OFF;
        else { sendError(400, "Mode must be grid, fixed or off."); return; }
    }
    if (in["pattern"].is<const char *>()) {
        const String p = in["pattern"].as<String>();
        int found = -1;
        for (int i = 0; i < PATTERN_COUNT; i++) if (p == PATTERNS[i]) found = i;
        if (found < 0) { sendError(400, "Pattern must be steady, breathe, flow or flicker."); return; }
        next.pattern = (Pattern)found;
    }
    if (in["brightness"].is<int>()) next.brightness = constrain(in["brightness"].as<int>(), 5, 100);
    if (in["colour"].is<const char *>()) {
        unsigned r, g, b;
        if (sscanf(in["colour"].as<const char *>(), "#%02x%02x%02x", &r, &g, &b) != 3) {
            sendError(400, "Colour must look like #ffbe00.");
            return;
        }
        next.fixedR = r; next.fixedG = g; next.fixedB = b;
    }
    if (in["sparkOnUpdate"].is<bool>()) next.sparkOnUpdate = in["sparkOnUpdate"];
    if (in["quietOn"].is<bool>()) next.quietOn = in["quietOn"];
    if (in["quietLevel"].is<int>()) next.quietLevel = constrain(in["quietLevel"].as<int>(), 0, 100);
    for (const char *key : {"quietStart", "quietEnd"}) {
        if (!in[key].is<const char *>()) continue;
        const int m = parseHhmm(in[key]);
        if (m < 0) { sendError(400, "Quiet hours must be times like 22:00."); return; }
        (strcmp(key, "quietStart") == 0 ? next.quietStart : next.quietEnd) = m;
    }
    bool regionChanged = false;
    if (in["postcode"].is<const char *>()) {
        const String raw = in["postcode"].as<String>();
        const String out = outwardCode(raw);
        if (raw.length() && !out.length()) {
            sendError(400, "That doesn't look like a UK postcode. Try the first half, like RG10.");
            return;
        }
        regionChanged = strcmp(out.c_str(), next.postcode) != 0;
        strncpy(next.postcode, out.c_str(), sizeof(next.postcode) - 1);
        next.postcode[sizeof(next.postcode) - 1] = '\0';
    }

    *cfgPtr = next;
    saveSparkConfig(*cfgPtr);
    if (regionChanged) {
        strncpy(carbon.region, next.postcode[0] ? next.postcode : "Great Britain", sizeof(carbon.region) - 1);
        carbon.count = 0;            // don't show the old region's forecast under the new name
        carbon.fetchedAt = 0;
        carbonRequestRefresh();
    }
    if (changed) changed();
    handleState();
}

static void handleRefresh() {
    carbonRequestRefresh();
    server.send(202, "application/json", "{\"ok\":true}");
}

// curl -H "X-Spark-Password: …" -F firmware=@spark.ino.bin http://spark.local/update
static void handleUpdateUpload() {
    HTTPUpload &upload = server.upload();
    if (upload.status == UPLOAD_FILE_START) {
        otaAllowed = server.header("X-Spark-Password") == OTA_PASS;
        if (!otaAllowed) return;
        esp_task_wdt_delete(NULL);   // flash writes stall the loop
        Serial.printf("OTA: receiving %s\n", upload.filename.c_str());
        if (!Update.begin(UPDATE_SIZE_UNKNOWN)) Update.printError(Serial);
    } else if (!otaAllowed) {
        return;
    } else if (upload.status == UPLOAD_FILE_WRITE) {
        if (Update.write(upload.buf, upload.currentSize) != upload.currentSize) Update.printError(Serial);
    } else if (upload.status == UPLOAD_FILE_END) {
        if (!Update.end(true)) {
            Update.printError(Serial);
            esp_task_wdt_add(NULL);
        }
    } else if (upload.status == UPLOAD_FILE_ABORTED) {
        Update.abort();
        esp_task_wdt_add(NULL);
    }
}

static void handleUpdateResult() {
    if (!otaAllowed) { server.send(401, "text/plain", "Wrong or missing X-Spark-Password"); return; }
    if (Update.hasError()) { server.send(500, "text/plain", "Update failed"); return; }
    server.send(200, "text/plain", "Update OK");
    Serial.println(F("OTA: done, rebooting"));
    delay(500);
    ESP.restart();
}

void setupWebServer(SparkConfig &cfg, void (*onChange)()) {
    cfgPtr = &cfg;
    changed = onChange;
    const char *headers[] = {"X-Spark-Password"};
    server.collectHeaders(headers, 1);

    server.on("/", HTTP_GET, [] { sendGzPage(APP_PAGE_GZ, APP_PAGE_GZ_LEN); });
    server.on("/api/state", HTTP_GET, handleState);
    server.on("/api/light", HTTP_GET, handleLight);
    server.on("/api/settings", HTTP_POST, handleSettings);
    server.on("/api/refresh", HTTP_POST, handleRefresh);
    server.on("/update", HTTP_POST, handleUpdateResult, handleUpdateUpload);
    server.onNotFound([] {
        server.sendHeader("Location", "/");
        server.send(302);
    });
    server.begin();
}

void loopWebServer() {
    server.handleClient();
}
