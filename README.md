# ESP32 Bluetooth Classic Scanner

A quick, standalone ESP32 utility that scans for nearby **Bluetooth Classic** devices (like Bluetooth speakers, headphones, or modules in pairing mode) and shows their names and MAC addresses right on a `1.3"` `SH1106` OLED screen—and logs the full list over Serial.

Built when debugging Bluetooth audio pairing so you don't have to guess device names or MAC addresses.

## What You Need
- **Board:** ESP32 DevKit (`ESP32-D0WD-V3` or similar)
- **Display:** `1.3"` I2C OLED (`SH1106`, `128×64`, address `0x3C`)
- **Input:** Capacitive touch sensor (active-HIGH, like a `TTP223`)

## Wiring

| Component | Pin | ESP32 Pin |
| :--- | :--- | :--- |
| **OLED** | `VCC` | `3.3V` |
| **OLED** | `GND` | `GND` |
| **OLED** | `SDA` | `GPIO 21` |
| **OLED** | `SCL` | `GPIO 22` |
| **Touch Sensor** | `VCC` | `3.3V` |
| **Touch Sensor** | `GND` | `GND` |
| **Touch Sensor** | `DO` | `GPIO 27` |

## Library Dependencies
- `U8g2` (by olikraus)
- `BluetoothSerial` (included with the ESP32 Arduino core)

## Build & Upload

Using `arduino-cli`:
```bash
arduino-cli compile --fqbn esp32:esp32:esp32 .
arduino-cli upload -p /dev/ttyUSB0 --fqbn esp32:esp32:esp32 .
```

Or open `ESP32_BT_Scanner.ino` in the Arduino IDE, select **ESP32 Dev Module**, and upload.

## How to Use
1. Put your Bluetooth speaker or headphones into pairing mode.
2. Power on the ESP32—it automatically runs a 10-second Bluetooth Classic discovery scan on boot.
3. View the found devices on the OLED (or open the Serial Monitor at `115200` baud for the full list).
4. **Tap the touch sensor (`GPIO 27`)** anytime to run another scan.
