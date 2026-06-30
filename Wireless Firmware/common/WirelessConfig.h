#ifndef WIRELESS_CONFIG_H
#define WIRELESS_CONFIG_H

#include <WiFi.h>
#include <ArduinoOTA.h>
#include <esp_now.h>

// ============================================================
//  WirelessConfig.h — USER CONFIGURATION REQUIRED
//
//  Copy this file, fill in your credentials, and keep it local.
//  Do NOT commit a file containing real credentials to git.
// ============================================================

// --- WiFi Credentials ---
#define WIFI_SSID     "YOUR_WIFI_SSID"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"

// --- InfluxDB Cloud Settings ---
// Leave INFLUX_URL empty ("") to disable cloud push entirely.
#define INFLUX_URL    ""                  // e.g. "https://us-east-1-1.aws.cloud2.influxdata.com"
#define INFLUX_ORG    "YOUR_ORG"
#define INFLUX_BUCKET "cabinet"
#define INFLUX_TOKEN  "YOUR_API_TOKEN"

// Cloud push interval (milliseconds). Default: 30 seconds.
#define CLOUD_PUSH_INTERVAL 30000

// ============================================================
//  setupWirelessOTA()
//
//  Connects to WiFi, initialises ESP-NOW (STA mode required),
//  and starts the ArduinoOTA service.
//
//  Call once from setup(), before registering ESP-NOW callbacks
//  or peers.
// ============================================================
inline void setupWirelessOTA(const char* hostname) {
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    // Wait up to 10 s for WiFi — proceed regardless (ESP-NOW works without it)
    uint32_t t0 = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - t0 < 10000) {
        delay(250);
    }

    if (WiFi.status() == WL_CONNECTED) {
        Serial.printf("WiFi connected: %s\n", WiFi.localIP().toString().c_str());
    } else {
        Serial.println("WiFi not connected — OTA and cloud push unavailable.");
    }

    // ESP-NOW requires STA mode; re-init after WiFi.begin()
    if (esp_now_init() != ESP_OK) {
        Serial.println("ESP-NOW init failed");
    }

    // ArduinoOTA setup
    ArduinoOTA.setHostname(hostname);
    ArduinoOTA.onStart([]() { Serial.println("OTA: Start"); });
    ArduinoOTA.onEnd([]()   { Serial.println("\nOTA: End"); });
    ArduinoOTA.onError([](ota_error_t e) { Serial.printf("OTA Error[%u]\n", e); });
    ArduinoOTA.begin();
    Serial.printf("OTA ready on hostname: %s\n", hostname);
}

#endif // WIRELESS_CONFIG_H
