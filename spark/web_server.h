#ifndef WEB_SERVER_H
#define WEB_SERVER_H

#include "config.h"

// The Spark app at http://spark.local, its JSON API, and OTA updates.
// onChange runs after the app changes a setting, so the light reacts at once.
void setupWebServer(SparkConfig &cfg, void (*onChange)());
void loopWebServer();

#endif // WEB_SERVER_H
