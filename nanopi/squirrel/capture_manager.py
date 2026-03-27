import subprocess
import os
import time
import logging

log = logging.getLogger(__name__)

CAPTURE_DIR = '/root/captures'


class CaptureManager:
    def __init__(self, interface='br0'):
        self.interface = interface
        self.process   = None
        self.filename  = None

    def start(self):
        if self.process and self.process.poll() is None:
            log.warning("Capture already running")
            return self.filename

        os.makedirs(CAPTURE_DIR, exist_ok=True)
        self.filename = f'{CAPTURE_DIR}/cap_{int(time.time())}.pcap'

        self.process = subprocess.Popen([
            'tcpdump', '-i', self.interface,
            '-w', self.filename,
            '-s', '0'       # Full packet capture
        ])
        log.info(f"Capture started: {self.filename}")
        return self.filename

    def stop(self):
        if self.process and self.process.poll() is None:
            self.process.terminate()
            self.process.wait()
            log.info(f"Capture stopped: {self.filename}")
        self.process = None

    def get_status(self):
        running = self.process is not None and self.process.poll() is None
        size    = 0
        if self.filename and os.path.exists(self.filename):
            size = os.path.getsize(self.filename)
        return {
            'running':  running,
            'file':     self.filename,
            'size_mb':  round(size / 1024 / 1024, 2)
        }
