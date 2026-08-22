#include "pressure_sensor.h"

PressureSensor::PressureSensor()
    : Sensor("Hydraulic Pressure Sensor", "PSI", 3000.0),
      generator(std::random_device{}()),
      deltaDistribution(-50.0, 50.0)
{
    // Simulation parameters for a nominal high-pressure hydraulic system.
    minWarningThreshold = 2600.0;
    maxWarningThreshold = 3400.0;
    minCriticalThreshold = 2300.0;
    maxCriticalThreshold = 3700.0;
    minFailureThreshold = 2000.0;
    maxFailureThreshold = 4000.0;
}

void PressureSensor::generateReading()
{
    updateReading(deltaDistribution(generator));
}
