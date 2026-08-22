#pragma once
#include "event_log.h"
#include "sensor.h"
#include "sensor_state.h"

#include <string>
#include <unordered_map>

class SensorMonitor {
public:
    SensorState evaluateSensor(const Sensor& sensor);
    const EventLog& getEventLog() const;

private:
    std::unordered_map<std::string, SensorStatus> previousStatuses;
    EventLog eventLog;
};
