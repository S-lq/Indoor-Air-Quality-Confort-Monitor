# Indoor Air Quality Confort Monitor

This is a project initially made for EE174 at SJSU made by:

Ala Omidfar, Ashton York, Zaina Nisar, Yen-Lin Chen, Zhibin Lin

This project uses an ESP32-S3 in addition to peripheral sensors to monitor indoor environmental conditions

## Planned Features

- Air Quality Measurement via BMV080 (Communiation via I2C)
- Temperature Measurement via BME690 (Communication via SPI)
- Readings Displayed on OLED screen (Communication via I2C)
- Board LED for quick checking of environmental conditions
- Dynamic Fan with speed dependent on environmental conditions (PWM transistor driven)

## Hardware Components

Polverine Sensor Board containing:
- ESP32-S3Mini
- Bosch BMV080 Particulate Matter Sensor
- Bosch BME 690 Temperature Sensor

- SSD1306 128×64 I²C OLED Screen
- External Fan
- 5V External Power Supply

## Software

- Written in C/C++ Using PlatformIO IDE for Project Management
- BMV080 SDK 11.2.0 Library
- BME690 BSEC 3.3.X Library

## Hardware Setup

- plug in ESP32
- Check Device Manager under Ports for a COM port to verify connection
- Build and Monitor using PlatformIO IDE