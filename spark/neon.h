#ifndef NEON_H
#define NEON_H

#include "config.h"

// Renders the strip as one neon tube: a colour that crossfades, a brightness
// that fades, and a few moments layered on top. Call neonLoop() every pass.

void neonBegin();
void neonLoop();

void neonSetColour(uint8_t r, uint8_t g, uint8_t b);   // crossfades over COLOUR_FADE_MS
void neonSetLevel(float level);                       // 0-1, fades over LEVEL_FADE_MS
void neonSetPattern(uint8_t pattern);                 // a Pattern from config.h
void neonSetBreathing(bool on);                       // slow breathe: data is stale
void neonStrike();                                    // flicker on, like a tube starting
void neonSpark();                                     // a hot spark runs round the bolt

// What the renderer is heading for, for the app's live bolt: the colour,
// the brightness (0-1, after Off and quiet hours), whether it's breathing,
// and how many sparks have run since boot.
struct NeonView { uint8_t r, g, b; float level; bool breathing; uint8_t pattern; uint32_t sparks; };
NeonView neonView();
void neonSetupMode(bool on);                          // amber chase while waiting for WiFi setup

void levelColour(uint8_t level, uint8_t &r, uint8_t &g, uint8_t &b);

#endif // NEON_H
