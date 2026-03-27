import serial
import json
import threading
import time
import logging
from collections import deque

log = logging.getLogger(__name__)


class ESP32Link:
    def __init__(self, port='/dev/ttyS2', baud=115200):
        self.port   = port
        self.baud   = baud
        self.ser    = None
        self.probes     = deque(maxlen=500)
        self.frames     = deque(maxlen=1000)
        self.ble_devices = deque(maxlen=200)
        self.status = {}
        self.running = True
        self._connect()

    def _connect(self):
        try:
            self.ser = serial.Serial(self.port, self.baud, timeout=1)
            log.info(f"Connected to ESP32 on {self.port}")
        except Exception as e:
            log.error(f"Could not open serial port {self.port}: {e}")
            self.ser = None

    def listen(self):
        while self.running:
            if not self.ser:
                time.sleep(2)
                self._connect()
                continue
            try:
                line = self.ser.readline().decode('utf-8', errors='ignore').strip()
                if not line:
                    continue
                data = json.loads(line)
                msg_type = data.get('type', '')

                if msg_type == 'probe':
                    self.probes.append(data)
                elif msg_type == 'frame':
                    self.frames.append(data)
                elif msg_type == 'ble':
                    self.ble_devices.append(data)
                elif msg_type == 'status':
                    self.status = data
                    log.info(f"ESP32 status: {data}")

            except json.JSONDecodeError:
                pass
            except Exception as e:
                log.warning(f"Serial error: {e}")
                self.ser = None

    def send_command(self, cmd_dict):
        if not self.ser:
            log.warning("Serial not connected — command dropped")
            return False
        try:
            payload = json.dumps(cmd_dict) + '\n'
            self.ser.write(payload.encode())
            return True
        except Exception as e:
            log.error(f"Send error: {e}")
            return False

    def get_stats(self):
        return {
            'probes':  len(self.probes),
            'frames':  len(self.frames),
            'ble':     len(self.ble_devices),
        }

    def stop(self):
        self.running = False
        if self.ser:
            self.ser.close()
