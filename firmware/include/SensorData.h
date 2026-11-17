// SensorData.h
#pragma once

struct SensorData {
    //BME690 Sensor Data
    float temperature;
    float humidity;
    float pressure;
    float voc;

    //BMV080 Sensor Data
    float pm1;
    float pm25;
    float pm10;
};