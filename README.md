# IOT03 ESP32 Project

This project is an ESP32-based IoT system that reads DHT22 temperature and humidity data, displays status on an SSD1306 OLED, sounds a buzzer when temperature exceeds a Firebase threshold, and sends data to Firebase Realtime Database.

## Files

- `platformio.ini` - PlatformIO project configuration
- `src/main.cpp` - Main Arduino/ESP32 application code

## Requirements

- VS Code with PlatformIO extension installed
- ESP32 development board
- DHT22 sensor connected to GPIO 4
- SSD1306 OLED connected to I2C pins GPIO 21 (SDA) and GPIO 22 (SCL)
- Buzzer connected to GPIO 18

## Notes

- Update `WIFI_SSID`, `WIFI_PASSWORD`, and `DATABASE_URL` in `src/main.cpp` as needed.
- This project uses `WiFiClientSecure` in insecure mode for HTTPS access to Firebase.
