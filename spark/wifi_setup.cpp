#include "wifi_setup.h"
#include "neon.h"
#include <WiFi.h>
#include <WiFiManager.h>
#include <ESPmDNS.h>
#include <esp_task_wdt.h>
#include <time.h>

void setupWiFi() {
    WiFi.setHostname(MDNS_HOSTNAME);

    WiFiManager wm;
    // Both connect waits default to 60s, past the watchdog: keep them well inside it.
    wm.setConnectTimeout(WIFI_CONNECT_TIMEOUT_S);
    wm.setSaveConnectTimeout(WIFI_CONNECT_TIMEOUT_S);
    // With a network saved, a failed connect is usually the router still
    // booting after a power cut: the light carries on glowing, the portal stays
    // open in case the network has really changed, and every few minutes it
    // tries the saved network again. Without one, the amber chase asks to be
    // set up for as long as it takes. Wi-Fi must be started before asking:
    // otherwise the saved-SSID read fails and returns garbage.
    WiFi.mode(WIFI_STA);
    const bool saved = wm.getWiFiIsSaved();
    Serial.printf("WiFi: network %s\n", saved ? "saved" : "not saved yet");
    wm.setConfigPortalTimeout(saved ? PORTAL_TIMEOUT_SAVED_S : 0);
    wm.setDarkMode(true);
    wm.setTitle("Spark");
    wm.setConfigPortalBlocking(false);

    if (!wm.autoConnect(AP_NAME, AP_PASS)) {
        Serial.printf("WiFi: join '%s' (pass '%s') to set up\n", AP_NAME, AP_PASS);
        if (!saved) neonSetupMode(true);
        while (WiFi.status() != WL_CONNECTED) {
            wm.process();
            if (saved && !wm.getConfigPortalActive() && WiFi.status() != WL_CONNECTED) {
                Serial.println(F("WiFi: portal timed out, trying the saved network again"));
                WiFi.mode(WIFI_STA);
                WiFi.begin();
                const unsigned long t0 = millis();
                while (WiFi.status() != WL_CONNECTED && millis() - t0 < WIFI_CONNECT_TIMEOUT_S * 1000UL) {
                    neonLoop();
                    esp_task_wdt_reset();
                    delay(5);
                }
                if (WiFi.status() != WL_CONNECTED) wm.startConfigPortal(AP_NAME, AP_PASS);
            }
            neonLoop();
            esp_task_wdt_reset();
            delay(5);
        }
        neonSetupMode(false);
    }
    Serial.printf("WiFi: connected, IP %s\n", WiFi.localIP().toString().c_str());

    // UK time, for quiet hours (the API itself works in UTC). The zone is set
    // in setup() too, so quiet hours hold from boot when the clock survived.
    configTzTime(UK_TZ, "pool.ntp.org", "time.google.com");

    if (MDNS.begin(MDNS_HOSTNAME)) {
        MDNS.addService("http", "tcp", 80);
        Serial.printf("mDNS: http://%s.local\n", MDNS_HOSTNAME);
    }
}

void loopWiFi() {
    static unsigned long lastCheck = 0;
    static uint8_t failures = 0;
    const unsigned long now = millis();
    if (now - lastCheck < WIFI_CHECK_INTERVAL_MS) return;
    lastCheck = now;

    if (WiFi.status() == WL_CONNECTED) {
        failures = 0;
        return;
    }
    failures++;
    Serial.printf("WiFi: disconnected, reconnect attempt %u\n", failures);
    // No reboot: the light keeps going on its cached forecast, so just keep
    // trying, with a full restart of the connection every few minutes.
    if (failures % WIFI_MAX_FAILURES == 0) {
        WiFi.disconnect();
        WiFi.begin();
    } else {
        WiFi.reconnect();
    }
}
