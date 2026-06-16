# SPE Temperature Dashboard — Embedded Systems Software Integration

**Trade Code:** SPE  
**Candidate:** Cyizere Happy  
**Project:** Temperature Monitoring System with MQTT & Live Web Dashboard

---

## Project Overview

A full end-to-end embedded system that reads temperature from a DHT11 sensor via Arduino Uno, displays it on a 16×2 I2C LCD, streams it to a PC over USB serial, publishes it to an MQTT broker on a VPS, and visualises it on a live web dashboard.

```
DHT11 Sensor → Arduino Uno → LCD Display
                    ↓
              USB Serial (COM11, 9600 bps)
                    ↓
            PC Python Client
                    ↓
        MQTT Broker (VPS — Mosquitto)
          Topic: spe/temperature
                    ↓
         Web Dashboard (index.html)
```

---

## Repository Structure

```
repo/
├── temp_lcd_i2c_serial/
│   └── temp_lcd_i2c_serial.ino  # Arduino sketch (temperature + LCD + serial)
├── screenshots/
│   ├── 01_arduino_serial_monitor.png
│   ├── 02_python_client_output.png
│   ├── 03_dashboard_connected.png
│   ├── 04_lcd_display.jpg
│   ├── 05_pm2_status.png
│   └── 06_mqtt_live_sub.png
├── index.html                   # Live web dashboard (MQTT over WebSocket)
├── mqtt.py                      # PC Python client — serial → MQTT bridge
└── README.md
```

---

## Hardware

| Component | Connection |
|---|---|
| DHT11 DATA pin | Arduino Digital Pin 2 |
| DHT11 VCC pin | Arduino Digital Pin 7 (software power) |
| DHT11 GND pin | Arduino GND |
| LCD SDA | Arduino A4 |
| LCD SCL | Arduino A5 |
| LCD I2C Address | 0x27 |
| LCD Size | 16 × 2 |

---

## Part 1 — Arduino (temperature_lcd.ino)

### What It Does
- Powers the DHT11 from Digital Pin 7
- Reads temperature every 2 seconds
- **Row 1:** Displays candidate name — scrolls horizontally if longer than 16 characters
- **Row 2:** Displays live temperature (e.g. `Temp: 27.5°C`)
- Sends `TEMP,<value>` over USB serial at 9600 bps

### Libraries Required
Install these via Arduino IDE → Tools → Manage Libraries:

| Library | Install Name |
|---|---|
| DHT sensor library | `DHT sensor library` by Adafruit |
| LiquidCrystal I2C | `LiquidCrystal I2C` by Frank de Brabander |
| Wire (built-in) | Already included with Arduino IDE |

### Serial Output Format
```
TEMP,27.5
TEMP,27.6
TEMP,27.5
```

---

## Part 2 — PC Python Client (mqtt.py)

### What It Does
- Opens the Arduino serial port (`COM11`, 9600 bps)
- Reads lines starting with `TEMP,`
- Prints the temperature value to the terminal in real time
- Publishes the value to the MQTT broker at `157.173.101.159:1883`
- Topic: `spe/temperature`

### Requirements
```bash
pip install pyserial paho-mqtt
```

### Running the Client
```bash
python mqtt.py
```

**Expected terminal output:**
```
Listening for temperature data...
Temperature: 27.5
Temperature: 27.6
Temperature: 27.5
```

---

## Part 3 — MQTT Broker Setup (VPS — Mosquitto)

> See the **VPS Setup Guide** section below for full step-by-step instructions.

**Broker:** Mosquitto running on Ubuntu VPS  
**VPS IP:** `157.173.101.159`  
**MQTT Port:** `1883` (used by Python client)  
**WebSocket Port:** `9001` (used by browser dashboard)  
**Topic:** `spe/temperature`

---

## Part 4 — Web Dashboard (index.html)

