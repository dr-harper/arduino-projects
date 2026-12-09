<h1 align="center">Arduino Projects</h1>

<p align="center">
  <strong>Small ESP32 and ESP8266 builds for around the house: LED matrices that play Tetris, a night light that knows bedtime, a camera that recognises what it sees, a wearable LED tie, lights that track the UK grid's carbon intensity, and a googly-eyed desk pet.</strong>
</p>

<p align="center">
  <a href="LICENSE"><img src="https://img.shields.io/badge/licence-MIT-blue.svg" alt="MIT Licence"></a>
  <img src="https://img.shields.io/badge/platform-ESP32%20%7C%20ESP8266-orange.svg" alt="Platform">
  <img src="https://img.shields.io/badge/framework-Arduino-teal.svg" alt="Arduino">
  <img src="https://img.shields.io/badge/LEDs-WS2812B%20%7C%20SK6812-ff69b4.svg" alt="LEDs">
</p>

<p align="center">
  Each project lives in its own folder and builds with the Arduino CLI or IDE.<br>
  Most host their own phone-friendly control panel over Wi-Fi, so there's no app to install.
</p>

<!-- Photo slot: add docs/images/hero.jpg, then uncomment the line below. See docs/images/README.md. -->
<!-- <p align="center"><img src="docs/images/hero.jpg" alt="The projects together on a desk" width="720"></p> -->

---

## Projects at a Glance

