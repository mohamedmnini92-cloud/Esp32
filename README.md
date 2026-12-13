# ESP32 OLED & MPU6050 Telemetry Node

Open-source embedded firmware for ESP32 that reads 3-axis accelerometer data from an MPU6050 sensor over I2C, computes acceleration magnitude, detects motion states, and renders live telemetry on a 128x64 OLED display.

## Hardware Connections (Default ESP32 I2C)
- **VCC:** 3.3V
- **GND:** GND
- **SDA:** GPIO 21 (OLED & MPU6050)
- **SCL:** GPIO 22 (OLED & MPU6050)

## Required Libraries
- `Adafruit GFX Library`
- `Adafruit SSD1306`
- `MPU6050` (Electronic Cats / jrowberg I2Cdevlib)

## License
MIT License
