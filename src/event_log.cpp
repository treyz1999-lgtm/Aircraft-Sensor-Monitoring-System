#include "event_log.h"


void EventLog::addEvent(const SensorState& state){
    SensorEvent event{
        state,
        std::chrono::system_clock::now()
    };

    events.push_back(event);

}

const std::vector<SensorEvent>& EventLog::getEvents() const
{
    return events;
}