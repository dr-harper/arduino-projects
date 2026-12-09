#pragma once
// What makes Wobble seem alive between the big moments: where it looks of its own accord, its
// breathing, how wide its pupils are, how happy it is, how sleepy.
#include <Arduino.h>

namespace life {

float gazeX, gazeY;            // where it's looking of its own accord, -1..1
uint32_t nextGlance;
float restX, restY = 1;        // gravity, slowly: how it's being held
float pupil = 9;               // pupil radius, eased towards the mood's
float happy = 0.6f;            // 0 grumpy .. 1 delighted; drifts back to 0.6 over a minute or two
float drowsy;                  // 0 wide awake .. 1 lids down
uint32_t blinkAt, secondBlink;

void cheer(float d) { happy = constrain(happy + d, 0.f, 1.f); }

// Now and then it glances somewhere, and every so often looks straight back at you.
void glance(uint32_t now) {
    if (now < nextGlance) return;
    const int r = random(100);
    if (r < 35) gazeX = 0, gazeY = 0;                                     // at you
    else if (r < 85) gazeX = random(-80, 81) / 100.f, gazeY = random(-60, 61) / 100.f;
    else gazeX = random(2) ? 0.9f : -0.9f, gazeY = -0.2f;                // a sideways look
    nextGlance = now + random(700, 4000);
}

// Blinks, sometimes twice.
bool blinking(uint32_t now) {
    if (secondBlink && now >= secondBlink) blinkAt = now, secondBlink = 0;
    if (now - blinkAt > 150 && random(1000) < 9) {
        blinkAt = now;
        if (random(5) == 0) secondBlink = now + 280;
    }
    return now - blinkAt < 150;
}

// Where the pupils want to be: its own gaze, plus a roll whenever it's tilted from how it's held.
void target(float gx, float gy, float& tx, float& ty) {
    tx = constrain(gazeX + (gx - restX) * 2.5f, -1.f, 1.f);
    ty = constrain(gazeY + (gy - restY) * 2.5f, -1.f, 1.f);
}

void tick(uint32_t now, float gx, float gy, uint32_t since_poke, uint32_t snore_after, float want_pupil) {
    glance(now);
    restX += (gx - restX) * 0.02f, restY += (gy - restY) * 0.02f;
    pupil += (want_pupil - pupil) * 0.15f;
    happy += (0.6f - happy) * 0.0004f;
    const float from = snore_after * 0.55f;
    drowsy = since_poke < from ? 0 : min(1.f, (since_poke - from) / (snore_after - from));
}

float breath(uint32_t now) { return sinf(now / 1000.f * 1.4f); }

}  // namespace life
