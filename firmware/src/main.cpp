#include <Arduino.h>
#include <Wire.h>
#include "BME690Sensor.h"
#include "BMV080Sensor.h"
#include "ExternalDisplay.h"
#include "misc.h"
#include "SensorData.h"

SensorData readings;

void setup() {
    Serial.begin(115200);
    Serial.println("Indoor Air Quality Monitor started!");

    // Initialize I2C communication
    Wire.begin(SDA_PIN, SCL_PIN);

    // Initialize Sensors



}

void loop() {
    Serial.println("ESP32 is running.");

    // Update and Read data from sensors
    bme690.update();
    bmv080.update();

    // Relay Sensor Data to External Display

    // Update Fan Speed/LED depending on Temperature/Humidity

    // Update External Display

    // Update onboard LED to reflect Air Quality Status
}
