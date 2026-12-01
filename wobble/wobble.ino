// Wobble: a little character for an M5Stack AtomS3 / AtomS3R.
//
//   tilt it        the googly eyes roll about
//   tap            it says something daft
//   tap twice      Sweet Catch: tilt to catch sweets, dodge the broccoli
//   tap lots       it gets cross
//   hold           a tickle (and it loves you for it)
//   jiggle         a wobbly giggle; the face wobbles like a jelly and the pupils rattle
//   shake          wide eyes and flying sweat; harder, dizzy then woozy; too much and it feels sick;
//                  stop and it says "phew"
//   spin it        its eyes go round with it, then it staggers
//   upside down    it panics; face down, it's dark in there
//   battery        a gauge in the corner (Atomic Battery Base); hungry when low, delighted when
//                  plugged in
//   leave it       it looks about, breathes, hums, hiccups, sneezes, yawns, trumps, gets bored;
//                  after 45 s it snores, after 3 min the screen goes off
//                  and it light-sleeps until tapped
//
// On a battery: 80 MHz, the backlight at about a third, and after 3 min of nobody touching it the
// screen and backlight go off and the chip light-sleeps until the screen is pressed.
//
// Build: arduino-cli compile --fqbn esp32:esp32:esp32s3:CDCOnBoot=cdc,FlashSize=8M,PSRAM=disabled .
#include <M5Unified.h>
#include <Preferences.h>
#include <driver/gpio.h>
#include "face.h"
#include "lines.h"
#include "game.h"
#include "battery.h"
#include "life.h"
#include "motion.h"

// Which way is down on the screen, from the accelerometer (calibrated on the board).
constexpr float kSX = -1.f, kSY = 1.f, kSZ = 1.f;
#ifndef WOBBLE_NAP_MS
#define WOBBLE_NAP_MS 180000      // -DWOBBLE_NAP_MS=20000 to test the nap without waiting
#endif
constexpr uint32_t kSnoreAfter = min(45000, WOBBLE_NAP_MS / 2), kScreenOffAfter = WOBBLE_NAP_MS;
constexpr gpio_num_t kButton = GPIO_NUM_41;

M5Canvas c(&M5.Display);
Preferences prefs;

enum Mood { IDLE, TALK, CROSS, TICKLE, LOVE, DIZZY, SICK, UPSIDE, FACEDOWN, FLAT, SNEEZE, FART, YAWN, HUNGRY, PLUGIN, SURPRISED, HICCUP, HUM, SPIN, STAGGER, PHEW, ASLEEP, GAME };
bool wasCharging;
uint32_t lastHungry;
Mood mood = TALK;
uint32_t now, moodAt, moodUntil, lastPoke, blinkAt, upsideSince, faceDownSince, flatSince, lastFlat;
const char* line = "Hello!\nI'm\nWobble";

float px, py, vx, vy;            // the pupils, a ball on a spring
float gx, gy = 1, gz;            // gravity, in screen terms: +x right, +y down, +z into the screen
float shake;                     // how hard it has been shaken lately
float jolt;                      // how hard it was knocked just now
float gyroZ;                     // turning, deg/s, about z or y, whichever is more
int dizzies;                     // dizzy spells in the last little while
uint32_t lastDizzy;

void set(Mood m, uint32_t ms, const char* l = nullptr) {
    mood = m, moodAt = now, moodUntil = now + ms, line = l;
}

uint16_t rgb(uint8_t r, uint8_t g, uint8_t b) { return c.color565(r, g, b); }

// Light sleep with the screen and backlight off until the button is pressed. The button (G41) isn't
// an RTC pin, so deep sleep couldn't be woken by it; light sleep keeps everything in RAM instead.
void nap() {
    Serial.println("[wobble] napping");
    Serial.flush();
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.sleep();
    gpio_wakeup_enable(kButton, GPIO_INTR_LOW_LEVEL);
    esp_sleep_enable_gpio_wakeup();
    esp_light_sleep_start();
    gpio_wakeup_disable(kButton);
    M5.Display.wakeup();
    Serial.println("[wobble] awake");
    M5.update();
    now = millis();
    lastPoke = now;
    set(TALK, 2500, pick(kWake));
}

