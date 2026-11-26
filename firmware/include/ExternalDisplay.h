//Function declarations for External Display will be added here.
#pragma once 

#include "SensorData.h"

bool displayInit();

void displayClear();

void displayTest();

void displayShowReadings(
    const SensorData& bmeReadings,
    const SensorData& bmvReadings
);

