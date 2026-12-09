#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

#define FW_VERSION "1.1.0"

// ─── Hardware ───────────────────────────────────────────────────────────────
// ESP32-C3 Super Mini on the lead of the spark desk light (hardware/,
// spark_desk_light.py). The strip runs from one side of the bolt's bottom
// point, round the whole outline, back to the other side.
#define LED_PIN         4        // GPIO4 — not a strapping pin (2, 8, 9); 330R in series
#define NUM_LEDS        46       // 5mm WS2812B-2020 at 60/m, about 77cm, counted on the fitted strip

// ─── Power ──────────────────────────────────────────────────────────────────
// Powered from the C3's USB-C through a 1N4001 (strip at ~4.3V). Each 2020
// LED channel draws ~12mA at full; at 46 LEDs full-bright yellow would be
// ~1.1A and white ~1.65A, so the renderer scales every frame down to this budget.
#define MA_PER_CHANNEL  12
#define MAX_STRIP_MA    400

// ─── Defaults ───────────────────────────────────────────────────────────────
#define DEFAULT_BRIGHTNESS   70  // % of the power-capped maximum
#define FRAME_MS             16  // ~60 FPS
#define COLOUR_FADE_MS     2500  // crossfade between grid levels
#define LEVEL_FADE_MS      1500  // brightness changes (quiet hours, off)

// ─── Carbon Intensity API (api.carbonintensity.org.uk, NESO) ────────────────
// Half-hourly data, so fetch just after each slot starts. The forecast covers
// 48 slots, so the light keeps changing on schedule even if a fetch fails.
#define FETCH_AFTER_SLOT_S    120
#define RETRY_MIN_S            60
#define RETRY_MAX_S           600
#define STALE_AFTER_S        5400   // no fresh data for 90 min: breathe to show it
#define FORECAST_SLOTS         48

// ─── WiFi / Network ─────────────────────────────────────────────────────────
#define MDNS_HOSTNAME   "spark"         // http://spark.local
#define AP_NAME         "Spark-Setup"
#define AP_PASS         "sparkgrid"     // WiFiManager needs 8+ characters
#define WIFI_CHECK_INTERVAL_MS  30000
#define WIFI_MAX_FAILURES       10      // ~5 minutes, then restart the connection
#define WDT_TIMEOUT_MS          20000   // a TLS fetch can take a few seconds
#define WIFI_CONNECT_TIMEOUT_S  12      // must stay under WDT_TIMEOUT_MS
#define UK_TZ "GMT0BST,M3.5.0/1,M10.5.0"
#define PORTAL_TIMEOUT_SAVED_S  180     // network saved but unreachable: portal, then retry it

// The OTA password is never in the source: build.sh writes it to the
// gitignored secrets.h from SPARK_OTA_PASS.
#if __has_include("secrets.h")
#include "secrets.h"
#endif
#ifndef OTA_PASS
#error "OTA_PASS is not set: build with SPARK_OTA_PASS=... ./build.sh"
#endif

// ─── Grid levels (the API's own index bands) ────────────────────────────────
enum Level : uint8_t {
    LEVEL_VERY_LOW,
    LEVEL_LOW,
    LEVEL_MODERATE,
    LEVEL_HIGH,
    LEVEL_VERY_HIGH,
    LEVEL_COUNT,
    LEVEL_UNKNOWN = 255
};

enum Mode : uint8_t {
    MODE_GRID,      // colour follows the grid
    MODE_FIXED,     // one colour of the user's choosing
    MODE_OFF,
    MODE_COUNT
};

// How the colour moves; all of them keep the colour itself.
enum Pattern : uint8_t {
    PATTERN_STEADY,
    PATTERN_BREATHE,    // slow swell, 60-100%
    PATTERN_FLOW,       // a soft wave travelling up from the bottom point
    PATTERN_FLICKER,    // a neon tube's occasional stutter
    PATTERN_COUNT
};

// ─── Runtime configuration (NVS) ────────────────────────────────────────────
struct SparkConfig {
    uint8_t  brightness;        // 5-100 %
    Mode     mode;
    Pattern  pattern;
    uint8_t  fixedR, fixedG, fixedB;
    bool     sparkOnUpdate;     // a spark runs round the bolt on each new reading
    bool     quietOn;
    uint16_t quietStart;        // minutes after midnight, UK time
    uint16_t quietEnd;
    uint8_t  quietLevel;        // 0-100 % of brightness during quiet hours (0 = off)
    char     postcode[5];       // outward code, e.g. "RG10"; empty = all of GB
};

#endif // CONFIG_H
