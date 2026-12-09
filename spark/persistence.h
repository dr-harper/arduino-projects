#ifndef PERSISTENCE_H
#define PERSISTENCE_H

#include "config.h"

void initDefaultConfig(SparkConfig &cfg);
void loadSparkConfig(SparkConfig &cfg);
void saveSparkConfig(const SparkConfig &cfg);

#endif // PERSISTENCE_H
