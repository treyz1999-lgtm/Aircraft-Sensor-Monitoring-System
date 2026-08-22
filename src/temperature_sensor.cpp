#include "temperature_sensor.h"

TemperatureSensor::TemperatureSensor()
    : Sensor("Temperature Sensor", "C", 90.0),
      generator(std::random_device{}()),
      deltaDistribution(-2.0, 2.0)
{
    // Simulation parameters, not aircraft engineering specifications.
    minWarningThreshold = 60.0;
    maxWarningThreshold = 110.0;
    minCriticalThreshold = 40.0;
    maxCriticalThreshold = 125.0;
    minFailureThreshold = 20.0;
    maxFailureThreshold = 140.0;
}

void TemperatureSensor::generateReading()
{
    updateReading(deltaDistribution(generator));
}
