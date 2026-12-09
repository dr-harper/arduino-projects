#pragma once
// Wobble's face parts: eyes, mouths, brows and bits, drawn into the canvas.
#include <M5Unified.h>

namespace face {

// A googly eye: the pupil sits at (ox, oy), each -1..1, inside the white.
inline void eye(M5Canvas& c, int cx, int cy, float ox, float oy, int r = 21, int pupil = 9) {
    c.fillCircle(cx, cy, r, TFT_WHITE);
    const int px = cx + (int)(ox * (r - pupil - 2)), py = cy + (int)(oy * (r - pupil - 2));
    c.fillCircle(px, py, pupil, TFT_BLACK);
    c.fillCircle(px - pupil / 3, py - pupil / 3, pupil > 5 ? 2 : 1, TFT_WHITE);
}

inline void shut(M5Canvas& c, int cx, int cy) { c.fillRoundRect(cx - 18, cy - 2, 36, 5, 2, TFT_WHITE); }

// An eyelid closed the given fraction (0..1) of the way down an eye of radius r, in the face's colour.
inline void lid(M5Canvas& c, int cx, int cy, int r, float shut, uint16_t bg) {
    const int h = (int)(2 * r * shut);
    if (h <= 0) return;
    c.fillRect(cx - r - 1, cy - r - 1, 2 * r + 3, h + 1, bg);
    c.drawWideLine(cx - r + 3, cy - r + h, cx + r - 3, cy - r + h, 1.5f, TFT_WHITE);
}

// A sweat drop at (x, y).
inline void drop(M5Canvas& c, int x, int y, uint16_t col) {
    c.fillCircle(x, y, 3, col);
    c.fillTriangle(x - 3, y - 1, x + 3, y - 1, x, y - 8, col);
}

// A musical note at (x, y).
inline void note(M5Canvas& c, int x, int y, uint16_t col) {
    c.fillEllipse(x, y, 4, 3, col);
    c.fillRect(x + 3, y - 12, 2, 12, col);
    c.fillTriangle(x + 5, y - 12, x + 10, y - 8, x + 5, y - 7, col);
}

// ^ ^ eyes, for laughing.
inline void squint(M5Canvas& c, int cx, int cy) { c.fillArc(cx, cy + 10, 18, 13, 200, 340, TFT_WHITE); }

// Swirly dizzy eyes, turning with t.
inline void swirl(M5Canvas& c, int cx, int cy, float t) {
    c.fillCircle(cx, cy, 21, TFT_WHITE);
    for (float a = 0; a < 12.f; a += 0.15f) {
        const float r = a * 1.6f;
        c.fillCircle(cx + (int)(cosf(a + t) * r), cy + (int)(sinf(a + t) * r), 2, TFT_BLACK);
    }
}

inline void heart(M5Canvas& c, int cx, int cy, int s, uint16_t col) {
    c.fillCircle(cx - s / 2, cy - s / 4, s / 2 + 1, col);
    c.fillCircle(cx + s / 2, cy - s / 4, s / 2 + 1, col);
    c.fillTriangle(cx - s - 1, cy - s / 8, cx + s + 1, cy - s / 8, cx, cy + s, col);
}

inline void cheeks(M5Canvas& c, int y = 84) {
    c.fillCircle(24, y, 7, 0xFB2C);
    c.fillCircle(104, y, 7, 0xFB2C);
}

inline void smile(M5Canvas& c, int cy = 80, int w = 22) { c.fillArc(64, cy, w, w - 5, 20, 160, TFT_WHITE); }
inline void frown(M5Canvas& c, int cy = 104, int w = 20) { c.fillArc(64, cy, w, w - 5, 200, 340, TFT_WHITE); }

// A big open mouth with a tongue; open is 0..1.
inline void open(M5Canvas& c, int cy = 92, float open = 1.f) {
    const int h = 4 + (int)(14 * open);
    c.fillEllipse(64, cy, 16, h, TFT_BLACK);
    if (h > 8) c.fillEllipse(64, cy + h - 5, 9, 5, 0xF9A6);
}

inline void wobbly(M5Canvas& c, int cy, float t, uint16_t col = TFT_WHITE) {
    for (int x = 40; x < 88; x += 2)
        c.fillCircle(x, cy + (int)(sinf(x * 0.35f + t) * 3), 2, col);
}

inline void brows(M5Canvas& c, bool cross) {
    if (cross) {
        c.drawWideLine(14, 16, 52, 28, 3, TFT_BLACK);
        c.drawWideLine(114, 16, 76, 28, 3, TFT_BLACK);
    } else {
        c.drawWideLine(18, 22, 52, 16, 3, TFT_BLACK);
        c.drawWideLine(110, 22, 76, 16, 3, TFT_BLACK);
    }
}

inline void cloud(M5Canvas& c, int x, int y, uint16_t col) {
    c.fillCircle(x, y, 8, col);
    c.fillCircle(x + 9, y - 4, 10, col);
    c.fillCircle(x + 19, y + 1, 8, col);
}

// A few lines of text centred on (cx, cy), split at '\n'.
inline void text(M5Canvas& c, const char* s, int cx, int cy, const lgfx::IFont* f, uint16_t col) {
    c.setFont(f);
    c.setTextColor(col);
    c.setTextDatum(middle_center);
    const int h = c.fontHeight();
    int n = 1;
    for (const char* p = s; *p; ++p) n += *p == '\n';
    int y = cy - (n - 1) * h / 2;
    char buf[48];
    for (const char* p = s;;) {
        const char* e = strchr(p, '\n');
        int len = e ? (int)(e - p) : (int)strlen(p);
        if (len > 47) len = 47;
        memcpy(buf, p, len);
        buf[len] = 0;
        c.drawString(buf, cx, y);
        if (!e) break;
        p = e + 1, y += h;
    }
}

// A speech bubble from (top) down to the bottom of the screen, its tail pointing up.
inline void bubble(M5Canvas& c, const char* s, int top = 58) {
    c.fillTriangle(56, top + 2, 72, top + 2, 76, top - 8, TFT_WHITE);
    c.fillRoundRect(4, top, 120, 126 - top, 10, TFT_WHITE);
    text(c, s, 64, top + (126 - top) / 2, &fonts::Font2, TFT_BLACK);
}

}  // namespace face
