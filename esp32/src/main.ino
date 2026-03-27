#include <Arduino.h>
#include "config.h"
#include "wifi_sniffer.h"
#include "probe_tracker.h"
#include "evil_twin.h"
#include "ble_scanner.h"
#include "uart_handler.h"

UARTHandler uart;
WiFiSniffer sniffer;
ProbeTracker probeTracker;
EvilTwin evilTwin;
BLEScanner bleScanner;

void setup() {
  Serial.begin(115200);       // Debug
  Serial2.begin(115200, SERIAL_8N1, RX_PIN, TX_PIN); // UART to NanoPi

  uart.begin(&Serial2);
  sniffer.begin();
  probeTracker.begin();
  bleScanner.begin();

  uart.sendStatus("ESP32 ready");
}

void loop() {
  // Check for commands from NanoPi
  if (uart.available()) {
    StaticJsonDocument<256> cmd;
    if (uart.readCommand(cmd)) {
      handleCommand(cmd);
    }
  }

  // Run active modules
  sniffer.loop();
  probeTracker.loop();
  evilTwin.loop();
  bleScanner.loop();

  delay(10);
}

void handleCommand(StaticJsonDocument<256>& cmd) {
  String c = cmd["cmd"].as<String>();

  if (c == "wifi_sniff") {
    if (cmd["action"] == "start") {
      int ch = cmd["channel"] | 1;
      bool hop = cmd["hop"] | false;
      sniffer.start(ch, hop);
    } else {
      sniffer.stop();
    }

  } else if (c == "probe_track") {
    if (cmd["action"] == "start") probeTracker.start();
    else probeTracker.stop();

  } else if (c == "evil_twin") {
    if (cmd["action"] == "start") {
      String ssid = cmd["ssid"] | "FreeWiFi";
      int ch = cmd["channel"] | 1;
      evilTwin.start(ssid, ch);
    } else {
      evilTwin.stop();
    }

  } else if (c == "ble_scan") {
    if (cmd["action"] == "start") {
      int dur = cmd["duration"] | 10;
      bleScanner.scan(dur);
    }

  } else if (c == "stop_all") {
    sniffer.stop();
    probeTracker.stop();
    evilTwin.stop();

  } else if (c == "status") {
    uart.sendStatus("running");
  }
}