void sense() {
    float ax, ay, az;
    if (!M5.Imu.isEnabled() || !M5.Imu.getAccel(&ax, &ay, &az)) {
        gx = sinf(now / 900.f) * 0.7f, gy = 0.5f, gz = 0;   // no IMU: look about on its own
        return;
    }
    const float mag = sqrtf(ax * ax + ay * ay + az * az);
    jolt = fabsf(mag - 1.f);
    float rx, ry, rz;
    // Spun flat on a table it turns about z; twirled in a hand, about y. Take whichever is bigger.
    if (M5.Imu.getGyro(&rx, &ry, &rz)) gyroZ = fabsf(rz) > fabsf(ry) ? rz : ry;
    shake = shake * 0.9f + jolt;
    gx += (kSX * ax - gx) * 0.3f, gy += (kSY * ay - gy) * 0.3f, gz += (kSZ * az - gz) * 0.3f;

    static uint32_t dbg;
    if (now - dbg > 2000) { dbg = now; Serial.printf("[imu] ax %.2f ay %.2f az %.2f shake %.2f spin %.0f · [bat] %.0f mV %d%%%s%s\n", ax, ay, az, motion::level, motion::spin, battery::mv, battery::pct,
                                       battery::plugged ? " usb" : "", battery::charging ? " charging" : ""); }
}

// Googly pupils: pulled towards gravity, overshooting and bouncing off the edge of the eye.
void pupils() {
    float tx, ty;
    life::target(gx, gy, tx, ty);
    if (mood == TALK || mood == LOVE) tx = 0, ty = -0.5f;      // looking up at you
    if (mood == HUM) tx *= 0.3f, ty = -0.3f;
    vx -= motion::dx * 1.6f, vy -= motion::dy * 1.6f;          // they lag behind a shove, and rattle
    if (mood == SPIN) tx = cosf(motion::spinAngle), ty = sinf(motion::spinAngle);
    if (mood == STAGGER) tx = sinf(now / 260.f), ty = cosf(now / 410.f) * 0.6f;
    vx = (vx + (tx - px) * 0.12f) * 0.86f;
    vy = (vy + (ty - py) * 0.12f) * 0.86f;
    px += vx, py += vy;
    const float r = sqrtf(px * px + py * py);
    if (r > 1.f) { px /= r, py /= r, vx *= -0.5f, vy *= -0.5f; }
}

void buttons() {
    auto& b = M5.BtnA;
    if (b.wasPressed()) lastPoke = now;
    if (mood == GAME) return;
    if (mood == ASLEEP && b.wasPressed()) { set(TALK, 2500, pick(kWake)); return; }
    if (b.wasHold()) set(TICKLE, 60000);
    if (mood == TICKLE && b.wasReleased()) { life::cheer(0.3f); set(LOVE, 2200, "I love\nyou!"); return; }
    if (b.wasDecideClickCount()) {
        const int n = b.getClickCount();
        if (n == 1) { life::cheer(0.1f); set(TALK, 2600, life::happy < 0.35f ? pick(kGrumpy) : pick(kChat)); }
        else if (n == 2) { game::begin(prefs.getInt("best", 0), now); mood = GAME; }
        else { life::cheer(-0.3f); set(CROSS, 2200, pick(kCross)); }
    }
}

