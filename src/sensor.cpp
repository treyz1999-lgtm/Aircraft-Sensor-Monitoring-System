#include "sensor.h"

Sensor::Sensor(
    const std::string& name,
    const std::string& unit,
    double initialReading
)
    : name(name),
      unit(unit),
      currentReading(initialReading)
{
    //nothing needed here for now
}

//function definitons

const std::string& Sensor::getName() const{
    return name;
}

const std::string& Sensor::getUnit() const{
    return unit;
}

double Sensor::getReading() const{
    return currentReading;
}

void Sensor::updateReading( double delta){
    currentReading += delta;
}

std::optional<double> Sensor::getMinWarningThreshold() const{
    return minWarningThreshold;
}
std::optional<double> Sensor::getMaxWarningThreshold() const{
    return maxWarningThreshold;
}

std::optional<double> Sensor::getMinCriticalThreshold() const{
    return minCriticalThreshold;
}
std::optional<double> Sensor::getMaxCriticalThreshold() const{
    return maxCriticalThreshold;
}

std::optional<double> Sensor::getMinFailureThreshold() const{
    return minFailureThreshold;
}
std::optional<double> Sensor::getMaxFailureThreshold() const{
    return maxFailureThreshold;
}
