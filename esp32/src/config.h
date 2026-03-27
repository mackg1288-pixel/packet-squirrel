#pragma once

// UART pins to NanoPi NEO3
#define TX_PIN  17   // ESP32 TX → NanoPi GPIO RX (Pin 10)
#define RX_PIN  16   // ESP32 RX ← NanoPi GPIO TX (Pin 8)

// Status LED (optional)
#define LED_PIN 2

// WiFi defaults
#define DEFAULT_CHANNEL  1
#define CHANNEL_HOP_MS   200

// BLE defaults
#define BLE_SCAN_DURATION 10  // seconds
