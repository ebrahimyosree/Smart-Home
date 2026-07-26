# 🏠 Smart Home Automation System

A simple Smart Home Automation System built using Arduino that combines home security, environmental monitoring, automatic lighting, and garage door control in a single embedded application.

The project integrates multiple sensors and actuators to automate common household tasks while improving convenience and security. All system components are managed through a single Arduino program using non-blocking timing with `millis()` for efficient multitasking.

![Project photo](home.jpg)
---

## 📖 Overview

This project demonstrates the implementation of a basic smart home using Arduino and several electronic modules. The system provides password-protected door access, automatic garage door operation, room lighting based on ambient light, and real-time temperature and humidity monitoring.

The LCD displays system information and user messages, while sensors continuously monitor the environment and trigger the appropriate actions automatically.

---

## ✨ Features

- Password-protected main door using a keypad
- Servo-controlled door lock
- Automatic garage door control
- Temperature and humidity monitoring
- Automatic lighting using an LDR sensor
- LCD interface for system status
- Infrared sensors for motion and vehicle detection
- Non-blocking operation using `millis()`

---

## 🛠 Hardware Components

- Arduino Uno
- 16×2 I2C LCD
- 4×3 Keypad
- DHT11 Temperature & Humidity Sensor
- LDR Light Sensor
- Ultrasonic Sensor (HC-SR04)
- IR Sensors
- Servo Motors
- LEDs
- Jumper Wires & Breadboard

---

## ⚙️ System Operation

The system continuously performs several tasks simultaneously:

1. Waits for the correct password to unlock the main door.
2. Detects people passing through the entrance and closes the door automatically.
3. Measures temperature and humidity and displays the readings on the LCD.
4. Turns room lights on or off depending on ambient light levels.
5. Opens the garage door when a vehicle is detected and closes it after the vehicle passes.

---

## 📂 Repository Contents

```
.
├── SmartHome.c
├── home.jpg
└── README.md
```

---

## 📚 Libraries Used

- Servo
- LiquidCrystal_I2C
- Keypad
- DHT11

---

## 🚀 Future Improvements

- Mobile application integration
- Wi-Fi monitoring using ESP8266/ESP32
- RFID or fingerprint authentication
- Fire and gas detection
- Voice assistant integration
- IoT cloud monitoring and notifications

---

## 📄 License

This project was developed for educational purposes and can be modified or extended for learning and research.
