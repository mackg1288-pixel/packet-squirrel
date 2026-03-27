# 🐿️ Packet Squirrel DIY

**A custom network interception platform built with NanoPi NEO3 + ESP32**

> ⚠️ **FOR AUTHORIZED TESTING ON OWNED NETWORKS ONLY**  
> Unauthorized interception of network traffic is illegal under federal law (18 U.S.C. § 2511 — Wiretap Act). Use responsibly.

---

## What Is This?

A DIY alternative to the Hak5 Packet Squirrel that goes way beyond the original.
Combines a **NanoPi NEO3** (the brain) with an **ESP32** (the wireless ears) to create
a portable network interception and wireless reconnaissance platform.

## Architecture

```
                [Target Network / Device]
                         |
                [USB Ethernet Adapter]  ← eth1 (capture side)
                         |
  [Your Laptop] ←── [NanoPi NEO3] ──── [UART TX/RX/GND]
   (Web Dashboard)   eth0 (network)          |
                     Linux Brain          [ESP32]
                     - tcpdump            - WiFi Sniff
                     - Flask Web UI       - BLE Scan
                     - PCAP Storage       - Evil Twin
                                          - Probe Track
```

## Hardware Required

| Component | Details | Est. Cost |
|-----------|---------|-----------|
| NanoPi NEO3 | RK3328, 1-2GB RAM, Gigabit Ethernet | ~$30 |
| ESP32 Dev Board | ESP32-WROOM-32 | ~$8 |
| USB Ethernet Adapter | Gigabit, RTL8153 chipset | ~$12 |
| MicroSD Card | 32GB+ Class 10 | ~$8 |
| Jumper Wires | Female-to-Female (TX, RX, GND) | ~$3 |

## Wiring

```
NanoPi NEO3 (GPIO Header)      ESP32 Dev Board
==========================     ===============
Pin 8  (UART TX) ──────────►  GPIO 16 (RX2)
Pin 10 (UART RX) ◄──────────  GPIO 17 (TX2)
Pin 6  (GND)     ───────────  GND

⚠️ TX → RX (crossed!) — one device's mouth to the other's ear
⚠️ Do NOT share power pins — power each board independently
```

## Quick Start

### 1. NanoPi Setup
```bash
# Flash Armbian to MicroSD, boot, SSH in
ssh root@<nanopi-ip>

# Clone repo
git clone https://github.com/Mackg1288-pixel/packet-squirrel.git
cd packet-squirrel

# Run setup
chmod +x nanopi/scripts/setup.sh
./nanopi/scripts/setup.sh

# Enable UART2
armbian-config
# Navigate: System > Hardware > enable uart2
reboot
```

### 2. ESP32 Firmware
```
- Open esp32/src/main.ino in Arduino IDE
- Board: ESP32 Dev Module
- Upload Speed: 115200
- Flash to ESP32
```

### 3. Start Services
```bash
systemctl enable squirrel-bridge squirrel-web
systemctl start squirrel-bridge squirrel-web
```

### 4. Access Dashboard
```
http://<nanopi-ip>:8080
```
