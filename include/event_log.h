#pragma once
#include<vector>
#include "sensor_event.h"
#include "sensor_state.h"

class EventLog{

public:
    void addEvent( const SensorState& state);

    const std::vector<SensorEvent>& getEvents() const;

private:
    std::vector<SensorEvent> events;

};