#include "neon.h"
#include <Adafruit_NeoPixel.h>

static Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

// Tuned on WS2812B rather than copied from the web colours: the LEDs' green
// is far stronger than their red, so each level leans red to read right.
static const uint8_t LEVEL_RGB[LEVEL_COUNT][3] = {
    {  0, 255,  70},   // very low: green
    {110, 255,   0},   // low: lime
    {255, 160,   0},   // moderate: yellow
    {255,  60,   0},   // high: orange
    {255,   0,  25},   // very high: red
};
static const uint8_t UNKNOWN_RGB[3] = {255, 150, 90};   // warm white until the first reading

void levelColour(uint8_t level, uint8_t &r, uint8_t &g, uint8_t &b) {
    const uint8_t *c = level < LEVEL_COUNT ? LEVEL_RGB[level] : UNKNOWN_RGB;
    r = c[0]; g = c[1]; b = c[2];
}

// ─── State ──────────────────────────────────────────────────────────────────
static float colFrom[3], colTo[3] = {UNKNOWN_RGB[0], UNKNOWN_RGB[1], UNKNOWN_RGB[2]};
static unsigned long colStart = 0;
static float lvlFrom = 0, lvlTo = 0;
static unsigned long lvlStart = 0;
static bool breathing = false;
static uint8_t pattern = PATTERN_STEADY;
static unsigned long flickerAt = 0;     // when the next flicker starts

// Ambience, under every pattern: each LED drifts on its own slow rhythm, a
// dark gap loops round the bolt, and now and then a soft glint drifts round.
static float ambPhase[NUM_LEDS][2], ambRate[NUM_LEDS][2];
static unsigned long glintAt = 0;          // when the next glint starts
static const uint16_t GLINT_MS = 4200;
static const uint16_t GAP_LAP_MS = 6000;      // the dark gap's lap, from LED 0 upwards
static const float GAP_HALF = 3.5f;           // 7 LEDs fully dark wherever the gap's centre falls
static const float GAP_FADE = 3.0f;           // then a 3-LED gradient back up to full on each side

static void ambienceBegin() {
    for (int i = 0; i < NUM_LEDS; i++) {
        for (int k = 0; k < 2; k++) {
            ambPhase[i][k] = (esp_random() % 6283) / 1000.0f;
            ambRate[i][k] = TWO_PI / (k ? 3500.0f + esp_random() % 3000 : 6000.0f + esp_random() % 5000);   // periods in ms
        }
    }
}

// 1 ± ~15%, plus up to 14% where the glint is passing, and 0 in the gap
static float ambience(int i, unsigned long now, float glintHead) {
    float a = 1.0f + 0.15f * (0.6f * sinf(now * ambRate[i][0] + ambPhase[i][0]) + 0.4f * sinf(now * ambRate[i][1] + ambPhase[i][1]));
    if (glintHead > -100) {
        float d = fabsf(i - glintHead);
        d = min(d, NUM_LEDS - d);
        a += 0.14f * expf(-d * d / 18.0f);
    }
    const float gap = (float)(now % GAP_LAP_MS) / GAP_LAP_MS * NUM_LEDS;
    float d = fabsf(i - gap);
    d = min(d, NUM_LEDS - d);
    if (d <= GAP_HALF) return 0.0f;
    if (d < GAP_HALF + GAP_FADE) {
        const float x = (d - GAP_HALF) / GAP_FADE;
        a *= x * x * (3.0f - 2.0f * x);              // smoothstep, so the gradient has no hard corners
    }
    return a;
}

