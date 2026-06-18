# DHT11 Climate Monitor with OLED Display and Live Web Dashboard

Real-time temperature, humidity, and heat index monitoring using an Arduino UNO, a DHT11 sensor, and an SSD1306 OLED display — with a live web dashboard built using HTML, CSS, and JavaScript.

## Overview

This project reads temperature and humidity data from a DHT11 sensor connected to an Arduino UNO. The readings are displayed locally on an OLED screen and also sent over Serial to a Python bridge server, which forwards the data to a browser-based dashboard in real time via WebSocket.

## Features

- Live temperature, humidity, and heat index readings
- On-device OLED display output
- Real-time web dashboard with live-updating chart
- Single-file frontend (HTML, CSS, JS combined)

## Hardware Used

- Arduino UNO
- DHT11 temperature and humidity sensor
- SSD1306 128x64 OLED display (I2C)
- Jumper wires, breadboard



### Connections

| Component | Pin | Arduino Pin |
|-----------|-----|--------------|
| DHT11     | VCC | 3V3 |
| DHT11     | GND | GND |
| DHT11     | OUT | Pin 2 |
| OLED      | VCC | 3V3 |
| OLED      | GND | GND |
| OLED      | SCL | A5 |
| OLED      | SDA | A4 |

## Software / Libraries Required

Arduino IDE libraries (install via Library Manager):
- `DHT sensor library` (Adafruit)
- `U8glib`

Python packages (for the bridge server):
```bash
pip install pyserial websockets
```

## How It Works

1. The Arduino reads humidity and temperature from the DHT11 sensor every 2 seconds.
2. Readings are displayed on the OLED screen.
3. The Arduino also prints a `DATA,<humidity>,<temperature>,<heatindex>` line over Serial.
4. `server.py` (running on a PC connected to the Arduino) reads this Serial data and broadcasts it as JSON over WebSocket.
5. `index.html`, opened in any browser, connects to the WebSocket server and displays live readings with a real-time chart.

## Setup Instructions

1. Wire the components as shown in the circuit diagram above.
2. Open `arduino_dht_oled.ino` in the Arduino IDE, install the required libraries, and upload it to your Arduino UNO.
3. On your computer, find the Arduino's COM port (Arduino IDE → Tools → Port).
4. Open `server.py` and update the `SERIAL_PORT` value to match your port.
5. Install dependencies and run the server:
   ```bash
   pip install pyserial websockets
   python server.py
   ```
6. Open `index.html` in your browser and click **Connect**.

## Results

![Result 1](result_photo1.jpg)
![Result 2](result_photo2.jpg)

## Project Structure

```
.
├── arduino_dht_oled.ino   # Arduino sketch for DHT11 + OLED
├── server.py              # Python Serial-to-WebSocket bridge
├── index.html             # Live web dashboard (HTML/CSS/JS)
├── circuit_diagram.png    # Wiring diagram
└── result_photo1.jpg      # Demo photos
```

## Future Improvements

- Switch to ESP32 for built-in WiFi and cloud connectivity (no PC bridge needed)
- Store historical data in a database for long-term trend analysis
- Add alerts/notifications for threshold breaches (e.g. high humidity)

## Author

Mrudula Bankar (MRUDU'S STUDIO)
