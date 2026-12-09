# Changelog

Newest first. Each entry is headed `## YYYY-MM-DD · <Project> <version>` (the version is left off where the firmware had none), then grouped under `### Features`, `### Fixes` and, for tidy-ups with no change in behaviour, `### Changes`. Bullets read `- **Name**: what changed.` A file-by-file list, where there is one, sits in a collapsed "Files changed" block at the end of the entry.

## 2026-12-09 · Docs

### Features

- **README**: A tagline and intro that cover every project, a tighter "Projects at a Glance" table, and the same layout in each project's section (tagline, photo slot, hardware, code links, features, access).
- **Wobble faces**: A montage of eight of Wobble's faces at the top of its section, taken from the printable guide.
- **Image slots** (`docs/images/`): A naming and format convention for project photos, and a list of the shots still wanted. Each project's slot stays commented out until its photo exists, so nothing renders broken.

### Fixes

- **README**: LED Grid and LED Panel have 18 effects, not 17. The libraries table now lists who really uses each library (FastLED and TensorFlowLite_ESP32 were missing, and NeoPixel and WiFiManager aren't used by every project). Setup and OTA steps now say which projects they apply to.

### Changes

- **Changelog**: One format for every entry: dated headings naming the project, the same groups and bullet style, and file lists collapsed. No entry's meaning has changed.

---

## 2026-11-15 · Wobble v1.0.0

### Features

- **Wobble** (`wobble/`): A googly-eyed character for kids on an M5Stack AtomS3R: spring-loaded pupils that follow gravity, 30 daft lines on a tap, a tickle and heart eyes on a hold, a cross face for too many pokes, dizzy and sick moods for shaking, upside-down, face-down and flat-on-its-back reactions, idle sneezes, yawns and trumps, and snoring after 45 s.
- **Sweet Catch**: A double tap starts a tilt game: catch sweets, dodge broccoli, three lives, a high score kept in NVS.
- **Battery sleep**: 80 MHz and a dimmed backlight; after 3 minutes untouched the screen goes off and the chip light-sleeps until the screen is pressed. Being upside down or face down stops counting as use after 10 s, so a board left that way still sleeps.
- **Alive**: Its own gaze (glances, and looks back at you; tilting rolls the eyes, which settle back), breathing, double blinks, pupils that widen with happiness, eyelids that droop before it dozes, and a happiness that builds with taps, tickles and games and falls with pokes and sickness, shown in its smile and what it says. New moods: startled by a knock, hiccups, humming, bored, grumpy.
- **Shaking**: The face rides a jelly spring and the pupils rattle with every shove; graded reactions set from a recording (still 0.05, handled 0.2-0.9, shaken 1.5-2, hard 3): a giggle when jiggled, sweat and wide eyes when shaken, dizzy then woozy when shaken hard, "phew" on settling. Spinning (about z on a table, y in a hand) sends the pupils round, then it staggers.
- **Battery gauge**: With an Atomic Battery Base: the charge in the corner (from the voltage on G8), a delighted "ooh, electricity!" when plugged in, "feed me electricity!" below 15 %, an earlier nap below 5 %, the percentage on the snoring screen.

<details>
<summary>Files changed</summary>

- **`wobble.ino`**: Moods, input, sensing, sleep
- **`life.h`**: Gaze, breathing, blinks, pupils, happiness, drowsiness
- **`motion.h`**: Shake level, the jelly spring, spin, settling
- **`battery.h`**: The Atomic Battery Base: voltage, charge, plugged in, charging
- **`face.h`**: Eyes, mouths, brows, bubbles, text
- **`game.h`**: Sweet Catch
- **`lines.h`**: What it says
- **`wobble-guide.pdf`**: A printable guide: how to play, every face, shake levels, battery
- **`tools/shots.py`**, **`tools/guide.py`**: Grab the faces off a `-DWOBBLE_SHOTS` build; build the guide

</details>

---

## 2026-01-30 · Night Light v1.4.0

### Features

- **Boot animation**: A rainbow colour wave plays on power-up with brightness ramping from 0→100% over 2.5 seconds, replacing the previous dark startup.
- **Fade to black**: A smooth 1-second fade when toggling LEDs on/off from the dashboard, instead of an abrupt snap. Uses a `masterFadeFactor` multiplied into effect brightness alongside the existing thermal dimming.
- **Visual timeline**: A 24-hour horizontal bar on the schedule editor page showing coloured blocks for each slot. Overnight slots wrap at midnight as two segments. Updates live as slots are edited.
- **Non-blocking NTP**: Startup blocking cut from ~10+ seconds to a 1.5-second quick check. NTP carries on syncing in the background; the main loop shows a warm fallback colour until the time is available.

### Fixes

- **Web UI broken with custom schedules**: The `/api/status` JSON buffer was 1,536 bytes, which overflowed with more than 3 schedule slots, producing truncated JSON that broke the dashboard. Increased to 4,096 bytes.
- **OTA updates timing out**: The 10-second hardware watchdog was not disabled during firmware uploads, causing a panic reboot mid-flash. The watchdog is now disabled on OTA start (both ArduinoOTA and web upload) and re-enabled on failure.

<details>
<summary>Files changed</summary>

- **`config.h`**: Version 1.4.0; added `FADE_DURATION_MS`
- **`globals.h`**: Added `masterFadeFactor` extern
- **`night_light.ino`**: Boot animation call, master fade state machine replacing the abrupt kill switch, watchdog disable for ArduinoOTA
- **`led_effects.cpp`**: `wheel()` made non-static, `playBootAnimation()` function, `masterFadeFactor` applied in `applyEffect()`
- **`led_effects.h`**: Declared `wheel()` and `playBootAnimation()`
- **`wifi_manager_setup.cpp`**: Non-blocking NTP sync (1.5s quick check instead of a 20-retry loop)
- **`web_server.cpp`**: JSON buffer 1536→4096, watchdog disable for web OTA upload
- **`html_pages.h`**: Visual timeline on the schedule editor (CSS, HTML, JS)

</details>

---

## 2026-01-29 · Night Light v1.3.0

Reliability, UX and code quality.

### Features

- **Hardware watchdog**: ESP32 task watchdog (`esp_task_wdt`) with a 10-second timeout. Reboots automatically if `loop()` stalls.
- **WiFi reconnection**: Checks WiFi status every 30 seconds. On disconnect, calls `WiFi.reconnect()`. After 10 consecutive failures (~5 minutes), reboots the device.
- **MQTT exponential backoff**: The reconnect interval doubles on each failure (5s → 10s → 20s → 40s → 60s cap). Resets to 5s on a successful connection or a settings change.
- **Pretty mode banner**: The dashboard shows a purple "Manual override active" banner with a "Return to schedule" button when in manual override mode.
- **Schedule overlap warning**: The schedule editor checks for overlapping time slots on save and shows a warning toast (it does not block the save).
- **Slot reordering**: Schedule editor slots have ▲/▼ buttons to reorder without deleting and re-creating.
- **AP controls brightness %**: The AP mode controls page shows brightness as a percentage alongside the slider.
- **WiFi/MQTT indicators**: The dashboard footer shows colour-coded WiFi and MQTT connection status (green = connected, red = disconnected).
- **Login rate limiting**: After 5 failed login attempts, locks out for 30 seconds and shows a "Too many attempts" message.

### Fixes

- **Thermal hysteresis**: A 5°C hysteresis band (`THERMAL_WARN_CLEAR_C` at 60°C) stops the LEDs flickering at threshold temperatures. Once throttling or shutdown starts, it stays on until the temperature drops below the clear threshold. Applied in both the main loop and the AP mode loop.
- **millis() overflow**: A 64-bit `uptimeMs` counter tracks uptime across the `millis()` wraparound (every ~49 days). Used in `/api/status` and the MQTT uptime sensor.

### Changes

- **Centralised externs**: A new `globals.h` replaces the per-file `extern` blocks in `web_server.cpp`, `mqtt_manager.cpp` and `wifi_manager_setup.cpp`.
- **Fixed-buffer JSON**: The `/api/status` endpoint uses `snprintf` into a stack buffer instead of `String +=` concatenation, reducing heap fragmentation.

<details>
<summary>Files changed</summary>

- **`globals.h`**: New file with centralised extern declarations
- **`config.h`**: Version 1.3.0; added `THERMAL_WARN_CLEAR_C`, `WIFI_CHECK_INTERVAL_MS`, `WIFI_MAX_FAILURES`, `MQTT_BACKOFF_MAX`
- **`night_light.ino`**: Watchdog init, 64-bit uptimeMs, WiFi reconnect loop, thermal hysteresis
- **`wifi_manager_setup.cpp`**: Thermal hysteresis in the AP loop, uses `globals.h`
- **`mqtt_manager.cpp`**: Exponential backoff, 64-bit uptime in the sensor publish, uses `globals.h`
- **`web_server.cpp`**: Login rate limiting, fixed-buffer JSON, `wifiConnected` field, uses `globals.h`
- **`html_pages.h`**: Pretty mode banner, schedule overlap warning, slot reorder buttons, AP brightness %, WiFi/MQTT indicators

</details>

---

## 2026-01-29 · Night Light v1.2.0

Settings page and AP mode light controls.

### Features

- **Settings page**: MQTT and general settings (timezone, transition time, password, factory reset) move off the dashboard onto their own page at `GET /settings`, with an auth check. The dashboard footer links to it.
- **Light controls in the captive portal**: AP mode now stays up indefinitely (timeout 0, no reboot on timeout), and the WiFiManager portal gets a menu link to light controls on port 8080: colour picker, warm white slider, brightness slider, effect dropdown (all 10 effects) and status polling, with no authentication. The controls page links back to WiFi setup at 192.168.4.1. Both servers run together in the AP loop; manual override renders with `applyEffect()`, otherwise the scanner animation shows. The controls server stops cleanly when WiFi connects.
- **AP mode LED animation**: The pulsing warm white is replaced by a scanner: a dim warm amber base across all LEDs with a bright red LED travelling along the strip trailing a 5-LED fade. Cycle time ~2.5 seconds.

<details>
<summary>Files changed</summary>

- **`html_pages.h`**: New `SETTINGS_PAGE` template; MQTT and Settings cards removed from `DASHBOARD_PAGE`; Settings link in the dashboard footer; new `AP_CONTROLS_PAGE` template
- **`web_server.cpp`**: New `GET /settings` route (`handleSettingsPage`) serving the settings page with auth check and CSS injection
- **`wifi_manager_setup.cpp`**: AP timeout 0; custom portal menu link; controls `WebServer` on port 8080 with unauthenticated routes `GET /`, `POST /api/brightness`, `POST /api/colour`, `POST /api/effect`, `GET /api/status`; both servers processed in the AP loop; `pulseStrip()` replaced with `scannerStrip()`
- **`config.h`**: Version 1.2.0

</details>

---

## 2026-01-29 · Night Light

### Fixes

- **Independent brightness**: Brightness is now fully independent of the mode: adjusting it never changes the mode, and it persists across slot transitions. Brightness-only commands (web or MQTT) no longer enter pretty mode; colour and effect commands do. Transitions respect user-set brightness instead of lerping between slot values.
- **Schedule and pretty mode separated**: Two distinct modes: *Schedule* (colours follow the schedule) and *Pretty* (manual colour/effect, persisting until "Use schedule" is selected). The schedule is evaluated in every mode, so the current slot is always tracked.

<details>
<summary>Files changed</summary>

- **`night_light.ino`**: Added `userBrightnessActive` and `userBrightness` globals. Restructured `loop()` to always evaluate the schedule (tracking `currentSlotIndex`) regardless of mode. Removed the early return that blocked schedule evaluation during manual override. Render logic applies effective brightness (user-set or slot default) independently of colour/effect mode.
- **`web_server.cpp`**: `handleApiBrightness()` sets `userBrightness` independently without triggering pretty mode. Status JSON reports effective brightness and a `userBrightnessActive` flag. Factory reset clears user brightness.
- **`mqtt_manager.cpp`**: `handleLightCommand()` separates brightness from mode changes. State publishing uses effective brightness.
- **`led_effects.h/.cpp`**: `applyTransition()` accepts an optional `brightnessOverride` parameter.

</details>

---

## 2026-01-28 · Night Light v1.1.0

Firmware version, diagnostics, RGBW, special dates, colour controls and thermal protection.

### Features

- **Firmware version**: `FW_VERSION "1.1.0"` shown in `/api/status`, the dashboard footer, the firmware update page and the Home Assistant device block (which used a hardcoded string before).
- **Uptime and free memory**: `uptime`, `uptimeMs` and `freeHeap` in `/api/status` and the dashboard footer, and as Home Assistant diagnostic sensors.
- **RGBW white channel**: Every effect takes a white channel. Solid, Breathing, Soft Glow and Starry Twinkle use RGBW colour; Candle Flicker adds a warm white glow; Sunrise ramps white across its 3 phases. A Warm White slider in the schedule editor; default slot white values of bedtime 60, sleep 0, wake 20. The `ScheduleSlot` struct grew, which triggers a one-time NVS reset to defaults.
- **Holiday and birthday effects**: Three new effects: Christmas (red/green alternating with breathing), Halloween (orange/purple with candle flicker) and Birthday (rainbow base with sparkle twinkles). Up to 4 special dates, set from a new dashboard card (enable, label, month/day, effect, brightness), switch to their effect automatically and release on the day change.
- **Chip temperature and thermal protection**: Reads the ESP32-C3's internal sensor every 5 seconds. Above 65°C the LEDs dim linearly; above 80°C they're forced off, on every code path including transitions. The dashboard footer shows the temperature colour-coded (green < 55°C, amber 55–65°C, red when throttling).
- **New Home Assistant entities**: Uptime sensor (diagnostic, `device_class: duration`, unit: seconds), Free Memory sensor (diagnostic, `mdi:memory`, unit: bytes), Special Date sensor (active date label, `mdi:cake-variant`), Chip Temperature sensor (diagnostic, `device_class: temperature`, unit: °C, `mdi:thermometer`). The light is now RGBW colour mode (was RGB) with 10 effects (was 7).

<details>
<summary>Files changed</summary>

**Chip temperature and thermal protection**
- **`config.h`**: Added `THERMAL_WARN_C` (65°C), `THERMAL_CRIT_C` (80°C), `TEMP_READ_INTERVAL_MS` (5s)
- **`night_light.ino`**: Reads the sensor via `temperatureRead()`; exposes `chipTempC`, `thermalDimFactor` (1.0–0.0) and `thermalShutdown` globals
- **`led_effects.cpp`**: `applyEffect()` applies `thermalDimFactor` to brightness before rendering any effect
- **`web_server.cpp`**: `chipTemp`, `thermalThrottle`, `thermalDimPct` fields in `/api/status`
- **`html_pages.h`**: Colour-coded chip temperature in the dashboard footer
- **`mqtt_manager.cpp`**: Chip Temperature sensor, published alongside uptime and heap

**Firmware version**
- **`config.h`**: Added the `FW_VERSION "1.1.0"` define
- **`web_server.cpp`**: `version` field in `/api/status`
- **`mqtt_manager.cpp`**: Device block `sw` field uses `FW_VERSION`
- **`html_pages.h`**: Version in the dashboard footer and on the firmware update page (via fetch)

**Uptime and free memory**
- **`web_server.cpp`**: `uptime`, `uptimeMs`, `freeHeap` fields in `/api/status`
- **`html_pages.h`**: Uptime and free memory in the dashboard footer
- **`mqtt_manager.cpp`**: Uptime and Free Memory sensors, published alongside RSSI and NTP

**RGBW white channel**
- **`config.h`**: Added `FALLBACK_W`; added a `uint8_t white` field to `ScheduleSlot`
- **`night_light.ino`**: Added the `overrideW` global; every `applyEffect()` call passes the white channel
- **`led_effects.h/.cpp`**: Every effect signature takes `uint8_t w`; RGBW `strip.Color()`; `wheel()` outputs 4-channel colour; new `wheelRGB()` helper for raw RGB
- **`web_server.cpp`**: `extern overrideW`; white in the slotsDetail JSON; white copied in the brightness/effect override handlers; `white` parsed in schedule save
- **`mqtt_manager.cpp`**: RGBW colour mode in light discovery; `w` in the colour state payload and parsed from commands; white tracked in deduplication
- **`html_pages.h`**: Warm White slider in the schedule editor; white=0 in a new slot
- **`schedule.cpp`**: Default slot white values

**Holiday and birthday effects**
- **`config.h`**: `EffectType` extended with `EFFECT_CHRISTMAS=7`, `EFFECT_HALLOWEEN=8`, `EFFECT_BIRTHDAY=9`, `EFFECT_COUNT=10`; `SpecialDate` struct, `MAX_SPECIAL_DATES=4`, special dates array in `NightLightConfig`
- **`led_effects.cpp`**: The three new effects, Birthday using `wheelRGB()`
- **`schedule.h/.cpp`**: `evaluateSpecialDates()`; NVS persistence for special dates (`numSpecDates`, `specDate0`–`specDate3`), initialised to 0 in defaults
- **`wifi_manager_setup.h/.cpp`**: `getCurrentDate()` using `getLocalTime()`
- **`night_light.ino`**: Special date evaluation in the loop with `specialDateOverrideActive` and `specialDateDismissed` flags
- **`web_server.cpp`**: `specialDates` array in `/api/status`; new `POST /api/special-dates` endpoint
- **`html_pages.h`**: Special Dates card; Christmas, Halloween and Birthday in every effect select
- **`mqtt_manager.cpp`**: Special Date sensor; the effect list grows to 10

</details>

---

## 2026-01-27 · Night Light

MQTT and Home Assistant integration.

### Features

- **MQTT client**: Connects to a configurable broker using PubSubClient, publishes Home Assistant auto-discovery payloads, handles incoming light and slot commands, and reconnects without blocking. Settings (host, port, username, password, enabled) are saved in NVS and edited from a new MQTT card on the dashboard, with a connection status indicator.
- **Home Assistant entities**: Light (JSON schema: on/off, brightness 0–255, RGB colour, 7 effects); Select (slot override: "Auto" + all slot labels); Sensor (active slot name, read-only); Binary sensor (NTP sync status, `device_class: connectivity`); Sensor (WiFi RSSI, `device_class: signal_strength`, diagnostic).

### Fixes

- **Soft Glow gradient**: `effectSoftGlow()` now spans one full wave across the whole strip instead of several short waves (was `i * 0.2f`, now `i / numLeds * 2 * PI`).

<details>
<summary>Files changed</summary>

- **`mqtt_manager.h/.cpp`**: New module: the MQTT client and Home Assistant discovery (light, select, sensors)
- **`config.h`**: Added the `MqttConfig` struct and MQTT constants (port, reconnect interval, buffer size, keepalive)
- **`schedule.cpp`**: NVS persistence for MQTT settings
- **`night_light.ino`**: Wired up `setupMqtt()` and `loopMqtt()`; MQTT state publish on slot change
- **`web_server.cpp`**: New `POST /api/mqtt` endpoint; MQTT status fields in `/api/status`; publish calls in the brightness, effect, settings and schedule handlers
- **`html_pages.h`**: MQTT settings card: enable toggle, broker host/port, username/password, connection status
- **`led_effects.cpp`**: Soft Glow gradient fix

</details>

---

## 2026-01-27 · Night Light

First release.

### Features

- **Night Light** (`night_light/`): A new ESP32-C3 kids' night light that changes colour with the time of day.
- **Schedule**: Up to 8 time-based slots stored in ESP32 NVS Preferences, with overnight slots (e.g. 20:00–06:00) and a default 3-slot bedtime schedule.
- **7 gentle effects**: Solid, Breathing, Soft Glow, Starry Twinkle, Rainbow, Candle Flicker and Sunrise, with smooth slot-to-slot transitions.
- **Web UI**: A web server on port 80 with cookie-based session login; a mobile-first dark theme with a login page, a dashboard with live status, and a full schedule editor with colour picker and time inputs; brightness and effect override endpoints.
- **WiFi and time**: A WiFiManager captive portal on first boot, and NTP time sync with a configurable timezone (default UK/BST).

<details>
<summary>Files changed</summary>

- **`config.h`**: Hardware constants (GPIO2, 30 LEDs), schedule data structures (`ScheduleSlot`, `NightLightConfig`), effect type enum, timing defaults
- **`wifi_manager_setup.h/.cpp`**: Captive portal and NTP sync
- **`schedule.h/.cpp`**: Schedule slots and NVS storage
- **`led_effects.h/.cpp`**: The 7 effects and transitions
- **`web_server.h/.cpp`**: Web server, authentication, override API endpoints
- **`html_pages.h`**: PROGMEM HTML templates
- **`night_light.ino`**: Main orchestrator: initialises hardware, connects WiFi, syncs NTP, evaluates the schedule in the loop, drives LED effects with rate-limiting and transition support

</details>
