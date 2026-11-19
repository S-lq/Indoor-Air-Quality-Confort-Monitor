//Function declarations for BMV080 Sensor will be added here.
#pragma once
#include "SensorData.h"

extern "C" {
#include "bmv080.h"
}

class BMV080 {
public:
    bool begin();
    bool update();
    bool getData(SensorData& outputData) const;

private:
    static void dataReadyCallback(
        bmv080_output_t output,
        void* callbackParameters
    );

    static uint32_t getTickMilliseconds();

    void storeOutput(const bmv080_output_t& output);

    bool status = false;
    bool hasData = false;

    SensorData latestData{};

    bmv080_handle_t sensorHandle = nullptr;
    void* spiDevice = nullptr;
};