### What It Does
- Connects to the MQTT broker over WebSocket (`ws://157.173.101.159:9001`)
- Displays the live temperature in a large hero readout
- Shows connection status, last update time, and dashboard uptime
- Updates with a smooth pulse animation on every new reading

### How to View
The dashboard is **permanently deployed** on the VPS and accessible at:
```
http://157.173.101.159:8211
```
Or open `index.html` locally in any browser — it connects to the broker over the internet automatically.

---

## Communication Details

| Link | Details |
|---|---|
| **Serial (Arduino → PC)** | Port: `COM11` · Baud Rate: `9600 bps` · Format: `TEMP,<value>\n` |
| **MQTT (PC → Broker)** | Broker: `157.173.101.159:1883` · Topic: `spe/temperature` · Protocol: MQTT v3.1.1 |
| **WebSocket (Broker → Browser)** | `ws://157.173.101.159:9001` · Topic: `spe/temperature` |

---

## VPS Deployment

**Provider:** BLUHUB Ltd (vmi2305190)  
**VPS IP:** `157.173.101.159`  
**User:** `user211`

### MQTT Broker
Mosquitto was pre-installed and pre-configured on the VPS by the provider with:
- Port `1883` for standard MQTT (used by `mqtt.py`)
- Port `9001` for WebSocket MQTT (used by the browser dashboard)
- Anonymous access enabled on both ports

Verified working with:
```bash
mosquitto_sub -h localhost -t spe/temperature
# Output: live temperature values appearing in real time ✅
```

### Dashboard Deployment
The dashboard (`index.html`) is deployed permanently using **pm2** — no sudo required:

```bash
# Upload file
scp index.html user211@157.173.101.159:~/spe-dashboard/index.html

# Deploy with pm2
cd ~/spe-dashboard
pm2 start "python3 -m http.server 8211" --name spe-dashboard
pm2 save
```

pm2 keeps the server running after logout and across reboots.

**Live dashboard URL:**
```
http://157.173.101.159:8211
```

---

## Screenshot Checklist

Take these screenshots and save them in the `screenshots/` folder:

| # | What to Capture | Filename |
|---|---|---|
| 1 | Arduino IDE Serial Monitor showing `TEMP,xx.x` lines | `01_arduino_serial_monitor.png` |
| 2 | Python client terminal showing `Temperature: xx.x` lines | `02_python_client_output.png` |
| 3 | Web dashboard in browser with green "Broker Live" dot and live temperature | `03_dashboard_connected.png` |
| 4 | LCD display showing name on row 1 and temperature on row 2 | `04_lcd_display.jpg` |
| 5 | VPS terminal: `pm2 status` showing `spe-dashboard` online | `05_pm2_status.png` |
| 6 | VPS terminal: `mosquitto_sub` receiving live values from Python client | `06_mqtt_live_sub.png` |

---

## Quick Start (All Together)

1. **Flash** `temp_lcd_i2c_serial/temp_lcd_i2c_serial.ino` to Arduino Uno via Arduino IDE
2. **Connect** Arduino to PC via USB (COM11)
3. **Run** `python mqtt.py` on PC
4. **Open** `http://157.173.101.159:8211` in any browser
5. Watch the temperature update live on the LCD, terminal, and dashboard simultaneously ✅

---

## Troubleshooting

| Problem | Solution |
|---|---|
| `serial.SerialException: could not open port COM11` | Check device manager for the correct COM port; update `SERIAL_PORT` in `mqtt.py` |
| Dashboard shows "Disconnected" | Confirm port 9001 is open on VPS (`sudo ufw allow 9001`) and Mosquitto WebSocket listener is configured |
| LCD shows nothing | Verify I2C address with an I2C scanner sketch; try `0x3F` if `0x27` doesn't work |
| DHT11 shows `Sensor Error` | Check wiring; ensure Pin 7 is set HIGH before calling `dht.begin()` |
| Python script can't connect to broker | Confirm port 1883 is open (`sudo ufw allow 1883`) and Mosquitto is running |