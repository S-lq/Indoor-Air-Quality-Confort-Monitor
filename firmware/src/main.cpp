#include "BME690Sensor.h"
#include "BMV080Sensor.h"
#include "ExternalDisplay.h"
#include "misc.h"
#include "SensorData.h"
#include "AirQuality.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

SensorData readings;
BME690 bme690;
BMV080 bmv080;

static void sensorTask(void* parameter){
    SensorData bmeReadings{};
    SensorData bmvReadings{};
    AirQuality airQuality = AirQuality::Good;
// Defined in ExternalDisplay.cpp
extern volatile int g_fan_speed_percent;

enum AirQualityState {
    AIR_GOOD,
    AIR_MODERATE,
    AIR_POOR
};

static AirQualityState airState = AIR_GOOD;
static float filteredPM25 = 0.0f;
static bool pmInitialized = false;

static void updateAirQuality(float pm25)
{
    if (pm25 < 0.0f) {
        return;
    }

    // Smooth the PM2.5 value.
    if (!pmInitialized) {
        filteredPM25 = pm25;
        pmInitialized = true;
    } else {
        filteredPM25 =
            (0.20f * pm25) +
            (0.80f * filteredPM25);
    }

    AirQualityState newState = airState;

    /*
     * 2024 PM2.5 categories:
     *
     * Good:     0.0 - 9.0
     * Moderate: 9.1 - 35.4
     * Poor:     above 35.4
     *
     * Hysteresis prevents frequent fan switching.
     */

    if (airState == AIR_GOOD) {
        if (filteredPM25 > 9.0f) {
            newState = AIR_MODERATE;
        }

        if (bmv080.update() && bmv080.getData(bmvReadings)) {
             printf("\nBMV080 data updated\n");
             printf("PM1:         %.2f ug/m^3\n", bmvReadings.pm1);
             printf("PM2.5:       %.2f ug/m^3\n", bmvReadings.pm2_5);
             printf("PM10:        %.2f ug/m^3\n", bmvReadings.pm10);

             airQuality = classifyPM25(bmvReadings.pm2_5, airQuality);
             printf("Air quality: %s (fan %d%%)\n", airQualityName(airQuality), fanDutyPercent(airQuality));
    } else if (airState == AIR_MODERATE) {
        if (filteredPM25 < 8.5f) {
            newState = AIR_GOOD;
        } else if (filteredPM25 > 35.4f) {
            newState = AIR_POOR;
        }
    } else if (airState == AIR_POOR) {
        if (filteredPM25 < 34.0f) {
            newState = AIR_MODERATE;
        }
    }

    // Do not update fan or LED unnecessarily.
    if (newState == airState) {
        return;
    }

    airState = newState;

    switch (airState) {
        case AIR_GOOD:
            LED_setColor(GREEN_CODE);

            g_fan_speed_percent = 0;
            setFanSpeed(0);

            printf("Air quality: GOOD | Fan speed: 0%%\n");
            break;

        case AIR_MODERATE:
            LED_setColor(YELLOW_CODE);

            g_fan_speed_percent = 50;
            // Startup boost
            setFanSpeed(100);
            vTaskDelay(pdMS_TO_TICKS(300));
            setFanSpeed(50);

            printf("Air quality: MODERATE | Fan speed: 50%%\n");
            break;

        case AIR_POOR:
            LED_setColor(RED_CODE);

            g_fan_speed_percent = 100;
            setFanSpeed(100);

            printf("Air quality: POOR | Fan speed: 100%%\n");
            break;
    }
}

static void sensorTask(void* parameter)
{
    (void)parameter;

    vTaskDelay(pdMS_TO_TICKS(2000));

    printf("\n");
    printf("====================================\n");
    printf(" POLVERINE AIR QUALITY MONITOR\n");
    printf("====================================\n");

    LED_init();

    SensorData bmeReadings{};
    SensorData bmvReadings{};

    bool bmeOK = bme690.begin();
    bool bmvOK = bmv080.begin();

    printf("BME690 initialization: %s\n",
           bmeOK ? "SUCCESS" : "FAILED");

    printf("BMV080 initialization: %s\n",
           bmvOK ? "SUCCESS" : "FAILED");

    if (!displayInit()) {
        printf("OLED initialization failed\n");
    } else {
        printf("OLED initialized successfully\n");
        displayClear();
    }

    // Safe startup condition.
    g_fan_speed_percent = 0;
    setFanSpeed(0);
    LED_setColor(GREEN_CODE);

    while (true) {
        bool bmeUpdated = false;
        bool bmvUpdated = false;

        if (bmeOK) {
            bmeUpdated =
                bme690.update() &&
                bme690.getData(bmeReadings);

            if (bmeUpdated) {
                printf(
                    "Temperature: %.2f C, "
                    "Humidity: %.2f %%, "
                    "Pressure: %.2f Pa\n",
                    bmeReadings.temperature,
                    bmeReadings.humidity,
                    bmeReadings.pressure
                );
            }
        }

        if (bmvOK) {
            bmvUpdated =
                bmv080.update() &&
                bmv080.getData(bmvReadings);

            if (bmvUpdated) {
                updateAirQuality(bmvReadings.pm2_5);             

                printf(
                    "PM1.0: %.2f, "
                    "PM2.5: %.2f, "
                    "PM10: %.2f ug/m3\n",
                    bmvReadings.pm1,
                    bmvReadings.pm2_5,
                    bmvReadings.pm10
                );

                printf(
                    "Current fan speed: %d%%\n",
                    (int)g_fan_speed_percent
                );
            }
        }

        // Update OLED once every second.
        displayShowReadings(
            bmeReadings,
            bmvReadings
        );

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
