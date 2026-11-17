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
for (int i = 0; i < 100; i++) {
        LED_setColor(i, 0, 0); // Red
        delay(5);
    }
for (int i = 0; i < 100; i++) {
        LED_setColor(0, i, 0); // Green
        delay(5);
    }
for (int i = 0; i < 100; i++) {
        LED_setColor(0, 0, i); // Blue
        delay(5);
    }
    LED_setColor(0, 0, 0); // Turn off the LED
    delay(2000);

}