void moods() {
    if (mood == GAME || mood == TICKLE) return;
    const bool busy = mood != IDLE && mood != ASLEEP && now < moodUntil;

    if (motion::spinning() && mood != SICK) {
        if (mood != SPIN) set(SPIN, 600, pick(kSpin));
        moodUntil = now + 500, lastPoke = now;
        return;
    }
    if (mood == SPIN && now >= moodUntil) { set(STAGGER, 2200, "woozy..."); return; }
    if (mood == DIZZY && now >= moodUntil) { set(STAGGER, 1800, "wibble\nwobble"); return; }
    if (shake > 2.5f && mood != SICK) {
        if (mood != DIZZY) {
            dizzies = now - lastDizzy < 15000 ? dizzies + 1 : 1;
            lastDizzy = now;
        }
        lastPoke = now;
        if (dizzies >= 3) { life::cheer(-0.2f); set(SICK, 3500, "I feel\nsick..."); dizzies = 0; }
        else set(DIZZY, 2200);
        return;
    }

    // Upside down or face down: hold it there a moment before it notices. Left like that, it
    // gives up after 10 s and dozes off as usual, so a board left upside down still sleeps.
    upsideSince = gy < -0.7f ? (upsideSince ? upsideSince : now) : 0;
    faceDownSince = gz < -0.8f ? (faceDownSince ? faceDownSince : now) : 0;
    flatSince = gz > 0.85f ? (flatSince ? flatSince : now) : 0;
    const auto fretting = [](uint32_t since) { return since && now - since > 700 && now - since < 10000; };
    if (fretting(upsideSince)) {
        if (mood != UPSIDE) set(UPSIDE, 1500, pick(kUpside)), lastPoke = now;
        moodUntil = now + 600;
        return;
    }
    if (fretting(faceDownSince)) {
        if (mood != FACEDOWN) set(FACEDOWN, 1500, pick(kFaceDown));
        moodUntil = now + 600;
        return;
    }
    // Plugged in or out: say so, whatever it was doing.
    if (battery::charging != wasCharging) {
        wasCharging = battery::charging, lastPoke = now;
        set(PLUGIN, 2500, battery::charging ? "ooh,\nelectricity!" : "bye bye,\nwire");
        return;
    }
    // A knock or a bump it didn't expect, too short to be a shake.
    if ((mood == IDLE || mood == ASLEEP) && jolt > 0.6f && shake < 2.5f && now - lastPoke > 800) {   // a tap jolts it too
        set(SURPRISED, 1000, mood == ASLEEP ? "WHA?!" : pick(kStartled));
        lastPoke = now;
        return;
    }
    if (busy) return;
    if (mood == IDLE && motion::settled(now)) {
        motion::peak = 0;
        motion::wvy -= 6;                         // a little bounce as it settles
        life::cheer(0.05f);
        set(PHEW, 1300, pick(kPhew));
        return;
    }
    if (motion::jiggled() || motion::shaken()) lastPoke = now;

    if (mood != IDLE && mood != ASLEEP) mood = IDLE, moodAt = now;
    // On a computer's USB there's no battery to save. Nearly flat, it naps sooner.
    if (!battery::plugged && now - lastPoke > (battery::flat() ? 20000 : kScreenOffAfter)) { nap(); return; }
    if (now - lastPoke > kSnoreAfter) { if (mood != ASLEEP) set(ASLEEP, 0); return; }
    if (mood == ASLEEP) mood = IDLE;

    // Now and then, while nobody's looking.
    if (now - moodAt > 5000 && random(1000) < 4) {
        const uint32_t idle = now - lastPoke;
        switch (random(7)) {
            case 0: set(SNEEZE, 2400); break;
            case 1: set(FART, 2600, "oops"); break;
            case 2: set(YAWN, 2000); break;
            case 3: set(HICCUP, 6000); break;
            case 4: if (life::happy > 0.55f) set(HUM, 4500); break;
            case 5: if (idle > 15000) set(TALK, 2600, pick(kBored)); break;
            default: set(TALK, 2600, life::happy < 0.35f ? pick(kGrumpy) : pick(kChat)); break;
        }
    }
    if (battery::low() && now - lastHungry > 60000) {
        lastHungry = now;
        set(HUNGRY, 3000, "feed me\nelectricity!");
        return;
    }
    if (flatSince && now - flatSince > 6000 && now - lastFlat > 30000) {
        lastFlat = now;
        set(FLAT, 2500, pick(kFlat));
    }
}

