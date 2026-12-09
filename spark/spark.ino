/*
 * Spark — neon lightning-bolt desk light that glows with the carbon
 * intensity of the GB electricity grid.
 *
 * Every half hour it fetches the next 24 hours of NESO's carbon intensity
 * forecast (nationally, or for a postcode district) and shows the current
 * half hour's level in colour: green, lime, yellow, orange, red. A spark runs
 * round the bolt when a new reading arrives. The Spark app at
 * http://spark.local shows the forecast and holds the settings.
 *
 * Hardware (printed parts and their FreeCAD source: hardware/):
 *   - ESP32-C3 Super Mini, powered by its own USB-C
 *   - 46x WS2812B-2020 (5mm strip, 60/m), data on GPIO4 through 330R
 *   - Strip + from the C3's 5V pin through a 1N4001; 470uF across the strip
 *
 * First boot:
 *   1. The bolt shows an amber chase: join the "Spark-Setup" WiFi (pass: sparkgrid)
 *   2. Pick your network in the portal
 *   3. Open http://spark.local
 *
 * Libraries (Library Manager):
 *   - Adafruit NeoPixel >= 1.12.0
 *   - WiFiManager (tzapu) >= 2.0.17
 *   - ArduinoJson >= 7.0.0
 */

#include <esp_task_wdt.h>
#include <esp_system.h>
#include "config.h"
#include "persistence.h"
#include "carbon.h"
#include "neon.h"
#include "wifi_setup.h"
#include "web_server.h"

SparkConfig sparkConfig;

static bool inQuietHours() {
    if (!sparkConfig.quietOn) return false;
    const time_t now = time(nullptr);
    if (now < 1700000000) return false;
    struct tm t;
    localtime_r(&now, &t);
    const uint16_t m = t.tm_hour * 60 + t.tm_min;
    const uint16_t a = sparkConfig.quietStart, b = sparkConfig.quietEnd;
    return a <= b ? (m >= a && m < b) : (m >= a || m < b);   // may run past midnight
}

// What the light should show now, from the settings, the grid and the clock.
static void applyState(bool newReading) {
    float level = sparkConfig.brightness / 100.0f;
    if (sparkConfig.mode == MODE_OFF) level = 0;
    if (inQuietHours()) level *= sparkConfig.quietLevel / 100.0f;

    uint8_t r, g, b;
    bool breathe = false;
    if (sparkConfig.mode == MODE_FIXED) {
        r = sparkConfig.fixedR; g = sparkConfig.fixedG; b = sparkConfig.fixedB;
    } else {
        const Slot *cur = carbonCurrent();
        levelColour(cur ? cur->level : LEVEL_UNKNOWN, r, g, b);
        breathe = sparkConfig.mode == MODE_GRID && carbonStale();
    }
    neonSetColour(r, g, b);
    neonSetPattern(sparkConfig.pattern);
    neonSetLevel(level);
    neonSetBreathing(breathe);
    if (newReading && sparkConfig.mode == MODE_GRID && sparkConfig.sparkOnUpdate && level > 0) neonSpark();
}

static void onSettingsChanged() { applyState(false); }

void setup() {
    Serial.begin(115200);
    delay(300);
    Serial.println(F("\n=== Spark starting ==="));

    const esp_task_wdt_config_t wdtCfg = {
        .timeout_ms = WDT_TIMEOUT_MS,
        .idle_core_mask = 0,
        .trigger_panic = true
    };
    if (esp_task_wdt_reconfigure(&wdtCfg) != ESP_OK) esp_task_wdt_init(&wdtCfg);   // the core may not have started it
    esp_task_wdt_add(NULL);

    loadSparkConfig(sparkConfig);
    setenv("TZ", UK_TZ, 1);
    tzset();
    neonBegin();

    // Glow straight away, before any WiFi: warm white, breathing gently until
    // there's a reading. A light that restarted on its own comes back quietly;
    // only a real power-on (or an update) strikes like a neon tube.
    applyState(false);
    const esp_reset_reason_t why = esp_reset_reason();
    const bool crashed = why == ESP_RST_PANIC || why == ESP_RST_INT_WDT || why == ESP_RST_TASK_WDT
                      || why == ESP_RST_WDT || why == ESP_RST_BROWNOUT;
    Serial.printf("Reset reason %d%s\n", (int)why, crashed ? " (quiet start)" : "");
    if (sparkConfig.mode != MODE_OFF && !crashed) neonStrike();

    setupWiFi();
    setupWebServer(sparkConfig, onSettingsChanged);
    carbonBegin(sparkConfig);
    applyState(false);
    Serial.println(F("=== Spark ready: http://" MDNS_HOSTNAME ".local ==="));
}

void loop() {
    esp_task_wdt_reset();
    loopWebServer();
    loopWiFi();

    const bool fresh = carbonLoop();
    static unsigned long lastApply = 0;
    if (fresh || millis() - lastApply >= 1000) {   // slots and quiet hours change on the clock
        lastApply = millis();
        applyState(fresh);
    }
    neonLoop();
}
