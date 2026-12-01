<h1 align="center">Arduino Projects</h1>

<p align="center">
  <strong>A collection of ESP32 & ESP8266 projects — LED grids, smart night lights, an AI camera, and a wearable LED tie.</strong>
</p>

<p align="center">
  <a href="LICENSE"><img src="https://img.shields.io/badge/licence-MIT-blue.svg" alt="MIT Licence"></a>
  <img src="https://img.shields.io/badge/platform-ESP32%20%7C%20ESP8266-orange.svg" alt="Platform">
  <img src="https://img.shields.io/badge/framework-Arduino-teal.svg" alt="Arduino">
  <img src="https://img.shields.io/badge/LEDs-WS2812B%20%7C%20SK6812-ff69b4.svg" alt="LEDs">
</p>

<p align="center">
  Every project runs a built-in web server with a mobile-friendly control panel — no app required, just connect and go.
</p>

<!-- TODO: Add a hero image/collage of the projects here -->
<!-- <p align="center"><img src="docs/images/hero.jpg" width="700"></p> -->

---

## Projects at a Glance

| Project | Hardware | LEDs | Highlights |
|---------|----------|------|------------|
| [Night Light](#night-light) | ESP32-C3 | 55x SK6812 RGBW | Time-based schedule, MQTT/Home Assistant, 10 effects |
| [LED Grid](#led-grid) | ESP32-C3 Super Mini | 16x16 WS2812B (256) | Tetris, Snake, 17 effects, phone controls |
| [LED Panel](#led-panel) | ESP32-C3 Super Mini | 8x32 WS2812B (256) | Clock display, games, 17 effects |
| [LED Tie](#led-tie) | ESP8266 (Wemos D1 Mini) | 70x WS2812B + OLED | Wearable, scrolling text, 14 modes |
| [AI Camera](#ai-camera) | XIAO ESP32S3 Sense | - | On-device ML image classification |
| [Carbon Intensity](#carbon-intensity-leds) | ESP8266 | 35x WS2812B | Queries UK Carbon Intensity API, colour-maps to LEDs |
| [Wobble](#wobble) | M5Stack AtomS3R / AtomS3 | 0.85" LCD | A googly-eyed pet for kids: moods, tickles, a tilt game, battery sleep |

---

## Night Light

> A children's night light that changes colour on a schedule — warm amber at bedtime, dim red for sleep, soft green for "OK to wake".

<!-- TODO: Add photo -->
<!-- <p align="center"><img src="docs/images/night_light.jpg" width="500"></p> -->

**Hardware:** ESP32-C3 + 55x SK6812 RGBW LEDs

<details>
<summary><strong>Features</strong></summary>

- **Scheduled colours** — Up to 8 time slots, each with RGBW colour, brightness, and effect. Smooth crossfade transitions between slots.
- **10 LED effects** — Solid, Breathing, Soft Glow, Starry Twinkle, Rainbow, Candle Flicker, Sunrise, Christmas, Halloween, Birthday
- **Special dates** — Configure up to 4 dates (birthdays, holidays) that automatically override the schedule with a themed effect
- **Home Assistant** — Optional MQTT with auto-discovery. Full bidirectional sync: colour, brightness, effects, schedule slots, diagnostics
- **Thermal protection** — Reads the ESP32-C3's internal temperature sensor; linearly dims LEDs above 65 C and cuts off at 80 C
- **Web UI** — Mobile-first dark theme with dashboard, schedule editor, settings, and OTA firmware updates
- **AP mode controls** — When no WiFi is configured, a standalone colour picker and effect selector runs alongside the captive portal
- **Reliability** — Hardware watchdog, WiFi auto-reconnect, 64-bit uptime counter, login rate limiting

</details>

<details>
<summary><strong>Home Assistant Entities</strong></summary>

| Entity | Type | Details |
|--------|------|---------|
| Light | `light` | RGBW colour, brightness, 10 effects |
| Active Slot | `sensor` | Current schedule slot name |
| Slot Override | `select` | "Auto" + all slot labels |
| NTP Status | `binary_sensor` | Time sync connectivity |
| WiFi RSSI | `sensor` | Signal strength (diagnostic) |
| Uptime | `sensor` | Duration in seconds (diagnostic) |
| Free Memory | `sensor` | Heap bytes (diagnostic) |
| Chip Temperature | `sensor` | Internal temp in C (diagnostic) |
| Special Date | `sensor` | Active date label |

</details>

**Access:** `http://nightlight.local` | Default password: `nightlight`

**[Full changelog](CHANGELOG.md)**

---

## LED Grid

> A 16x16 pixel display that plays Tetris by itself, lets you play Snake from your phone, and doubles as a clock.

<!-- TODO: Add photo/GIF -->
<!-- <p align="center"><img src="docs/images/led_grid.gif" width="500"></p> -->

**Hardware:** ESP32-C3 Super Mini + 16x16 WS2812B matrix (256 LEDs)

<details>
<summary><strong>17 Visual Effects</strong></summary>

| Effect | Description |
|--------|-------------|
| Tetris | AI-driven pieces fall and stack (configurable skill/speed) |
| Rainbow Wave | Rainbow ripple across the grid |
| Colour Wash | Entire grid fades through hues |
| Diagonal Rainbow | Rainbow bands on the diagonal |
| Rain | Coloured drops falling down columns |
| Clock | NTP-synced digital clock (12/24h, crossfade transitions) |
| Fire | Heat-based fire simulation |
| Aurora | Flowing green/purple northern lights |
| Lava | Slow drifting metaball blobs |
| Candle | Warm flickering candlelight |
| Twinkle | Random twinkling starfield |
| Matrix | Green falling code streams |
| Fireworks | Particle launch and burst |
| Game of Life | Conway's Life with colour |
| Plasma | Sine-wave interference patterns |
| Spiral | Rotating colour pinwheel |
| Valentine's | Pulsing heart with sparkles |
| Snake | AI or manual phone control |

</details>

<details>
<summary><strong>Games</strong></summary>

- **Tetris** — AI plays automatically with tuneable skill level and speed. Switch to manual mode and play on your phone with touch controls or keyboard arrows.
- **Snake** — AI autopilot or manual control via WebSocket, played from the browser.

Both games use a live WebSocket connection for responsive phone controls.

</details>

<details>
<summary><strong>Clock Features</strong></summary>

- 12 or 24-hour format
- Crossfade digit transitions
- 6 colour presets (warm white, cool white, amber, green, blue, red)
- Orbiting second trail on the border
- Minute position marker

</details>

**Access:** `http://tetris.local` | Default password: `tetris`

**[Detailed README](led_grid/README.md)**

---

## LED Panel

> The LED Grid's wider sibling — an 8x32 panel that makes a great desk clock with scrolling effects.

<!-- TODO: Add photo -->
<!-- <p align="center"><img src="docs/images/led_panel.jpg" width="500"></p> -->

**Hardware:** ESP32-C3 Super Mini + 8x32 WS2812B panel (256 LEDs)

<details>
<summary><strong>Features</strong></summary>

- Same 17-effect library as the LED Grid, tuned for the 32x8 aspect ratio
- Clock effect with 4x6 pixel font for improved legibility
- Playable Tetris and Snake via phone controls
- Column-major serpentine LED mapping with 180-degree rotation (panel mounted upside-down in its case)
- OTA firmware updates via the web UI

</details>

**Access:** `http://ledpanel.local` | Default password: `ledpanel`

---

## LED Tie

> A wearable LED tie built for a work event. Features a "flirt mode" and an "avoidant mode" activated by holding the button.

<!-- TODO: Add photo -->
<!-- <p align="center"><img src="docs/images/led_tie.jpg" width="500"></p> -->

**Hardware:** ESP8266 (Wemos D1 Mini) + 70x WS2812B LEDs + SSD1306 OLED display + button

<details>
<summary><strong>Features</strong></summary>

- 14 LED animation modes with auto-cycle
- Customisable scrolling phrases stored in EEPROM
- OLED display for mode names and status
- Physical button: single press cycles modes, 2s hold activates flirt mode, 3s hold activates avoidant mode
- WiFi AP with web UI for live control and phrase editing
- Configurable brightness levels via double-tap

</details>

---

## AI Camera

> An ESP32-S3 camera that captures images and classifies them on-device using MobileNet — no cloud required.

<!-- TODO: Add photo -->
<!-- <p align="center"><img src="docs/images/ai_camera.jpg" width="500"></p> -->

**Hardware:** Seeed Studio XIAO ESP32S3 Sense + OV2640 camera + 8MB PSRAM

<details>
<summary><strong>Features</strong></summary>

- On-device image classification (MobileNet V1 via TensorFlow Lite Micro)
- PSRAM ring buffer storing up to 10 captured images
- Live camera stream and still capture via web UI
- Manual tagging and classification correction
- Button-triggered capture with LED feedback

</details>

**Setup:** Before compiling, generate the ML model:
```bash
cd ai_camera/tools && python3 generate_model.py
```

**Access:** `http://aicamera.local` | Default password: `aicamera`

---

## Carbon Intensity LEDs

> A WiFi-connected LED strip that visualises UK grid carbon intensity in real time — the first project in this collection and the one that kicked it all off.

<!-- TODO: Add photo -->
<!-- <p align="center"><img src="docs/images/carbon_intensity.jpg" width="500"></p> -->

**Hardware:** ESP8266 + 35x WS2812B LEDs

<details>
<summary><strong>Features</strong></summary>

- Queries the [UK Carbon Intensity API](https://carbonintensity.org.uk/) over HTTPS
- Maps intensity level to LED colour: green (very low), lime (low), yellow (moderate), orange (high), red (very high)
- WiFiManager captive portal for WiFi setup
- Purple flash on boot, rainbow sweep on successful connection
- Polls every 30 seconds with a 1-minute loop delay

</details>

<details>
<summary><strong>Libraries</strong></summary>

- FastLED, WiFiManager (tzapu), ArduinoJson, ESP8266HTTPClient

</details>

---

## Wobble

> A googly-eyed little character for kids, on an M5Stack AtomS3R's 128x128 screen. Tilt it, tap it, tickle it, shake it.

**Hardware:** M5Stack AtomS3R (or AtomS3) and, optionally, an Atomic Battery Base

<details>
<summary><strong>Features</strong></summary>

- **Googly eyes** — the pupils roll towards gravity with a bit of spring, overshooting and bouncing off the edge
- **Tap** — says one of 30 daft lines (add your own in `lines.h`)
- **Tap twice** — *Sweet Catch*: tilt to catch falling sweets, dodge the broccoli; three lives, speeds up, high score kept in flash
- **Tap lots** — goes red with steam: "STOP POKING ME!"
- **Hold** — a tickle (giggling, shaking), then heart eyes
- **Jiggle** — the face wobbles like a jelly, the pupils rattle, a wobbly grin and a giggle
- **Shake** — wide eyes, puffed cheeks, sweat flying; harder and it goes dizzy, then woozy with its eyes out of step; three dizzy spells in a row and it turns green and feels sick; stop and it says "phew"
- **Spin it** — flat on a table or twirled in a hand: its pupils go round with it, then it staggers
- **Upside down / face down / flat on its back** — panics, complains it's dark, admires the ceiling
- **Alive between the big moments** — glances about and back at you, breathes, blinks (sometimes twice); its happiness builds with play and fades when it's ignored or poked, and its smile, pupils and what it says follow; its eyelids droop before it dozes
- **Left alone** — hums when content, gets hiccups, sneezes, yawns and trumps, asks to play when bored; a knock startles it ("woah!"); snores after 45 s

</details>

<details>
<summary><strong>Battery</strong></summary>

- Runs at 80 MHz with the backlight at about a third
- After 3 minutes untouched (even upside down: it gives up fretting after 10 s) the screen and backlight go off and the chip light-sleeps until the screen is pressed. The button (G41) isn't an RTC pin, so deep sleep couldn't be woken by it
- `-DWOBBLE_NAP_MS=20000` builds a version that naps after 20 s, for testing
- `-DWOBBLE_SHOTS` adds a serial command that sends the screen back; `tools/shots.py` uses it to grab every face as a PNG
- **Atomic Battery Base** — reads the cell on G8 (a 1 M / 1 M divider) and shows a gauge in the corner, estimating the charge from M5Stack's voltage curve. There's no fuel gauge or charge-status pin: charging means on a computer's USB, or the voltage climbing over a minute, so a wall charger shows after about a minute. Below 15 % it asks to be fed electricity; below 5 % it naps after 20 s; on a computer's USB it doesn't nap

</details>

<details>
<summary><strong>Build</strong></summary>

```bash
cd wobble
arduino-cli compile --fqbn "esp32:esp32:esp32s3:CDCOnBoot=cdc,FlashSize=8M,PSRAM=disabled" .
arduino-cli upload  --fqbn "esp32:esp32:esp32s3:CDCOnBoot=cdc,FlashSize=8M,PSRAM=disabled" -p /dev/cu.usbmodem1101 .
```

Libraries: M5Unified, M5GFX.

</details>

---

## Getting Started

### Prerequisites

- [Arduino CLI](https://arduino.github.io/arduino-cli/) or the Arduino IDE
- ESP32 board support package (`esp32` by Espressif)
- ESP8266 board support package (for `led_tie` and `carbon_intensity` only)

### Libraries

Install via the Arduino Library Manager or `arduino-cli lib install`:

| Library | Used by |
|---------|---------|
| [Adafruit NeoPixel](https://github.com/adafruit/Adafruit_NeoPixel) | All projects |
| [WiFiManager](https://github.com/tzapu/WiFiManager) (tzapu) | All projects |
| [PubSubClient](https://github.com/knolleary/pubsubclient) | night_light, led_grid |
| [ArduinoJson](https://github.com/bblanchon/ArduinoJson) | led_grid, led_panel, carbon_intensity |
| [WebSockets](https://github.com/Links2004/arduinoWebSockets) | led_grid, led_panel |
| [Adafruit SSD1306](https://github.com/adafruit/Adafruit_SSD1306) | led_tie |
| [Adafruit GFX](https://github.com/adafruit/Adafruit-GFX-Library) | led_tie |
| [M5Unified](https://github.com/m5stack/M5Unified) + [M5GFX](https://github.com/m5stack/M5GFX) | wobble |

### Initial Setup

Every project follows the same pattern:

1. **Flash the firmware** via USB (first time) or OTA (subsequent updates)
2. **Connect to the setup AP** — the device creates a WiFi network (e.g. "NightLight-Setup")
3. **Configure WiFi** — the captive portal opens automatically on your phone
4. **Open the web UI** — access `http://<hostname>.local` from any device on your network

All default passwords can be changed via the Settings page in each device's web UI.

### Flashing

<details>
<summary><strong>First flash (USB)</strong></summary>

Connect the ESP32 via a data-capable USB cable. If the port isn't detected, hold the BOOT button while plugging in.

```bash
arduino-cli upload \
  --fqbn esp32:esp32:nologo_esp32c3_super_mini \
  --port /dev/cu.usbmodem101 \
  --input-dir build/esp32.esp32.nologo_esp32c3_super_mini/
```

</details>

<details>
<summary><strong>OTA updates (WiFi)</strong></summary>

Once the device is on your network, use the build script for wireless updates:

```bash
# Set your device password (required for OTA upload)
export LED_GRID_PASS="your-device-password"
export LED_PANEL_PASS="your-device-password"

# Optionally override the default hostname/IP
export LED_GRID_IP="192.168.1.25"

# From the project directory:
./build.sh                       # Compile only
./build.sh --upload              # Compile + OTA upload (mDNS)
./build.sh --upload 192.168.1.x  # Compile + OTA upload (IP)
```

The build script compresses HTML pages, compiles the firmware, and uploads via the device's web UI.

</details>

## Licence

This project is licensed under the MIT Licence — see [LICENSE](LICENSE) for details.