// A lightning bolt centred on (x, y).
void bolt(M5Canvas& c, int x, int y, float k, uint16_t col) {
    auto P = [&](float dx, float dy) { return std::make_pair(x + (int)(dx * k), y + (int)(dy * k)); };
    auto a = P(3, -12), b = P(-6, 2), d = P(0, 2), e = P(-3, 12), f = P(6, -2), g = P(0, -2);
    c.fillTriangle(a.first, a.second, b.first, b.second, d.first, d.second, col);
    c.fillTriangle(a.first, a.second, d.first, d.second, g.first, g.second, col);
    c.fillTriangle(e.first, e.second, f.first, f.second, g.first, g.second, col);
    c.fillTriangle(e.first, e.second, g.first, g.second, d.first, d.second, col);
}

// A battery outline w x h at (x, y), filled to the charge; red when low.
void cell(M5Canvas& c, int x, int y, int w, int h, bool big = false) {
    const int pct = max(battery::pct, 0);
    const uint16_t fill = battery::charging ? TFT_YELLOW : pct < 15 ? TFT_RED : pct < 40 ? TFT_ORANGE : TFT_GREEN;
    c.fillRoundRect(x - 1, y - 1, w + 2, h + 2, 2, TFT_BLACK);
    c.drawRoundRect(x, y, w, h, 2, TFT_WHITE);
    c.fillRect(x + w, y + h / 4, big ? 4 : 2, h / 2, TFT_WHITE);
    const int inner = (w - 4) * pct / 100;
    if (inner > 0) c.fillRect(x + 2, y + 2, inner, h - 4, fill);
    if (battery::charging) bolt(c, x + w / 2, y + h / 2, h / 26.f, TFT_BLACK);
}

// The corner gauge, only with a battery fitted.
void gauge(M5Canvas& c, int x, int y) {
    if (battery::present) cell(c, x, y, 16, 8);
}

// Puts the frame on the screen, shifted by (jx, jy), filling the strips that uncovers.
void present(int jx, int jy) {
    jx = constrain(jx, -10, 10), jy = constrain(jy, -10, 10);
    const uint16_t bg = c.readPixel(0, 64);
    c.pushSprite(jx, jy);
    if (jx > 0) M5.Display.fillRect(0, 0, jx, 128, bg);
    if (jx < 0) M5.Display.fillRect(128 + jx, 0, -jx, 128, bg);
    if (jy > 0) M5.Display.fillRect(0, 0, 128, jy, bg);
    if (jy < 0) M5.Display.fillRect(0, 128 + jy, 128, -jy, bg);
}

