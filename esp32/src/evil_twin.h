#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <ArduinoJson.h>

extern HardwareSerial Serial2;

class EvilTwin {
public:
  bool running = false;

  void begin() {}

  void start(String ssid, int channel = 1) {
    WiFi.mode(WIFI_AP);
    WiFi.softAP(ssid.c_str(), NULL, channel); // Open AP — no password

    StaticJsonDocument<128> doc;
    doc["type"]    = "status";
    doc["module"]  = "evil_twin";
    doc["state"]   = "started";
    doc["ssid"]    = ssid;
    doc["channel"] = channel;
    doc["ip"]      = WiFi.softAPIP().toString();

    String out;
    serializeJson(doc, out);
    Serial2.println(out);

    running = true;
  }

  void stop() {
    WiFi.softAPdisconnect(true);
    WiFi.mode(WIFI_OFF);
    running = false;

    StaticJsonDocument<64> doc;
    doc["type"]   = "status";
    doc["module"] = "evil_twin";
    doc["state"]  = "stopped";
    String out;
    serializeJson(doc, out);
    Serial2.println(out);
  }

  void loop() {
    if (!running) return;
    // Report connected clients periodically
    static unsigned long last = 0;
    if (millis() - last > 5000) {
      StaticJsonDocument<128> doc;
      doc["type"]    = "status";
      doc["module"]  = "evil_twin";
      doc["clients"] = WiFi.softAPgetStationNum();
      String out;
      serializeJson(doc, out);
      Serial2.println(out);
      last = millis();
    }
  }
};
