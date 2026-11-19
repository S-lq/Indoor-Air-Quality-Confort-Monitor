// SensorData.h
#pragma once

struct SensorData {
    //BME690 Sensor Data
    float temperature = 0.0f;  //Temperature in degrees Celsius
    float humidity = 0.0f;     //Humidity in percentage
    float pressure = 0.0f;     //Pressure in hPa
    float iaq = 0.0f;          //Indoor Air Quality
    float voc = 0.0f;          //Volatile Organic Compounds

    //BMV080 Sensor Data
    float pm1 = 0.0f;          //Particulate Matter 1.0 in ug/m^3
    float pm2_5 = 0.0f;         //Particulate Matter 2.5 in ug/m^3
    float pm10 = 0.0f;         //Particulate Matter 10 in ug/m^3
};

