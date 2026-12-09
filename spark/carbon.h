#ifndef CARBON_H
#define CARBON_H

#include "config.h"
#include <time.h>

struct Slot {
    time_t   from;        // UTC start of the half hour
    uint16_t g;           // forecast gCO2/kWh
    uint8_t  level;       // Level
};

struct CarbonState {
    uint8_t  count;                   // slots held, 0 until the first fetch
    Slot     slots[FORECAST_SLOTS];
    time_t   fetchedAt;               // 0 = never
    char     region[32];              // "Great Britain" or the API's region name
    char     error[48];               // last fetch's problem, empty when fine
};

extern CarbonState carbon;

void carbonBegin(const SparkConfig &cfg);
bool carbonLoop();                    // true when a fetch brought new data
void carbonRequestRefresh();          // fetch again as soon as possible
const Slot *carbonCurrent();          // the slot covering now, or nullptr
bool carbonStale();
const char *levelName(uint8_t level);

#endif // CARBON_H