| Project | Board | Lights / screen | What it does |
|---------|-------|-----------------|--------------|
| [Night Light](#night-light) | ESP32-C3 | 55x SK6812 RGBW | Bedtime colour schedule, Home Assistant, 10 effects |
| [LED Grid](#led-grid) | ESP32-C3 Super Mini | 16x16 WS2812B (256) | Self-playing Tetris, Snake from your phone, clock, 18 effects |
| [LED Panel](#led-panel) | ESP32-C3 Super Mini | 8x32 WS2812B (256) | Desk clock, Tetris and Snake, 18 effects |
| [LED Tie](#led-tie) | ESP8266 (Wemos D1 Mini) | 70x WS2812B + OLED | Wearable, scrolling text, 14 modes |
| [AI Camera](#ai-camera) | XIAO ESP32S3 Sense | - | On-device ML image classification |
| [Carbon Intensity](#carbon-intensity-leds) | ESP8266 | 35x WS2812B | Queries UK Carbon Intensity API, colour-maps to LEDs |
| [Wobble](#wobble) | M5Stack AtomS3R / AtomS3 | 0.85" LCD | Googly-eyed pet: moods, tickles, a tilt game, battery sleep |

---

## Night Light

> A children's night light that changes colour on a schedule: warm amber at bedtime, dim red for sleep, soft green for "OK to wake".

<!-- Photo slot: add docs/images/night_light.jpg, then uncomment the line below. See docs/images/README.md. -->
<!-- <p align="center"><img src="docs/images/night_light.jpg" alt="The Night Light glowing amber at bedtime" width="480"></p> -->

**Hardware:** ESP32-C3 + 55x SK6812 RGBW LEDs<br>
**Code:** [`night_light/`](night_light/) · [Changelog](CHANGELOG.md)

<details>
<summary><strong>Features</strong></summary>

- **Scheduled colours**: Up to 8 time slots, each with its own RGBW colour, brightness and effect, crossfading from one to the next.
- **10 effects**: Solid, Breathing, Soft Glow, Starry Twinkle, Rainbow, Candle Flicker, Sunrise, Christmas, Halloween, Birthday.
- **Special dates**: Up to 4 dates (birthdays, holidays) that override the schedule with a themed effect for the day.
- **Home Assistant**: Optional MQTT with auto-discovery and two-way sync: colour, brightness, effects, schedule slots and diagnostics.
- **Thermal protection**: Reads the ESP32-C3's internal temperature sensor, dims the LEDs above 65°C and turns them off at 80°C.
- **Web UI**: Mobile-first dark theme with a dashboard, schedule editor, settings and OTA firmware updates.
- **Controls before Wi-Fi**: With no network set up, a colour picker and effect selector run alongside the captive portal.
- **Reliability**: Hardware watchdog, Wi-Fi auto-reconnect, 64-bit uptime counter, login rate limiting.

</details>

<details>
<summary><strong>Home Assistant entities</strong></summary>

| Entity | Type | Details |
|--------|------|---------|
| Light | `light` | RGBW colour, brightness, 10 effects |
| Active Slot | `sensor` | Current schedule slot name |
| Slot Override | `select` | "Auto" + all slot labels |
| NTP Status | `binary_sensor` | Time sync connectivity |
| WiFi RSSI | `sensor` | Signal strength (diagnostic) |
| Uptime | `sensor` | Duration in seconds (diagnostic) |
| Free Memory | `sensor` | Heap bytes (diagnostic) |
| Chip Temperature | `sensor` | Internal temperature in °C (diagnostic) |
| Special Date | `sensor` | Active date label |

</details>

**Access:** `http://nightlight.local` | Default password: `nightlight`

---

## LED Grid

> A 16x16 pixel display that plays Tetris by itself, lets you play Snake from your phone, and doubles as a clock.

<!-- Photo slot: add docs/images/led_grid.gif, then uncomment the line below. See docs/images/README.md. -->
<!-- <p align="center"><img src="docs/images/led_grid.gif" alt="The LED Grid playing Tetris by itself" width="480"></p> -->

**Hardware:** ESP32-C3 Super Mini + 16x16 WS2812B matrix (256 LEDs)<br>
**Code:** [`led_grid/`](led_grid/) · [Detailed README](led_grid/README.md)

<details>
<summary><strong>18 effects</strong></summary>

| Effect | Description |
|--------|-------------|
| Tetris | AI-driven pieces fall and stack (configurable skill and speed) |
| Rainbow Wave | Rainbow ripple across the grid |
| Colour Wash | Entire grid fades through hues |
| Diagonal Rainbow | Rainbow bands on the diagonal |
| Rain | Coloured drops falling down columns |
| Clock | NTP-synced digital clock (12/24h, crossfade transitions) |
| Fire | Heat-based fire simulation |
| Aurora | Flowing green and purple northern lights |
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

- **Tetris**: The AI plays on its own with a tuneable skill level and speed. Switch to manual and play from your phone with touch controls or the arrow keys.
- **Snake**: AI autopilot or manual control from the browser.

Both games run over a live WebSocket, so the phone controls feel immediate.

</details>

<details>
<summary><strong>Clock</strong></summary>

- 12 or 24-hour format
- Crossfade digit transitions
- 6 colour presets (warm white, cool white, amber, green, blue, red)
- Orbiting second trail on the border
- Minute position marker

</details>

**Access:** `http://tetris.local` | Default password: `tetris`

---

## LED Panel

> The LED Grid's wider sibling: an 8x32 panel that makes a great desk clock with scrolling effects.

<!-- Photo slot: add docs/images/led_panel.jpg, then uncomment the line below. See docs/images/README.md. -->
<!-- <p align="center"><img src="docs/images/led_panel.jpg" alt="The LED Panel showing the time on a desk" width="480"></p> -->

**Hardware:** ESP32-C3 Super Mini + 8x32 WS2812B panel (256 LEDs)<br>
**Code:** [`led_panel/`](led_panel/)

<details>
<summary><strong>Features</strong></summary>

- **18 effects**: The LED Grid's library, tuned for the 32x8 shape.
- **Clock**: A 4x6 pixel font for legibility at desk distance.
- **Games**: Tetris and Snake, playable from your phone.
- **Upside-down mounting**: Column-major serpentine mapping with a 180° rotation, as the panel sits upside down in its case.
- **OTA updates**: Upload new firmware from the web UI.

</details>

**Access:** `http://ledpanel.local` | Default password: `ledpanel`

---

## LED Tie

> A wearable LED tie built for a work event, with a "flirt mode" and an "avoidant mode" for when you hold the button.

<!-- Photo slot: add docs/images/led_tie.jpg, then uncomment the line below. See docs/images/README.md. -->
<!-- <p align="center"><img src="docs/images/led_tie.jpg" alt="The LED Tie being worn, scrolling a phrase" width="480"></p> -->

**Hardware:** ESP8266 (Wemos D1 Mini) + 70x WS2812B LEDs + SSD1306 OLED display + button<br>
**Code:** [`led_tie/`](led_tie/)

<details>
<summary><strong>Features</strong></summary>

- **14 animation modes**: With auto-cycle.
- **Scrolling phrases**: Your own, stored in EEPROM.
- **OLED display**: Shows the mode name and status.
- **One button**: A press cycles modes, a 2 s hold starts flirt mode, a 3 s hold starts avoidant mode, a double tap steps the brightness.
- **Web UI**: The tie runs its own Wi-Fi network for live control and phrase editing.

</details>

**Access:** join the tie's own Wi-Fi network, then `http://192.168.4.1`

---

## AI Camera

> An ESP32-S3 camera that captures images and classifies them on the device with MobileNet. No cloud needed.

<!-- Photo slot: add docs/images/ai_camera.jpg, then uncomment the line below. See docs/images/README.md. -->
<!-- <p align="center"><img src="docs/images/ai_camera.jpg" alt="The AI Camera and its web UI showing a classified image" width="480"></p> -->

**Hardware:** Seeed Studio XIAO ESP32S3 Sense + OV2640 camera + 8MB PSRAM<br>
**Code:** [`ai_camera/`](ai_camera/)

<details>
<summary><strong>Features</strong></summary>

- **On-device classification**: MobileNet V1 via TensorFlow Lite Micro.
- **Image buffer**: A PSRAM ring buffer holds the last 10 captures.
- **Web UI**: Live camera stream, still capture, manual tagging and classification correction.
- **Button capture**: Press to capture, with LED feedback.

</details>

**Setup:** Before compiling, generate the ML model:
```bash
cd ai_camera/tools && python3 generate_model.py
```

**Access:** `http://aicamera.local` | Default password: `aicamera`

---

## Carbon Intensity LEDs

> A WiFi-connected LED strip that visualises UK grid carbon intensity in real time. It was the first project in this collection and the one that kicked it all off.

<!-- Photo slot: add docs/images/carbon_intensity.jpg, then uncomment the line below. See docs/images/README.md. -->
<!-- <p align="center"><img src="docs/images/carbon_intensity.jpg" alt="The Carbon Intensity strip glowing green" width="480"></p> -->

**Hardware:** ESP8266 + 35x WS2812B LEDs<br>
**Code:** [`carbon_intensity/`](carbon_intensity/)

<details>
<summary><strong>Features</strong></summary>

- **Live grid data**: Queries the [UK Carbon Intensity API](https://carbonintensity.org.uk/) over HTTPS.
- **Five colours**: Green (very low), lime (low), yellow (moderate), orange (high), red (very high).
- **Wi-Fi setup**: A WiFiManager captive portal on first boot.
- **Start-up feedback**: A purple flash on boot, a rainbow sweep once connected.
- **Polling**: Checks every 30 seconds, with a 1-minute loop delay.

</details>

---

## Wobble

> A googly-eyed little character for kids, on an M5Stack AtomS3R's 128x128 screen. Tilt it, tap it, tickle it, shake it.

<p align="center"><img src="docs/images/wobble.png" alt="Eight of Wobble's faces: content, chatty, giggling, heart eyes, cross, dizzy, sick and snoring" width="560"></p>
<p align="center"><sub>Eight of its 22 faces, captured off the screen. The rest are in the <a href="wobble/wobble-guide.pdf">printable guide</a>.</sub></p>

**Hardware:** M5Stack AtomS3R (or AtomS3) and, optionally, an Atomic Battery Base<br>
**Code:** [`wobble/`](wobble/) · [Printable guide (PDF)](wobble/wobble-guide.pdf)

<details>
<summary><strong>Features</strong></summary>

- **Googly eyes**: The pupils roll towards gravity with a bit of spring, overshooting and bouncing off the edge.
- **Tap**: Says one of 30 daft lines (add your own in `lines.h`).
- **Tap twice**: *Sweet Catch*: tilt to catch falling sweets and dodge the broccoli; three lives, speeds up, high score kept in flash.
- **Tap lots**: Goes red with steam: "STOP POKING ME!"
- **Hold**: A tickle (giggling, shaking), then heart eyes.
- **Jiggle**: The face wobbles like a jelly, the pupils rattle, a wobbly grin and a giggle.
- **Shake**: Wide eyes, puffed cheeks, sweat flying; harder and it goes dizzy, then woozy with its eyes out of step; three dizzy spells in a row and it turns green and feels sick; stop and it says "phew".
- **Spin it**: Flat on a table or twirled in a hand: its pupils go round with it, then it staggers.
- **Upside down, face down, flat on its back**: Panics, complains it's dark, admires the ceiling.
- **Alive between the big moments**: Glances about and back at you, breathes, blinks (sometimes twice); its happiness builds with play and fades when it's ignored or poked, and its smile, pupils and what it says follow; its eyelids droop before it dozes.
- **Left alone**: Hums when content, gets hiccups, sneezes, yawns and trumps, asks to play when bored; a knock startles it ("woah!"); snores after 45 s.

</details>

<details>
<summary><strong>Battery</strong></summary>

- **Low power**: Runs at 80 MHz with the backlight at about a third.
- **Sleep**: After 3 minutes untouched (even upside down: it gives up fretting after 10 s) the screen and backlight go off and the chip light-sleeps until the screen is pressed. The button (G41) isn't an RTC pin, so deep sleep couldn't be woken by it.
- **Atomic Battery Base**: Reads the cell on G8 (a 1 M / 1 M divider) and shows a gauge in the corner, estimating the charge from M5Stack's voltage curve. There's no fuel gauge or charge-status pin: charging means on a computer's USB, or the voltage climbing over a minute, so a wall charger shows after about a minute. Below 15 % it asks to be fed electricity; below 5 % it naps after 20 s; on a computer's USB it doesn't nap.
- **Test builds**: `-DWOBBLE_NAP_MS=20000` naps after 20 s; `-DWOBBLE_SHOTS` adds a serial command that sends the screen back, which `tools/shots.py` uses to grab every face as a PNG.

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
| [Adafruit NeoPixel](https://github.com/adafruit/Adafruit_NeoPixel) | night_light, led_grid, led_panel, led_tie |
| [FastLED](https://github.com/FastLED/FastLED) | carbon_intensity |
| [WiFiManager](https://github.com/tzapu/WiFiManager) (tzapu) | night_light, led_grid, led_panel, ai_camera, carbon_intensity |
| [PubSubClient](https://github.com/knolleary/pubsubclient) | night_light, led_grid |
| [ArduinoJson](https://github.com/bblanchon/ArduinoJson) | led_grid, led_panel, carbon_intensity |
| [WebSockets](https://github.com/Links2004/arduinoWebSockets) | led_grid, led_panel |
| [Adafruit SSD1306](https://github.com/adafruit/Adafruit_SSD1306) + [Adafruit GFX](https://github.com/adafruit/Adafruit-GFX-Library) | led_tie |
| [TensorFlowLite_ESP32](https://github.com/tanakamasayuki/Arduino_TensorFlowLite_ESP32) | ai_camera |
| [M5Unified](https://github.com/m5stack/M5Unified) + [M5GFX](https://github.com/m5stack/M5GFX) | wobble |

### Initial Setup

The projects with a web UI (Night Light, LED Grid, LED Panel, AI Camera) all set up the same way:

1. **Flash the firmware** over USB the first time, then OTA after that.
2. **Join the setup network** the device creates (e.g. "NightLight-Setup").
3. **Pick your Wi-Fi** in the captive portal, which opens on its own on your phone.
4. **Open the web UI** at `http://<hostname>.local` from any device on your network.

Carbon Intensity uses the same captive portal but has no web UI. LED Tie and Wobble don't join your network at all.

All default passwords can be changed on each device's Settings page.

### Flashing

<details>
<summary><strong>First flash over USB (ESP32-C3 boards)</strong></summary>

Connect the board with a data-capable USB cable. If the port isn't detected, hold the BOOT button while plugging in.

```bash
arduino-cli upload \
  --fqbn esp32:esp32:nologo_esp32c3_super_mini \
  --port /dev/cu.usbmodem101 \
  --input-dir build/esp32.esp32.nologo_esp32c3_super_mini/
```

</details>

<details>
<summary><strong>OTA updates over Wi-Fi (LED Grid, LED Panel)</strong></summary>

Once the device is on your network, its `build.sh` updates it wirelessly:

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

The script compresses the HTML pages, compiles the firmware and uploads it through the device's web UI.

</details>

---

## Licence

MIT. See [LICENSE](LICENSE) for details.
