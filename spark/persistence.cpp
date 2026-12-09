#include "persistence.h"
#include <Preferences.h>

#define NVS_NAMESPACE "spark"

void initDefaultConfig(SparkConfig &cfg) {
    cfg.brightness    = DEFAULT_BRIGHTNESS;
    cfg.mode          = MODE_GRID;
    cfg.pattern       = PATTERN_STEADY;
    cfg.fixedR        = 255;
    cfg.fixedG        = 190;
    cfg.fixedB        = 0;
    cfg.sparkOnUpdate = true;
    cfg.quietOn       = false;
    cfg.quietStart    = 22 * 60;
    cfg.quietEnd      = 7 * 60;
    cfg.quietLevel    = 15;
    cfg.postcode[0]   = '\0';
}

void loadSparkConfig(SparkConfig &cfg) {
    initDefaultConfig(cfg);

    Preferences p;
    if (!p.begin(NVS_NAMESPACE, true)) return;

    cfg.brightness    = constrain(p.getUChar("bright", cfg.brightness), 5, 100);
    cfg.mode          = (Mode)p.getUChar("mode", (uint8_t)cfg.mode);
    if (cfg.mode >= MODE_COUNT) cfg.mode = MODE_GRID;
    cfg.pattern       = (Pattern)p.getUChar("pattern", (uint8_t)cfg.pattern);
    if (cfg.pattern >= PATTERN_COUNT) cfg.pattern = PATTERN_STEADY;
    cfg.fixedR        = p.getUChar("fixR", cfg.fixedR);
    cfg.fixedG        = p.getUChar("fixG", cfg.fixedG);
    cfg.fixedB        = p.getUChar("fixB", cfg.fixedB);
    cfg.sparkOnUpdate = p.getBool("sparkUpd", cfg.sparkOnUpdate);
    cfg.quietOn       = p.getBool("quietOn", cfg.quietOn);
    cfg.quietStart    = p.getUShort("quietSt", cfg.quietStart) % 1440;
    cfg.quietEnd      = p.getUShort("quietEn", cfg.quietEnd) % 1440;
    cfg.quietLevel    = min<uint8_t>(p.getUChar("quietLvl", cfg.quietLevel), 100);
    String pc = p.getString("postcode", "");
    strncpy(cfg.postcode, pc.c_str(), sizeof(cfg.postcode) - 1);
    cfg.postcode[sizeof(cfg.postcode) - 1] = '\0';

    p.end();
}

void saveSparkConfig(const SparkConfig &cfg) {
    Preferences p;
    if (!p.begin(NVS_NAMESPACE, false)) return;

    p.putUChar("bright", cfg.brightness);
    p.putUChar("mode", (uint8_t)cfg.mode);
    p.putUChar("pattern", (uint8_t)cfg.pattern);
    p.putUChar("fixR", cfg.fixedR);
    p.putUChar("fixG", cfg.fixedG);
    p.putUChar("fixB", cfg.fixedB);
    p.putBool("sparkUpd", cfg.sparkOnUpdate);
    p.putBool("quietOn", cfg.quietOn);
    p.putUShort("quietSt", cfg.quietStart);
    p.putUShort("quietEn", cfg.quietEnd);
    p.putUChar("quietLvl", cfg.quietLevel);
    p.putString("postcode", cfg.postcode);

    p.end();
}
