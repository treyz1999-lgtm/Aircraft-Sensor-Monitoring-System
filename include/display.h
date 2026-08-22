#pragma once

#include "sensor_state.h"
#include "sensor_status.h"
#include "sensor_event.h"

#include <string>
#include <vector>

class Display {
public:
    void renderDisplay(
        const SensorState& temperature,
        const SensorState& voltage,
        const SensorState& pressure,
        const SensorState& altitude,
        const SensorState& fuel
    ) const;

    void outputEventLog(
        const std::vector<SensorEvent>& events
    ) const;

private:
    void clearScreen() const;
    std::string statusToString(SensorStatus status) const;
};
