#pragma once
#include <Arduino.h>
#include <esp_wifi.h>
#include <ArduinoJson.h>

extern HardwareSerial Serial2;

void snifferCallback(void* buf, wifi_promiscuous_pkt_type_t type) {
  wifi_promiscuous_pkt_t* pkt = (wifi_promiscuous_pkt_t*)buf;
  wifi_ieee80211_mac_hdr_t* hdr = (wifi_ieee80211_mac_hdr_t*)pkt->payload;

  StaticJsonDocument<200> doc;
  doc["type"] = "frame";
  doc["rssi"] = pkt->rx_ctrl.rssi;
  doc["channel"] = pkt->rx_ctrl.channel;
  doc["len"] = pkt->rx_ctrl.sig_len;

  char mac[18];
  snprintf(mac, sizeof(mac), "%02X:%02X:%02X:%02X:%02X:%02X",
    hdr->addr2[0], hdr->addr2[1], hdr->addr2[2],
    hdr->addr2[3], hdr->addr2[4], hdr->addr2[5]);
  doc["src"] = mac;

  String out;
  serializeJson(doc, out);
  Serial2.println(out);
}

class WiFiSniffer {
public:
  bool running = false;
  bool hopping = false;
  int currentChannel = 1;
  unsigned long lastHop = 0;

  void begin() {}

  void start(int channel = 1, bool hop = false) {
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    esp_wifi_init(&cfg);
    esp_wifi_set_storage(WIFI_STORAGE_RAM);
    esp_wifi_set_mode(WIFI_MODE_NULL);
    esp_wifi_start();
    esp_wifi_set_promiscuous(true);
    esp_wifi_set_promiscuous_rx_cb(&snifferCallback);
    esp_wifi_set_channel(channel, WIFI_SECOND_CHAN_NONE);
    currentChannel = channel;
    hopping = hop;
    running = true;
  }

  void stop() {
    esp_wifi_set_promiscuous(false);
    esp_wifi_stop();
    running = false;
  }

  void loop() {
    if (!running || !hopping) return;
    if (millis() - lastHop > CHANNEL_HOP_MS) {
      currentChannel = (currentChannel % 13) + 1;
      esp_wifi_set_channel(currentChannel, WIFI_SECOND_CHAN_NONE);
      lastHop = millis();
    }
  }
};
