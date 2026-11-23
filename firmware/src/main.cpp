//Include Headers + ext Libraries
#include "BME690Sensor.h"
#include "BMV080Sensor.h"
#include "ExternalDisplay.h"
#include "misc.h" //Contains Pin Defns so they dont have to be declared here since they are unchangable by software
#include "SensorData.h"
#include "AirQuality.h"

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

static void sensorTask(void* parameter){
    SensorData bmeReadings{};
    SensorData bmvReadings{};
    AirQuality airQuality = AirQuality::Good;

    printf("Indoor Air Quality Monitor started!\n\n");

    if (!bme690.begin()) {printf("BME690 initialization failed\n");} 
    else {printf("BME690 initialized\n");}

    if (!bmv080.begin()) {printf("BMV080 initialization failed\n");}
    else {printf("BMV080 initialized\n");}

    while(true){
        //debug
        printf("ESP32 is running.\n");
        if (bme690.update() && bme690.getData(bmeReadings)) {
            printf("\n**BME690 data updated**\n\n");
            printf("Temperature:  %.2f C\n", bmeReadings.temperature);
            printf("Humidity:     %.2f%%\n", bmeReadings.humidity);
            printf("Pressure:     %.2f mmHg\n", bmeReadings.pressure/133.3224f);
            //printf("\nVOC:        %.2f\n", readings.voc); Not Coded (yet)
        }

        if (bmv080.update() && bmv080.getData(bmvReadings)) {
             printf("\nBMV080 data updated\n");
             printf("PM1:         %.2f ug/m^3\n", bmvReadings.pm1);
             printf("PM2.5:       %.2f ug/m^3\n", bmvReadings.pm2_5);
             printf("PM10:        %.2f ug/m^3\n", bmvReadings.pm10);

             airQuality = classifyPM25(bmvReadings.pm2_5, airQuality);
             printf("Air quality: %s (fan %d%%)\n", airQualityName(airQuality), fanDutyPercent(airQuality));
        }
        // Update onboard LED to reflect Air Quality Status
        // Update [Fan] Speed


        // Update onboard LED to reflect Air Quality Status


        // Relay Sensor Data to [External Display]

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

extern "C" void app_main()
{
    BaseType_t result = xTaskCreate(
        sensorTask,
        "sensor_task",
        12288,
        nullptr,
        5,
        nullptr
    );

    if (result != pdPASS) {
        printf("Failed to create sensor task\n");
    }
}