"""
Serial-to-WebSocket bridge for Arduino UNO + DHT11 monitoring.

Reads lines like:  DATA,<humidity>,<temperature>,<heatindex>
from the Arduino's Serial port, and broadcasts them as JSON
to any connected browser over WebSocket.

Install dependencies first:
    pip install pyserial websockets

Run:
    python server.py
"""

import asyncio
import json
import sys

import serial
import websockets

# ---------- Configuration ----------
SERIAL_PORT = "COM4"   # change to your Arduino's port (e.g. "/dev/ttyUSB0" on Linux/Mac)
BAUD_RATE = 9600
WS_HOST = "localhost"
WS_PORT = 8765
# ------------------------------------

try:
    ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1)
    print(f"Connected to {SERIAL_PORT} at {BAUD_RATE} baud.")
except serial.SerialException as e:
    print(f"Could not open serial port {SERIAL_PORT}: {e}")
    print("Check the port name in Arduino IDE (Tools > Port) and update SERIAL_PORT above.")
    sys.exit(1)

connected_clients = set()


async def read_serial_and_broadcast():
    """Continuously read from serial and push new readings to all connected clients."""
    while True:
        try:
            line = ser.readline().decode(errors="ignore").strip()
        except Exception as e:
            print(f"Serial read error: {e}")
            await asyncio.sleep(1)
            continue

        if line.startswith("DATA,"):
            parts = line.split(",")
            if len(parts) == 4:
                _, h, t, hi = parts
                data = {
                    "humidity": h,
                    "temperature": t,
                    "heatindex": hi,
                }
                message = json.dumps(data)
                print("Broadcasting:", message)

                stale = set()
                for ws in connected_clients:
                    try:
                        await ws.send(message)
                    except websockets.exceptions.ConnectionClosed:
                        stale.add(ws)
                connected_clients.difference_update(stale)

        await asyncio.sleep(0.1)


async def handler(websocket):
    """Register each new browser connection."""
    print("Client connected.")
    connected_clients.add(websocket)
    try:
        async for _ in websocket:
            pass  # this server only sends data, doesn't expect messages from client
    except websockets.exceptions.ConnectionClosed:
        pass
    finally:
        connected_clients.discard(websocket)
        print("Client disconnected.")


async def main():
    async with websockets.serve(handler, WS_HOST, WS_PORT):
        print(f"WebSocket server running at ws://{WS_HOST}:{WS_PORT}")
        await read_serial_and_broadcast()


if __name__ == "__main__":
    try:
        asyncio.run(main())
    except KeyboardInterrupt:
        print("\nShutting down.")
        ser.close()