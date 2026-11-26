# Indoor Air Quality Confort Monitor

This is a project initially made for EE174 at SJSU made by:

Ala Omidfar, Ashton York, Zaina Nisar, Yen-Lin Chen, Zhibin Lin

This project uses an ESP32-S3 in addition to peripheral sensors to monitor indoor environmental conditions

## Planned Features

- Air Quality Measurement via BMV080 (Communiation via SPI)
- Temperature Measurement via BME690 (Communication via I2C)
- Readings Displayed on OLED screen (Communication via I2C)
- Onboard LED for quick visual check of environmental conditions
- Dynamic Fan with speed dependent on environmental conditions (PWM transistor driven)

## Hardware Components

Polverine Sensor Board containing:
- ESP32-S3Mini
- Bosch BMV080 Particulate Matter Sensor
- Bosch BME690 Environmental Sensor (temperature, humidity, pressure, gas)

Other External Components: 
- SSD1306 128×64 I²C OLED Screen
- External 5V Fan
- 5V External Power Supply
- 1x Diode
- 1x S8050 NPN BJT
- 1x 1k Resistor

## Software

- Written in C/C++ Using PlatformIO IDE for Project Management
- BMV080 SDK 11.2.0 Library
- BME690 BSEC 3.3.X Library

Note that BMV080 and BME690 libraries are not open source and have to be downloaded from BOSCH.

## Hardware Setup

- Begin with ESP32-S3 Mini Polverine Board with BMV080 and BME690 soldered
- Connect SSD1306 to SDA/SCL ports on ESP32
- Connect Fan to External 5V power Supply with N-Channel Transistor gate connected to pin 2
- Confirm All grounds are connected
- Power Board and confirm that device appears in Device Manager
- Build and Monitor using PlatformIO IDE
