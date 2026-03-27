# Packet Squirrel — Wiring Guide

## UART Connection (NanoPi NEO3 ↔ ESP32)

```
NanoPi NEO3 GPIO Header        ESP32 Dev Board
========================        ===============
Pin 8  (UART2 TX) ──────────►  GPIO 16 (RX2)
Pin 10 (UART2 RX) ◄──────────  GPIO 17 (TX2)
Pin 6  (GND)      ───────────  GND

⚠️  TX → RX always crossed
⚠️  Do NOT connect 5V/3.3V between boards
⚠️  Power each board from its own supply
```

## NanoPi NEO3 GPIO Pinout (relevant pins)

```
 [1] 3.3V    [2] 5V
 [3] SDA     [4] 5V
 [5] SCL     [6] GND   ← GND to ESP32
 [7] GPIO    [8] TX2   ← UART TX to ESP32 RX
 [9] GND    [10] RX2   ← UART RX from ESP32 TX
```

## Network Wiring (Inline Bridge)

```
[Router/Switch]
      |
   [eth0]  ← NanoPi onboard NIC (your network)
   NanoPi NEO3
   [eth1]  ← USB Ethernet adapter
      |
[Target Device]
```

## Enable UART2 on Armbian

```bash
armbian-config
# System → Hardware → check "uart2" → Save → Reboot
```

Verify after reboot:
```bash
ls /dev/ttyS*
# Should see /dev/ttyS2
```
