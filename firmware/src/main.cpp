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

        //debug
        printf("ESP32 is running.\n");
        if (bme690.update() && bme690.getData(readings)) {
            printf("\n**BME690 data updated**\n\n");
            printf("Temperature:  %.2f C\n", readings.temperature);
            printf("Humidity:     %.2f%%\n", readings.humidity);
            printf("Pressure:     %.2f mmHg\n", readings.pressure/133.3224);
            //printf("\nVOC:        %.2f\n", readings.voc); Not Coded (yet)
        }

        //if (bmv080.update() && bmv080.getData(readings)) {
        //     printf("\nBMV080 data updated\n");}
        //     printf("PM1:         %.2f ug/m^3\n", readings.pm1);
        //     printf("PM2.5:       %.2f ug/m^3\n", readings.pm2_5);
        //     printf("PM10:        %.2f ug/m^3\n", readings.pm10);

        // Update onboard LED to reflect Air Quality Status
        // Update [Fan] Speed


        // Update onboard LED to reflect Air Quality Status


        // Relay Sensor Data to [External Display]

        vTaskDelay(pdMS_TO_TICKS(10000));
    }
}
