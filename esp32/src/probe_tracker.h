#pragma once
#include <Arduino.h>
#include <esp_wifi.h>
#include <ArduinoJson.h>

extern HardwareSerial Serial2;

void probeCallback(void* buf, wifi_promiscuous_pkt_type_t type) {
  if (type != WIFI_PKT_MGMT) return;

  wifi_promiscuous_pkt_t* pkt = (wifi_promiscuous_pkt_t*)buf;
  uint8_t* payload = pkt->payload;

  // Check frame subtype = probe request (0x40)
  if ((payload[0] & 0xFC) != 0x40) return;

  // Extract source MAC
  char mac[18];
  snprintf(mac, sizeof(mac), "%02X:%02X:%02X:%02X:%02X:%02X",
    payload[10], payload[11], payload[12],
    payload[13], payload[14], payload[15]);

  // Extract SSID from tagged parameters
  char ssid[33] = {0};
  uint8_t ssidLen = payload[25];
  if (ssidLen > 0 && ssidLen <= 32) {
    memcpy(ssid, &payload[26], ssidLen);
    ssid[ssidLen] = '\0';
  }

  StaticJsonDocument<200> doc;
  doc["type"]  = "probe";
  doc["mac"]   = mac;
  doc["ssid"]  = strlen(ssid) > 0 ? ssid : "<hidden>";
  doc["rssi"]  = pkt->rx_ctrl.rssi;
  doc["ts"]    = millis();

  String out;
  serializeJson(doc, out);
  Serial2.println(out);
}

class ProbeTracker {
public:
  bool running = false;

  void begin() {}

  void start() {
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    esp_wifi_init(&cfg);
    esp_wifi_set_storage(WIFI_STORAGE_RAM);
    esp_wifi_set_mode(WIFI_MODE_NULL);
    esp_wifi_start();
    esp_wifi_set_promiscuous(true);
    esp_wifi_set_promiscuous_rx_cb(&probeCallback);
    running = true;
  }

  void stop() {
    esp_wifi_set_promiscuous(false);
    esp_wifi_stop();
    running = false;
  }

  void loop() {}
};
