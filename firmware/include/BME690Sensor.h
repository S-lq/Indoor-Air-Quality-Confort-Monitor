//Function declarations for BME690 Sensor will be added here.
#pragma once
#include "SensorData.h"

struct BME690{
public:
    bool begin(); //Initializes the BME690 sensor. Returns true if successful.
    bool read(SensorData &data); //Reads data from the BME690 sensor and stores it in the provided SensorData struct. Returns true if successful.
    bool getData(SensorData &data); //Retrieves the latest data from the BME690 sensor and stores it in the provided SensorData struct. Returns true if successful.
    bool update(); //Updates the BME690 sensor readings and stores them in the global SensorData struct. Returns true if successful.
private:
    bool status = false; //Indicates whether the BME690 sensor is initialized and ready for use.
}bme690; //Global instance of the BME690 sensor class for easy access throughout the program.