void draw() {
    const float t = now / 1000.f, age = (now - moodAt) / 1000.f;
    const bool blink = life::blinking(now);
    int jx = 0, jy = 0;   // the whole face, jiggled

    switch (mood) {
        case IDLE: case FLAT: {
            const uint16_t bg = 0x1A3F;
            c.fillSprite(bg);
            const float b = life::breath(now);
            const int ey = 46 + (int)(b * 1.5f), my = 80 + (int)(b * 2.5f);
            const int pr = (int)(life::pupil + 0.5f);
            face::eye(c, 36, ey, px, py, 21, pr);
            face::eye(c, 92, ey, px, py, 21, pr);
            if (blink) face::shut(c, 36, ey), face::shut(c, 92, ey);
            else if (life::drowsy > 0) {
                face::lid(c, 36, ey, 21, life::drowsy * 0.75f, bg);
                face::lid(c, 92, ey, 21, life::drowsy * 0.75f, bg);
            }
            const float h = life::happy;
            if (motion::shaken()) {               // shaken: wide eyes, puffed cheeks, sweat flying
                face::eye(c, 36, ey, px, py, 23, 5);
                face::eye(c, 92, ey, px, py, 23, 5);
                face::wobbly(c, my + 10, t * 25);
                c.fillCircle(20, my + 4, 10, 0xFB2C);
                c.fillCircle(108, my + 4, 10, 0xFB2C);
                for (int i = 0; i < 4; ++i) {
                    const float a = -2.6f + i * 0.6f + (i % 2 ? 0.2f : -0.2f);
                    const float d = 34 + fmodf(t * 120 + i * 13, 30);
                    face::drop(c, 64 + (int)(cosf(a) * d * 1.2f), 46 + (int)(sinf(a) * d), 0x9F3F);
                }
                face::text(c, (now / 120) % 2 ? "w-w-whoa" : "w-whoa-oa", 64, 116, &fonts::Font2, TFT_WHITE);
                break;
            }
            if (motion::jiggled()) {              // jiggled: a wobbly grin and a giggle
                face::wobbly(c, my + 10, t * 18);
                face::cheeks(c, my + 4);
                for (int i = 0; i < 2; ++i) {     // motion lines
                    c.drawArc(64, 64, 58 + i * 5, 57 + i * 5, 160, 200, TFT_WHITE);
                    c.drawArc(64, 64, 58 + i * 5, 57 + i * 5, 340, 380, TFT_WHITE);
                }
                if (life::happy > 0.4f) face::text(c, "hehe", 64, 116, &fonts::Font2, TFT_WHITE);
                break;
            }
            if (h > 0.8f) { face::smile(c, my, 24); face::open(c, my + 9, 0.35f); }
            else if (h > 0.45f) face::smile(c, my, 14 + (int)(h * 12));
            else if (h > 0.25f) c.fillRoundRect(50, my + 10, 28, 5, 2, TFT_WHITE);
            else face::frown(c, my + 24, 14);
            if (h > 0.45f) face::cheeks(c, my + 4);
            if (mood == FLAT) face::bubble(c, line, 80);
            break;
        }
        case SPIN: {
            c.fillSprite(rgb(0, 160, 160));
            face::eye(c, 36, 46, px, py, 21, 8);
            face::eye(c, 92, 46, px, py, 21, 8);
            face::open(c, 90, 0.7f);
            face::text(c, line, 64, 118, &fonts::FreeSansBold9pt7b, TFT_WHITE);
            break;
        }
        case STAGGER: {
            c.fillSprite(rgb(120, 60, 200));
            jx = (int)(sinf(t * 5) * 4);
            face::eye(c, 36, 44, px, py, 21, 8);
            face::eye(c, 92, 48, -py, px, 19, 8);    // the eyes have stopped agreeing
            face::wobbly(c, 86, t * 8);
            face::text(c, line, 64, 112, &fonts::Font2, TFT_WHITE);
            break;
        }
        case PHEW: {
            c.fillSprite(0x1A3F);
            face::squint(c, 36, 46);
            face::squint(c, 92, 46);
            c.fillEllipse(64, 86, 6, 4, TFT_BLACK);
            face::drop(c, 108, 26, 0x9F3F);
            face::text(c, line, 64, 114, &fonts::FreeSansBold9pt7b, TFT_WHITE);
            break;
        }
        case SURPRISED: {
            c.fillSprite(0x1A3F);
            jy = (now - moodAt) < 120 ? -4 : 0;
            face::eye(c, 36, 44, 0, 0, 24, 5);
            face::eye(c, 92, 44, 0, 0, 24, 5);
            face::open(c, 92, 0.25f);
            face::text(c, line, 64, 116, &fonts::FreeSansBold9pt7b, TFT_YELLOW);
            break;
        }
        case HICCUP: {
            c.fillSprite(0x1A3F);
            static const float kHics[] = {0.3f, 1.4f, 2.3f, 3.7f, 4.5f, 5.6f};
            bool hic = false;
            for (float h : kHics) hic |= age >= h && age < h + 0.3f;
            jy = hic ? -5 : 0;
            face::eye(c, 36, 46, px, py, 21, hic ? 6 : 9);
            face::eye(c, 92, 46, px, py, 21, hic ? 6 : 9);
            if (hic) { face::open(c, 88, 0.3f); face::text(c, "hic!", 104, 108, &fonts::FreeSansBold9pt7b, TFT_WHITE); }
            else c.fillRoundRect(52, 88, 24, 5, 2, TFT_WHITE);
            break;
        }
        case HUM: {
            c.fillSprite(0x1A3F);
            const int sway = (int)(sinf(t * 3) * 3);
            face::squint(c, 36 + sway, 46);
            face::squint(c, 92 + sway, 46);
            c.fillCircle(64 + sway, 86, 5, TFT_BLACK);
            face::cheeks(c, 80);
            for (int i = 0; i < 3; ++i) {
                const float k = fmodf(age * 0.8f + i / 3.f, 1.f);
                face::note(c, 76 + (int)(k * 40) + (int)(sinf(k * 9) * 4), 84 - (int)(k * 70), TFT_WHITE);
            }
            break;
        }
        case TALK: {
            c.fillSprite(0x1A3F);
            face::eye(c, 36, 28, px, py, 18, 8);
            face::eye(c, 92, 28, px, py, 18, 8);
            face::bubble(c, line, 58);
            break;
        }
        case CROSS: {
            c.fillSprite(rgb(200, 20, 20));
            jx = random(5) - 2;
            face::eye(c, 36, 48, 0, 0.2f, 20, 7);
            face::eye(c, 92, 48, 0, 0.2f, 20, 7);
            face::brows(c, true);
            for (int i = 0; i < 3; ++i) {   // steam
                const int y = 22 - (int)(fmodf(t * 40 + i * 9, 26));
                c.fillCircle(6 + i * 4, y, 4, TFT_LIGHTGREY);
                c.fillCircle(122 - i * 4, y, 4, TFT_LIGHTGREY);
            }
            face::bubble(c, line, 78);
            break;
        }
        case TICKLE: {
            c.fillSprite(rgb(255, 120, 170));
            jx = (int)(sinf(t * 40) * 4), jy = (int)(cosf(t * 33) * 2);
            face::squint(c, 36, 46);
            face::squint(c, 92, 46);
            face::open(c, 84, 0.6f + 0.4f * fabsf(sinf(t * 18)));
            face::cheeks(c, 76);
            face::text(c, (now / 250) % 2 ? "hehehe" : "HAHAHA", 64, 116, &fonts::FreeSansBold9pt7b, TFT_WHITE);
            break;
        }
        case LOVE: {
            c.fillSprite(rgb(255, 120, 170));
            const int s = 13 + (int)(3 * sinf(t * 10));
            face::heart(c, 36, 40, s, TFT_RED);
            face::heart(c, 92, 40, s, TFT_RED);
            face::text(c, line, 64, 96, &fonts::FreeSansBold9pt7b, TFT_WHITE);
            break;
        }
        case DIZZY: {
            c.fillSprite(rgb(120, 60, 200));
            jx = (int)(sinf(t * 9) * 3);
            face::swirl(c, 36, 46, t * 12);
            face::swirl(c, 92, 46, -t * 12);
            face::text(c, "WHEEE!", 64, 100, &fonts::FreeSansBold12pt7b, TFT_YELLOW);
            break;
        }
        case SICK: {
            c.fillSprite(rgb(90, 160, 40));
            face::swirl(c, 36, 40, t * 3);
            face::swirl(c, 92, 40, -t * 3);
            face::wobbly(c, 80, t * 6);
            face::text(c, line, 64, 110, &fonts::Font2, TFT_WHITE);
            break;
        }
        case UPSIDE: {
            c.fillSprite(rgb(255, 140, 0));
            jx = random(5) - 2;
            // Drawn upside down so it reads the right way up to whoever is holding it.
            face::eye(c, 92, 82, -px, -py, 22, 6);
            face::eye(c, 36, 82, -px, -py, 22, 6);
            c.fillEllipse(64, 34, 12, 10, TFT_BLACK);
            c.setRotation(2);
            face::text(c, line, 64, 22, &fonts::Font2, TFT_WHITE);
            c.setRotation(0);
            break;
        }
        case FACEDOWN: {
            c.fillSprite(TFT_BLACK);
            face::eye(c, 36, 46, px, py, 12, 5);
            face::eye(c, 92, 46, px, py, 12, 5);
            face::text(c, line, 64, 96, &fonts::Font2, TFT_WHITE);
            break;
        }
        case SNEEZE: {
            c.fillSprite(0x1A3F);
            if (age < 1.6f) {   // ah... ah...
                const float a = age / 1.6f;
                face::squint(c, 36, 46 + (int)(a * 4));
                face::squint(c, 92, 46 + (int)(a * 4));
                face::open(c, 88, a);
                face::text(c, age < 0.8f ? "ah..." : "ah... AH...", 64, 116, &fonts::Font2, TFT_WHITE);
            } else {            // ACHOO
                jx = random(9) - 4, jy = random(9) - 4;
                face::shut(c, 36, 46);
                face::shut(c, 92, 46);
                face::open(c, 84, 1);
                for (int i = 0; i < 10; ++i)
                    c.fillCircle(30 + (i * 37) % 70, 70 + (i * 23) % 50, 2, 0x9FF3);
                face::text(c, "ACHOO!", 64, 22, &fonts::FreeSansBold12pt7b, TFT_YELLOW);
            }
            break;
        }
        case FART: {
            c.fillSprite(0x1A3F);
            face::eye(c, 36, 46, 0.8f, 0.3f);
            face::eye(c, 92, 46, 0.8f, 0.3f);
            face::frown(c, 98, 14);
            const int rise = (int)(age * 25);
            face::cloud(c, 4, 120 - rise, rgb(140, 200, 60));
            face::cloud(c, 90, 128 - rise, rgb(120, 180, 50));
            if (age > 0.5f) face::text(c, line, 64, 16, &fonts::FreeSansBold9pt7b, TFT_WHITE);
            break;
        }
        case YAWN: {
            c.fillSprite(0x1A3F);
            const float o = sinf(min(age / 2.f, 1.f) * 3.14159f);
            face::squint(c, 36, 40);
            face::squint(c, 92, 40);
            face::open(c, 84, o);
            break;
        }
        case ASLEEP: {
            c.fillSprite(0x0841);
            face::shut(c, 36, 50);
            face::shut(c, 92, 50);
            const int r = 5 + (int)(4 * (1 + sinf(t * 1.6f)));
            c.drawCircle(64, 88, r, TFT_WHITE);
            const int z = (now / 700) % 3;
            face::text(c, "z", 96, 30 - z * 4, &fonts::FreeSansBold9pt7b, TFT_LIGHTGREY);
            if (z > 0) face::text(c, "Z", 110, 16 - z * 3, &fonts::FreeSansBold12pt7b, TFT_LIGHTGREY);
            break;
        }
        case HUNGRY: {
            c.fillSprite(rgb(90, 90, 120));
            face::eye(c, 36, 40, 0, 0.6f, 20, 8);
            face::eye(c, 92, 40, 0, 0.6f, 20, 8);
            c.fillRect(14, 18, 44, 22, rgb(90, 90, 120));   // droopy lids
            c.fillRect(70, 18, 44, 22, rgb(90, 90, 120));
            cell(c, 44, 64, 40, 18, true);
            face::text(c, line, 64, 104, &fonts::Font2, TFT_WHITE);
            break;
        }
        case PLUGIN: {
            const bool in = battery::charging;
            c.fillSprite(in ? rgb(255, 200, 0) : rgb(90, 90, 120));
            face::eye(c, 36, 34, 0, -0.5f, 18, 8);
            face::eye(c, 92, 34, 0, -0.5f, 18, 8);
            if (in) bolt(c, 64, 70, 1.6f, TFT_WHITE);
            else face::frown(c, 82, 14);
            face::text(c, line, 64, 108, &fonts::Font2, in ? TFT_BLACK : TFT_WHITE);
            break;
        }
        case GAME: break;
    }
    if (mood != PLUGIN && mood != HUNGRY) gauge(c, 107, 3);
    if (mood == ASLEEP && battery::present) {
        char s[8];
        snprintf(s, sizeof s, "%d%%", battery::pct);
        face::text(c, s, 64, 118, &fonts::Font0, TFT_DARKGREY);
    }
    present(jx + motion::ox(), jy + motion::oy());
}

