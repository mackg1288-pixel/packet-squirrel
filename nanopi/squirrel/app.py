from flask import Flask, render_template, jsonify, request, send_file
from serial_listener import ESP32Link
from capture_manager import CaptureManager
import threading
import os
import time
import logging

logging.basicConfig(level=logging.INFO, format='[%(asctime)s] %(levelname)s: %(message)s')

app = Flask(__name__)

esp     = ESP32Link(port='/dev/ttyS2', baud=115200)
capture = CaptureManager(interface='br0')

listener_thread = threading.Thread(target=esp.listen, daemon=True)
listener_thread.start()


# ── Pages ────────────────────────────────────────────────────────────────────

@app.route('/')
def dashboard():
    return render_template('dashboard.html')


# ── ESP32 Control ─────────────────────────────────────────────────────────────

@app.route('/api/wifi_sniff/start', methods=['POST'])
def start_wifi_sniff():
    data = request.json or {}
    ch   = data.get('channel', 1)
    hop  = data.get('hop', False)
    esp.send_command({'cmd': 'wifi_sniff', 'action': 'start', 'channel': ch, 'hop': hop})
    return jsonify({'status': 'started', 'channel': ch, 'hop': hop})

@app.route('/api/wifi_sniff/stop', methods=['POST'])
def stop_wifi_sniff():
    esp.send_command({'cmd': 'wifi_sniff', 'action': 'stop'})
    return jsonify({'status': 'stopped'})

@app.route('/api/probe_track/start', methods=['POST'])
def start_probe_track():
    esp.send_command({'cmd': 'probe_track', 'action': 'start'})
    return jsonify({'status': 'started'})

@app.route('/api/probe_track/stop', methods=['POST'])
def stop_probe_track():
    esp.send_command({'cmd': 'probe_track', 'action': 'stop'})
    return jsonify({'status': 'stopped'})

@app.route('/api/evil_twin/start', methods=['POST'])
def start_evil_twin():
    data    = request.json or {}
    ssid    = data.get('ssid', 'FreeWiFi')
    channel = data.get('channel', 1)
    esp.send_command({'cmd': 'evil_twin', 'action': 'start', 'ssid': ssid, 'channel': channel})
    return jsonify({'status': 'started', 'ssid': ssid})

@app.route('/api/evil_twin/stop', methods=['POST'])
def stop_evil_twin():
    esp.send_command({'cmd': 'evil_twin', 'action': 'stop'})
    return jsonify({'status': 'stopped'})

@app.route('/api/ble_scan/start', methods=['POST'])
def start_ble_scan():
    data     = request.json or {}
    duration = data.get('duration', 10)
    esp.send_command({'cmd': 'ble_scan', 'action': 'start', 'duration': duration})
    return jsonify({'status': 'started', 'duration': duration})

@app.route('/api/stop_all', methods=['POST'])
def stop_all():
    esp.send_command({'cmd': 'stop_all'})
    capture.stop()
    return jsonify({'status': 'all stopped'})


# ── Data ──────────────────────────────────────────────────────────────────────

@app.route('/api/status')
def get_status():
    esp.send_command({'cmd': 'status'})
    time.sleep(0.3)
    return jsonify({
        'esp32':   esp.status,
        'capture': capture.get_status(),
        'stats':   esp.get_stats()
    })

@app.route('/api/probes')
def get_probes():
    return jsonify(list(esp.probes))

@app.route('/api/frames')
def get_frames():
    return jsonify(list(esp.frames))

@app.route('/api/ble')
def get_ble():
    return jsonify(list(esp.ble_devices))


# ── PCAP Capture ──────────────────────────────────────────────────────────────

@app.route('/api/capture/start', methods=['POST'])
def start_capture():
    filename = capture.start()
    return jsonify({'status': 'capturing', 'file': filename})

@app.route('/api/capture/stop', methods=['POST'])
def stop_capture():
    capture.stop()
    return jsonify({'status': 'stopped'})

@app.route('/api/captures')
def list_captures():
    files = os.listdir('/root/captures')
    return jsonify(sorted(files, reverse=True))

@app.route('/api/captures/<filename>')
def download_capture(filename):
    path = f'/root/captures/{filename}'
    if os.path.exists(path):
        return send_file(path, as_attachment=True)
    return jsonify({'error': 'not found'}), 404


if __name__ == '__main__':
    os.makedirs('/root/captures', exist_ok=True)
    app.run(host='0.0.0.0', port=8080, debug=False)
