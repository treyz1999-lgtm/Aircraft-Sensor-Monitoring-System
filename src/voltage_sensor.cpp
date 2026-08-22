#include "voltage_sensor.h"

VoltageSensor::VoltageSensor()
    : Sensor("Voltage Sensor", "V", 28.0),
      generator(std::random_device{}()),
      deltaDistribution(-0.25, 0.25)
{
    // Simulation parameters for a nominal 28 V electrical system.
    minWarningThreshold = 24.0;
    maxWarningThreshold = 30.0;
    minCriticalThreshold = 22.0;
    maxCriticalThreshold = 32.0;
    minFailureThreshold = 20.0;
    maxFailureThreshold = 34.0;
}

void VoltageSensor::generateReading()
{
    updateReading(deltaDistribution(generator));
}