// Where the glint's centre is (in LEDs), or -1000 when none is running
static float glintPosition(unsigned long now) {
    if (glintAt == 0) glintAt = now + 6000 + esp_random() % 8000;
    if ((long)(now - glintAt) < 0) return -1000;
    const unsigned long dt = now - glintAt;
    if (dt >= GLINT_MS) { glintAt = now + 10000 + esp_random() % 10000; return -1000; }
    const float t = (float)dt / GLINT_MS;
    const float fade = sinf(PI * t);                      // in and out gently
    return fade > 0.05f ? t * NUM_LEDS : -1000;
}
static bool setupMode = false;
static unsigned long strikeStart = 0;   // 0 = not striking
static unsigned long sparkStart = 0;    // 0 = no spark running
static uint32_t sparkCount = 0;

static const uint16_t SPARK_MS = 1400;
static const uint16_t STRIKE_MS = 900;

static float easeInOut(float t) { return t < 0.5f ? 2 * t * t : 1 - powf(-2 * t + 2, 2) / 2; }

static float progress(unsigned long start, uint16_t ms, unsigned long now) {
    return start == 0 ? 1.0f : min(1.0f, (float)(now - start) / ms);
}

static void currentColour(unsigned long now, float out[3]) {
    const float t = easeInOut(progress(colStart, COLOUR_FADE_MS, now));
    for (int i = 0; i < 3; i++) out[i] = colFrom[i] + (colTo[i] - colFrom[i]) * t;
}

static float currentLevel(unsigned long now) {
    const float t = easeInOut(progress(lvlStart, LEVEL_FADE_MS, now));
    return lvlFrom + (lvlTo - lvlFrom) * t;
}

// ─── Public ─────────────────────────────────────────────────────────────────
void neonBegin() {
    strip.begin();
    strip.setBrightness(255);   // brightness is applied per pixel, with the power cap
    ambienceBegin();
    strip.clear();
    strip.show();
}

void neonSetColour(uint8_t r, uint8_t g, uint8_t b) {
    if (colTo[0] == r && colTo[1] == g && colTo[2] == b) return;
    const unsigned long now = millis();
    currentColour(now, colFrom);
    colTo[0] = r; colTo[1] = g; colTo[2] = b;
    colStart = now ? now : 1;
}

void neonSetLevel(float level) {
    level = constrain(level, 0.0f, 1.0f);
    if (fabsf(level - lvlTo) < 0.001f) return;
    const unsigned long now = millis();
    lvlFrom = currentLevel(now);
    lvlTo = level;
    lvlStart = now ? now : 1;
}

void neonSetBreathing(bool on) { breathing = on; }
void neonSetPattern(uint8_t p) { pattern = p < PATTERN_COUNT ? p : PATTERN_STEADY; }
void neonStrike() { strikeStart = millis() | 1; }
void neonSpark() { sparkStart = millis() | 1; sparkCount++; }

NeonView neonView() {
    return {(uint8_t)colTo[0], (uint8_t)colTo[1], (uint8_t)colTo[2], lvlTo, breathing, pattern, sparkCount};
}
void neonSetupMode(bool on) { setupMode = on; }

// ─── Render ─────────────────────────────────────────────────────────────────
// A tube starting: on, off, a stutter, then on for good. Times in ms.
// A stutter like a tube on its way out: a couple of quick dips, every few seconds.
static float flickerGain(unsigned long now) {
    static const uint16_t FLICKER_MS = 260;
    if (flickerAt == 0 || now - flickerAt > 20000) flickerAt = now + 2500 + esp_random() % 6000;
    if ((long)(now - flickerAt) < 0) return 1.0f;
    const unsigned long dt = now - flickerAt;
    if (dt >= FLICKER_MS) { flickerAt = now + 2500 + esp_random() % 6000; return 1.0f; }
    return (dt < 40 || (dt >= 110 && dt < 150)) ? 0.35f : 1.0f;
}

static float strikeGain(unsigned long dt) {
    static const uint16_t edges[] = {0, 60, 180, 230, 300, 420, 470, 560, STRIKE_MS};
    bool on = true;
    for (uint8_t i = 1; i < sizeof(edges) / sizeof(edges[0]); i++) {
        if (dt < edges[i]) return on ? 1.0f : 0.08f;
        on = !on;
    }
    return 1.0f;
}

