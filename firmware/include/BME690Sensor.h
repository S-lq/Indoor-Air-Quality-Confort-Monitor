//Function declarations for BME690 Sensor will be added here.
#pragma once
#include "SensorData.h"

class BME690{
public:
    bool begin(); //Initializes the BME690 sensor. Returns true if successful.
    bool getData(SensorData &data) const; //Retrieves the latest data from the BME690 sensor and stores it in the provided SensorData struct. Returns true if successful.
    bool update(); //Updates the BME690 sensor readings and stores them in the global SensorData struct. Returns true if successful.
private:
    bool status = false; //Indicates whether the BME690 sensor is initialized and ready for use.
    bool hasData = false; //Indicates whether update has passed

    SensorData latestData{};
};

bool initializeBME690I2C();

bool testBME690Connection();