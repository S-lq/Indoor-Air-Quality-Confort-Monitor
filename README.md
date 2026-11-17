# Indoor Air Quality Confort Monitor

This is a project initially made for EE174 at SJSU made by:

Ala Omidfar, Ashton York, Zaina Nisar, Yen-Lin Chen, Zhibin Lin

This project uses an ESP32-S3 in addition to peripheral sensors to monitor indoor environmental conditions

## Planned Features

- Air Quality Measurement via BMV080 (I2C)
- Temperature Measurement via BMV080 (I2C)
- Readings Displayed on OLED screen (I2C)
- LED for quick checking of environmental conditions
- Dynamic Fan with speed dependent on environmental conditions (PWM transistor driven)

## Hardware Components

- ESP32-S3-N16R8
- Bosch BMV080 Particulate Matter Sensor
- DS18B20 Temperature Probe 

## Software

- Written in C/C++ Using PlatformIO IDE for Project Management
- BMV080 SDK 11.2.0 
- BME690 BSEC 3.3.X  

## Hardware Setup

- plug in ESP32
- Check Device Manager under Ports for a COM port to verify connection
- Build and Monitor using PlatformIO IDE