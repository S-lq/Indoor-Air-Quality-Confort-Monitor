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

static void sensorTask(void* parameter){
    vTaskDelay(pdMS_TO_TICKS(2000));

    printf("\n\n===== NEW FIRMWARE STARTED =====\n");
    printf("sensorTask entered\n");

    //initializations
    LED_init();
    //fanInit();
    //displayInit();
    
    SensorData bmeReadings{};
    SensorData bmvReadings{};

    printf("Indoor Air Quality Monitor started!\n\n");

    if (!bme690.begin()) {printf("BME690 initialization failed\n");} 
    else {printf("BME690 initialized\n");}

    if (!bmv080.begin()) {printf("BMV080 initialization failed\n");}
    else {printf("BMV080 initialized\n");}


    printf("About to initialize OLED...\n");


    if (!displayInit()) {
        printf("OLED initialization failed\n");
    } else {
        printf("OLED initialized\n");
        displayTest();
    }
    
    printf("Finished OLED initialization...\n");
    while(true){

        //bme690.update();
        //bme690.getData(bmeReadings);
        //bmv080.update();
        //bmv080.getData(bmvReadings);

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
        }
        // Update onboard LED to reflect Air Quality Status
        if (bmvReadings.pm2_5 > 250.4) { 
            static bool switch_state = false;
            switch(switch_state){
                case false: 
                    LED_setColor(PURPLE_CODE);
                    switch_state = !switch_state;
                    break;
                default:
                    LED_setColor(0, 0 , 0);
                    switch_state = !switch_state;
                    break;
            }
            }
        else if(bmvReadings.pm2_5 > 150.4) {LED_setColor(PURPLE_CODE);}
        else if(bmvReadings.pm2_5 > 55.4) {LED_setColor(RED_CODE);}
        else if (bmvReadings.pm2_5 > 35.4) {LED_setColor(ORANGE_CODE);}
        else if (bmvReadings.pm2_5 > 12) {LED_setColor(YELLOW_CODE);}
        else {LED_setColor(GREEN_CODE);}

        // Update [Fan] Speed

        if (bmeReadings.temperature > 32){
            setFanSpeed(100); 
            printf("Fan Speed: High\n");
        }
        else if (bmeReadings.temperature > 28){
            setFanSpeed(75); 
            printf("Fan Speed: Medium\n");
        }
        else if (bmeReadings.temperature > 23){
            setFanSpeed(50);
            printf("Fan Speed: Low\n");
        }
        else {
            setFanSpeed(0); 
            printf("Fan Speed: off\n");
        }


        // Relay Sensor Data to [External Display]
        displayShowReadings(
            bmeReadings,
            bmvReadings
        );

        vTaskDelay(pdMS_TO_TICKS(500)); //0.5 sec delay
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