#ifndef WIFI_SETUP_H
#define WIFI_SETUP_H

#include "config.h"

// Joins saved WiFi, or runs the Spark-Setup portal (amber chase on the bolt)
// until someone configures it. Then mDNS and UK time.
void setupWiFi();
void loopWiFi();      // reconnects, and reboots after ~5 minutes offline

#endif // WIFI_SETUP_H
