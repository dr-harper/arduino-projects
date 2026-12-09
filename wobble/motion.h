#pragma once
// How Wobble is being moved: the jolt just now, how much it's being shaken, a jelly spring the
// whole face rides on, and how fast it's being spun.
#include <Arduino.h>

namespace motion {

float dx, dy;              // movement just now, in screen terms with gravity taken out, in g
float level;               // how much it's being shaken, eased. Measured: 0.05 still, 0.2-0.9 handled
                           // and jiggled, 1.5-2 shaken, 3 shaken hard
float wx, wy, wvx, wvy;    // the jelly: the face's offset in pixels, on a spring
float spin;                // turning, deg/s, eased: about whichever axis it turns most, with its sign
float spinAngle;           // radians turned while spinning
float peak;                // the hardest shake in the last few seconds
uint32_t peakAt, calmSince;

void tick(uint32_t now, float gx, float gy, float restx, float resty, float turn, float shake) {
    static float lastX = gx, lastY = gy;
    dx = gx - lastX, dy = gy - lastY;
    lastX = gx, lastY = gy;

    level += (shake - level) * 0.2f;
    if (level > peak || now - peakAt > 3000) peak = level, peakAt = now;
    calmSince = level < 0.3f ? (calmSince ? calmSince : now) : 0;

    // The face lags behind a push and wobbles back, like a jelly on a plate.
    wvx = (wvx - wx * 0.3f - dx * 40.f) * 0.75f;
    wvy = (wvy - wy * 0.3f - dy * 40.f) * 0.75f;
    wx = constrain(wx + wvx, -7.f, 7.f), wy = constrain(wy + wvy, -7.f, 7.f);

    spin += (turn - spin) * 0.2f;
    if (fabsf(spin) > 120) spinAngle += spin * 0.025f * 0.01745f;
    (void)restx, (void)resty;
}

bool jiggled() { return level > 0.35f && level <= 1.2f; }
bool shaken() { return level > 1.2f; }
bool spinning() { return fabsf(spin) > 200.f; }
// Just come to rest after a good shake.
bool settled(uint32_t now) { return peak > 1.2f && calmSince && now - calmSince > 400 && now - peakAt < 3000; }

int ox() { return (int)wx; }
int oy() { return (int)wy; }

}  // namespace motion
