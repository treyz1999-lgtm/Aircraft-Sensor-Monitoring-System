#pragma once
#include "sensor_status.h"
#include <string>

struct SensorState {
    std::string sensorName;
    std::string unit;
    double reading;
    SensorStatus status;
};