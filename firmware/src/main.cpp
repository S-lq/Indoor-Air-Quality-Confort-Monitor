//Include Headers + ext Libraries
#include "BME690Sensor.h"
#include "BMV080Sensor.h"
#include "ExternalDisplay.h"
#include "misc.h" //Contains Pin Defns so they dont have to be declared here since they are unchangable by software
#include "SensorData.h"

#include <stdio.h>
#include <stdint.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2c_master.h"
#include "driver/gpio.h"
#include "esp_timer.h"

//Local Class/Var declarations
SensorData readings;
BME690 bme690;
BMV080 bmv080;

extern "C" void app_main() {
    printf("Indoor Air Quality Monitor started!\n\n");

    // Initialize I2C communication
    //Wire.begin(SDA_PIN, SCL_PIN);

    // Initialize Sensors
    //bme690.begin();
    //bmv080.begin();

    if (!bme690.begin()) {  printf("BME690 initialization failed");}
    else{                   printf("BME690 initialized");}



    while (true) {
        printf("ESP32 is running.");

        // Update and Read data from sensors
        bme690.update();
        //bmv080.update();

        //Debug

        if (bme690.update() && bme690.getData(readings)) {
            printf("BME690 data updated");
            printf("\nTemperature:  %.2f", readings.temperature);
            printf("\nHumidity:     %.2f%%", readings.humidity);
            printf("\nPressure:     %.2f", readings.pressure);
            printf("\nVOC:          %.2f\n", readings.voc);

        
        }

       // if (bmv080.update() && bmv080.getData(readings)) {
       //     printf("BME690 data updated");}
        
        // Relay Sensor Data to External Display

        // Update Fan Speed/LED depending on Temperature/Humidity

        // Update External Display

        // Update onboard LED to reflect Air Quality Status


        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
