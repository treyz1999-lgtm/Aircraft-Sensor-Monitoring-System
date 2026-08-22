#pragma once
#include<string>
#include "sensor_status.h"
#include "sensor_state.h"
#include <chrono>

struct SensorEvent{
    SensorState state;
    std::chrono::system_clock::time_point timestamp;
};