#pragma once
// The Atomic Battery Base: its cell through a 1 M / 1 M divider to G8 on the AtomS3R and AtomS3.
// There's no fuel gauge and no charge-status pin, so the charge is estimated from the voltage
// (M5Stack's curve) and charging is inferred: on a computer's USB, or the voltage climbing.
#include <Arduino.h>

namespace battery {

constexpr uint8_t kPin = 8;
constexpr int kAbsentMv = 2500;          // below this, there's no base (or it's switched off)

float mv = 0;                            // smoothed cell voltage
int pct = -1;                            // 0..100, or -1 with no battery
bool present = false, plugged = false, charging = false, full = false;
float trendFrom = 0;
uint32_t sampledAt = 0, trendAt = 0;
bool rising = false;

// M5Stack's published curve, joined up: 3.00 V empty, 3.47 25 %, 3.61 50 %, 3.81 75 %, 4.20 full.
int percent(float v) {
    static const float kV[] = {3000, 3470, 3610, 3810, 4200};
    static const float kP[] = {0, 25, 50, 75, 100};
    if (v <= kV[0]) return 0;
    for (int i = 1; i < 5; ++i)
        if (v <= kV[i]) return (int)(kP[i - 1] + (v - kV[i - 1]) / (kV[i] - kV[i - 1]) * (kP[i] - kP[i - 1]));
    return 100;
}

void begin() {
    pinMode(kPin, INPUT);
    analogSetPinAttenuation(kPin, ADC_11db);
    mv = analogReadMilliVolts(kPin) * 2.f;
    trendFrom = mv, trendAt = millis();
}

void tick(uint32_t now) {
    if (now - sampledAt < 500) return;
    sampledAt = now;
    const float v = analogReadMilliVolts(kPin) * 2.f;
    mv = fabsf(v - mv) > 400 ? v : mv + (v - mv) * 0.1f;   // jump on a big change (base on/off)
    present = mv > kAbsentMv;
    plugged = HWCDC::isPlugged();                           // a computer's USB; a wall charger can't be told apart

    if (now - trendAt > 60000) {                            // a minute's climb means it's on a charger
        rising = mv - trendFrom > 15;
        trendFrom = mv, trendAt = now;
    }
    full = present && (plugged || rising) && mv > 4150;
    charging = present && (plugged || rising) && !full;
    pct = present ? percent(mv) : -1;
}

bool low() { return present && !charging && pct < 15; }
bool flat() { return present && !charging && pct < 5; }

}  // namespace battery