void neonLoop() {
    static unsigned long lastFrame = 0;
    const unsigned long now = millis();
    if (now - lastFrame < FRAME_MS) return;
    lastFrame = now;

    float pix[NUM_LEDS][3];

    if (setupMode) {
        // dim amber, with a brighter dot chasing round the bolt
        const float head = fmodf(now / 70.0f, NUM_LEDS);
        for (int i = 0; i < NUM_LEDS; i++) {
            float d = fabsf(i - head);
            d = min(d, NUM_LEDS - d);
            const float k = 0.10f + 0.9f * max(0.0f, 1 - d / 3);
            pix[i][0] = 255 * k; pix[i][1] = 110 * k; pix[i][2] = 0;
        }
    } else {
        float c[3];
        currentColour(now, c);
        float gain = currentLevel(now);
        // stale data breathes whatever the pattern, so it reads as a warning
        if (breathing) gain *= 0.45f + 0.55f * (0.5f + 0.5f * cosf(now * (TWO_PI / 6000.0f)));
        else if (pattern == PATTERN_BREATHE) gain *= 0.6f + 0.4f * (0.5f + 0.5f * cosf(now * (TWO_PI / 8000.0f)));
        else if (pattern == PATTERN_FLICKER) gain *= flickerGain(now);
        const bool flow = !breathing && pattern == PATTERN_FLOW;
        const float glint = sparkStart ? -1000 : glintPosition(now);
        if (strikeStart) {
            const unsigned long dt = now - strikeStart;
            if (dt >= STRIKE_MS) strikeStart = 0;
            else gain *= strikeGain(dt);
        }
        for (int i = 0; i < NUM_LEDS; i++) {
            // the wave rises from the bottom point up both sides of the bolt
            const float pos = min(i, NUM_LEDS - 1 - i) / (NUM_LEDS / 2.0f);
            const float g = (flow ? gain * (0.7f + 0.3f * sinf(TWO_PI * (pos * 1.2f - now / 4000.0f))) : gain) * ambience(i, now, glint);
            for (int k = 0; k < 3; k++) pix[i][k] = c[k] * g;
        }
        if (sparkStart && gain > 0.01f) {
            // runs from one side of the bottom point, up and round, back down
            const float t = (float)(now - sparkStart) / SPARK_MS;
            if (t >= 1) {
                sparkStart = 0;
            } else {
                const float head = easeInOut(t) * (NUM_LEDS + 4) - 2;
                for (int i = 0; i < NUM_LEDS; i++) {
                    const float d = head - i;                // tail trails behind the head
                    if (d < -1 || d > 5) continue;
                    const float k = d < 0 ? 1 + d : 1 - d / 5;
                    for (int ch = 0; ch < 3; ch++) {
                        const float hot = 255 * 0.85f + c[ch] * 0.15f;   // near-white, tinted
                        pix[i][ch] += (hot - pix[i][ch]) * k;
                    }
                }
            }
        } else if (gain <= 0.01f) {
            sparkStart = 0;
        }
    }

    // Brightness is perceptual, so gamma-correct, then cap the strip's current.
    uint8_t out[NUM_LEDS][3];
    uint32_t sum = 0;
    for (int i = 0; i < NUM_LEDS; i++) {
        for (int k = 0; k < 3; k++) {
            out[i][k] = strip.gamma8((uint8_t)constrain(pix[i][k], 0.0f, 255.0f));
            sum += out[i][k];
        }
    }
    const uint32_t ma = sum * MA_PER_CHANNEL / 255;
    const float scale = ma > MAX_STRIP_MA ? (float)MAX_STRIP_MA / ma : 1.0f;
    for (int i = 0; i < NUM_LEDS; i++) {
        strip.setPixelColor(i, out[i][0] * scale, out[i][1] * scale, out[i][2] * scale);
    }
    strip.show();
}
