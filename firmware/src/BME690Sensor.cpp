//code for BME690 Sensor will be added here. Dependant on Bosch BSEC library. 
//This library is not included in this repository due to licensing restrictions. 
//Please download the Bosch BSEC library from Bosch's official website and place it in the lib/BoschBSEC directory.

#include "BME690Sensor.h"
#include "misc.h"
#include "SensorData.h"

bool BME690::begin() {
    // Later: initialize BME690 and BSEC here.

    /*
     * BME690/BSEC initialization will go here later:
     * - Initialize I2C communication
     * - Configure BME690 callbacks
     * - Initialize the BME690 driver
     * - Initialize BSEC
     * - Load the IAQ configuration
     */


    status = true;
    return true;
}

bool BME690::update() {
    if (!status) {
        return false;
    }

    // Later: perform one BME690/BSEC measurement here.

    /*
     * BME690/BSEC measurement code will go here later:
     * - Ask BSEC for sensor settings
     * - Read the BME690
     * - Process the values through BSEC
     * - Store results in latestData
     */

    return true;
}

bool BME690::getData(SensorData& data) const{
    if (!status) {
        return false;
    }
    data = latestData;
    return true;
}