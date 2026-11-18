//Function declarations for BMV080 Sensor will be added here.
#pragma once
#include "SensorData.h"

bool BMV080_init();

bool BMV080_read(SensorData &data); //Reads data from the BMV080 sensor and stores it in the provided SensorData struct. Returns true if successful, false otherwise.

struct BMV080{
public:
    bool begin(); //Initializes the BMV080 sensor. Returns true if successful.
    bool read(SensorData &data); //Reads data from the BMV080 sensor and stores it in the provided SensorData struct. Returns true if successful.
    bool getData(SensorData &data); //Retrieves the latest data from the BMV080 sensor and stores it in the provided SensorData struct. Returns true if successful.
    bool update(); //Updates the BMV080 sensor readings and stores them in the global SensorData struct. Returns true if successful.
private:
    bool status = false; //Indicates whether the BMV080 sensor is initialized and ready for use.
}bmv080; //Global instance of the BMV080 sensor class for easy access throughout the program.