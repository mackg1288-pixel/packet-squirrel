#!/bin/bash
# Packet Squirrel - NanoPi NEO3 Setup Script
# Run as root after fresh Armbian install

set -e
echo "=== Packet Squirrel Setup ==="

# Update system
apt update && apt upgrade -y

# Install dependencies
apt install -y \
  python3 python3-pip \
  tcpdump tshark \
  bridge-utils \
  net-tools \
  git curl

# Install Python packages
pip3 install flask pyserial

# Create directories
mkdir -p /root/captures
mkdir -p /root/squirrel

# Copy squirrel files
cp -r /root/packet-squirrel/nanopi/squirrel/* /root/squirrel/
cp /root/packet-squirrel/nanopi/scripts/start_bridge.sh /root/scripts/
chmod +x /root/scripts/start_bridge.sh

# Install systemd services
cp /root/packet-squirrel/nanopi/scripts/squirrel-bridge.service /etc/systemd/system/
cp /root/packet-squirrel/nanopi/scripts/squirrel-web.service /etc/systemd/system/
systemctl daemon-reload
systemctl enable squirrel-bridge squirrel-web

echo ""
echo "=== Setup Complete ==="
echo "Next steps:"
echo "  1. Run: armbian-config → System → Hardware → enable uart2"
echo "  2. Reboot"
echo "  3. systemctl start squirrel-bridge squirrel-web"
echo "  4. Access dashboard at http://$(hostname -I | awk '{print $1}'):8080"
