#pragma once
#include<string>
#include "sensor_status.h"
#include <chrono>

struct SensorEvent{
    std::string sensorName;
    std::string unit;
    double reading;
    SensorStatus status;
    std::chrono::system_clock::time_point timestamp;
};