#ifdef WOBBLE_SHOTS
// Screenshots for the guide: "shot <mood> <ms> [line]" over serial holds that mood, then after
// <ms> sends "SHOT <mood> 32768" and the screen as raw RGB565.
int shotMood = -1;
uint32_t shotStart, shotAt;
char shotLine[48];

void shots() {
    static char buf[64];
    static int n = 0;
    while (Serial.available()) {
        const char ch = Serial.read();
        if (ch != '\n' && n < 63) { buf[n++] = ch; continue; }
        buf[n] = 0, n = 0;
        int m, ms, used = 0;
        if (sscanf(buf, "shot %d %d %n", &m, &ms, &used) < 2) continue;
        strlcpy(shotLine, buf + used, sizeof shotLine);
        for (char* q = shotLine; *q; ++q) if (*q == '|') *q = '\n';
        set((Mood)m, 60000, shotLine);
        shotMood = m, shotStart = now, shotAt = now + ms, lastPoke = now;
    }
    if (shotMood >= 0) mood = (Mood)shotMood, moodAt = shotStart, moodUntil = now + 60000, line = shotLine;
}

void shoot() {
    if (shotMood < 0 || now < shotAt) return;
    Serial.printf("SHOT %d 32768\n", shotMood);
    Serial.write((const uint8_t*)c.getBuffer(), 128 * 128 * 2);
    Serial.flush();
    shotMood = -1;
}
#endif

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    Serial.begin(115200);
    M5.Display.setRotation(0);
    M5.Display.setBrightness(90);    // easy on the battery
    setCpuFrequencyMhz(80);          // a third of the power of 240 MHz, and plenty for 128 x 128
    M5.BtnA.setHoldThresh(600);
    c.createSprite(128, 128);
    prefs.begin("wobble", false);
    battery::begin();
    battery::tick(millis());
    wasCharging = battery::charging;
    randomSeed(esp_random());
    now = millis();
    lastPoke = now;
    set(TALK, 2500, line);
    Serial.printf("[wobble] board %d, imu %d\n", (int)M5.getBoard(), (int)M5.Imu.getType());
}

void loop() {
    M5.update();
    now = millis();
    sense();
    battery::tick(now);
    motion::tick(now, gx, gy, life::restX, life::restY, gyroZ, shake);
    life::tick(now, gx, gy, now - lastPoke, kSnoreAfter, mood == SURPRISED || motion::shaken() ? 5.f : motion::jiggled() ? 7.f : mood == LOVE ? 11.f : 8.f + life::happy * 2.f);
    pupils();

    if (mood == GAME) {
        if (M5.BtnA.wasPressed()) lastPoke = now;
        if (!game::tick(c, gx, now)) {
            if (game::record) prefs.putInt("best", game::best);
            life::cheer(0.2f);
            set(TALK, 2500, game::record ? "I'm the\nCHAMPION!" : "again!\nagain!");
            lastPoke = now;
        } else {
            c.pushSprite(0, 0);
        }
        delay(25);
        return;
    }

    buttons();
    moods();
#ifdef WOBBLE_SHOTS
    shots();
#endif
    draw();
#ifdef WOBBLE_SHOTS
    shoot();
#endif
    delay(25);
}
