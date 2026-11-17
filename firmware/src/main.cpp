#include <Arduino.h>
#include <Wire.h>
#include "AirQuality.h"
#include "TemperatureSensor.h"
#include "ExternalDisplay.h"
#include "misc.h"

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println("Indoor Air Quality Monitor started!");


}

void loop() {
    Serial.println("ESP32 is running.");
    delay(1000);
}

void I2C_Communicate(byte address, byte *data, size_t length) {
    Wire.beginTransmission(address);
    Wire.write(data, length);
    Wire.endTransmission();

}