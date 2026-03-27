#!/bin/bash
# Packet Squirrel - Network Bridge
# Creates transparent inline bridge between eth0 and eth1

set -e

ETH0="eth0"      # NanoPi onboard NIC (to your network)
ETH1="eth1"      # USB Ethernet adapter (to target device)
BRIDGE="br0"     # Bridge interface name

echo "[*] Setting up network bridge: $ETH0 <-> $ETH1"

# Bring interfaces up
ip link set $ETH0 up
ip link set $ETH1 up

# Create bridge
brctl addbr $BRIDGE 2>/dev/null || true
brctl addif $BRIDGE $ETH0
brctl addif $BRIDGE $ETH1

# Bring bridge up
ip link set $BRIDGE up

# Enable promiscuous mode for capture
ip link set $ETH0 promisc on
ip link set $ETH1 promisc on
ip link set $BRIDGE promisc on

echo "[+] Bridge $BRIDGE is up"
echo "[+] Capture interface: $BRIDGE"
echo "[+] Captures saved to: /root/captures/"
