#pragma once
#include <Arduino.h>
#include <ArduinoJson.h>

class UARTHandler {
public:
  HardwareSerial* port = nullptr;
  String buffer = "";

  void begin(HardwareSerial* serial) {
    port = serial;
  }

  bool available() {
    return port && port->available();
  }

  bool readCommand(StaticJsonDocument<256>& doc) {
    while (port->available()) {
      char c = port->read();
      if (c == '\n') {
        DeserializationError err = deserializeJson(doc, buffer);
        buffer = "";
        return !err;
      }
      buffer += c;
    }
    return false;
  }

  void sendStatus(String message) {
    StaticJsonDocument<128> doc;
    doc["type"]    = "status";
    doc["message"] = message;
    doc["uptime"]  = millis();
    String out;
    serializeJson(doc, out);
    port->println(out);
  }
};
