#pragma once
// Sweet Catch: tilt Wobble left and right to catch the sweets. Broccoli costs a life.
#include "face.h"

namespace game {

struct Item { float x, y, v; bool veg, live; uint16_t col; };

constexpr int kItems = 6;
Item items[kItems];
float mx;
int score, lives, best;
uint32_t started, nextDrop, yuckUntil, yumUntil, overAt;
bool over, record;

const uint16_t kSweets[] = {0xF800, 0xFFE0, 0x07FF, 0xF81F, 0xFD20, 0x07E0};

void begin(int best_so_far, uint32_t now) {
    for (auto& it : items) it.live = false;
    mx = 64, score = 0, lives = 3, best = best_so_far;
    started = now, nextDrop = now + 1800, yuckUntil = yumUntil = 0;
    over = record = false;
}

void drop(uint32_t now) {
    for (auto& it : items) {
        if (it.live) continue;
        it = {(float)random(12, 116), 14.f, 0.9f + score * 0.06f + random(40) / 100.f, random(100) < 22, true,
              kSweets[random(6)]};
        break;
    }
    nextDrop = now + max(350, 1100 - score * 35);
}

void sweet(M5Canvas& c, const Item& it) {
    const int x = it.x, y = it.y;
    c.fillTriangle(x - 5, y, x - 10, y - 4, x - 10, y + 4, it.col);
    c.fillTriangle(x + 5, y, x + 10, y - 4, x + 10, y + 4, it.col);
    c.fillCircle(x, y, 5, it.col);
    c.fillCircle(x - 2, y - 2, 1, TFT_WHITE);
}

void broccoli(M5Canvas& c, const Item& it) {
    const int x = it.x, y = it.y;
    c.fillRect(x - 2, y, 4, 8, 0x9FD3);
    c.fillCircle(x - 4, y - 1, 4, 0x2C44);
    c.fillCircle(x + 4, y - 1, 4, 0x2C44);
    c.fillCircle(x, y - 5, 5, 0x3D45);
}

// One frame. Returns false once the game is over and its score has been shown.
bool tick(M5Canvas& c, float tilt, uint32_t now) {
    c.fillSprite(0x18E3);

    if (over) {
        face::text(c, "GAME\nOVER", 64, 30, &fonts::FreeSansBold12pt7b, TFT_WHITE);
        char s[24];
        snprintf(s, sizeof s, "score %d", score);
        face::text(c, s, 64, 76, &fonts::FreeSansBold9pt7b, TFT_YELLOW);
        if (record && (now / 300) % 2) face::text(c, "NEW RECORD!", 64, 102, &fonts::FreeSansBold9pt7b, 0x07FF);
        if (!record) { snprintf(s, sizeof s, "best %d", best); face::text(c, s, 64, 102, &fonts::Font2, TFT_LIGHTGREY); }
        return now - overAt < 4000;
    }

    if (now - started < 1800) {
        face::text(c, now - started < 900 ? "READY?" : "TILT ME!", 64, 64, &fonts::FreeSansBold12pt7b, TFT_YELLOW);
        return true;
    }

    mx = constrain(mx + tilt * 7.f, 14.f, 114.f);
    if (now >= nextDrop) drop(now);

    for (auto& it : items) {
        if (!it.live) continue;
        it.y += it.v * 2.2f;
        if (it.y > 92 && it.y < 112 && fabsf(it.x - mx) < 15) {
            it.live = false;
            if (it.veg) { --lives; yuckUntil = now + 700; }
            else { ++score; yumUntil = now + 300; }
        } else if (it.y > 132) {
            it.live = false;
        }
        if (it.live) it.veg ? broccoli(c, it) : sweet(c, it);
    }

    // Wobble at the bottom, mouth open.
    const uint16_t skin = now < yuckUntil ? 0x5E2A : 0x1A3F;
    c.fillCircle(mx, 112, 18, skin);
    face::eye(c, mx - 7, 104, 0, -0.6f, 6, 3);
    face::eye(c, mx + 7, 104, 0, -0.6f, 6, 3);
    c.fillEllipse(mx, 116, 7, now < yumUntil ? 2 : 5, TFT_BLACK);

    char s[8];
    snprintf(s, sizeof s, "%d", score);
    c.setFont(&fonts::FreeSansBold9pt7b);
    c.setTextColor(TFT_WHITE);
    c.setTextDatum(top_left);
    c.drawString(s, 4, 2);
    for (int i = 0; i < lives; ++i) face::heart(c, 118 - i * 14, 9, 5, 0xF800);
    if (now < yuckUntil) face::text(c, "YUCK!", 64, 56, &fonts::FreeSansBold12pt7b, 0x5E2A);

    if (lives <= 0) {
        over = true, overAt = now, record = score > best;
        if (record) best = score;
    }
    return true;
}

}  // namespace game
