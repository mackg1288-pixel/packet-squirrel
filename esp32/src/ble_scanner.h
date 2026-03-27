#pragma once
#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEScan.h>
#include <ArduinoJson.h>

extern HardwareSerial Serial2;

class BLEScanner {
public:
  BLEScan* pBLEScan = nullptr;

  void begin() {
    BLEDevice::init("");
    pBLEScan = BLEDevice::getScan();
    pBLEScan->setActiveScan(true);
    pBLEScan->setInterval(100);
    pBLEScan->setWindow(99);
  }

  void scan(int duration = 10) {
    BLEScanResults results = pBLEScan->start(duration, false);

    for (int i = 0; i < results.getCount(); i++) {
      BLEAdvertisedDevice device = results.getDevice(i);

      StaticJsonDocument<256> doc;
      doc["type"] = "ble";
      doc["mac"]  = device.getAddress().toString().c_str();
      doc["rssi"] = device.getRSSI();
      if (device.haveName())
        doc["name"] = device.getName().c_str();
      if (device.haveServiceUUID())
        doc["uuid"] = device.getServiceUUID().toString().c_str();

      String out;
      serializeJson(doc, out);
      Serial2.println(out);
    }

    pBLEScan->clearResults();
  }

  void loop() {}
};
