#include "fuel_sensor.h"

FuelSensor::FuelSensor()
    : Sensor("Fuel Level Sensor", "%", 100.0),
      generator(std::random_device{}()),
      deltaDistribution(-1.0, -0.1)
{
    // Fuel has only lower thresholds because consumption trends downward.
    minWarningThreshold = 30.0;
    minCriticalThreshold = 15.0;
    minFailureThreshold = 5.0;
}

void FuelSensor::generateReading()
{
    updateReading(deltaDistribution(generator));
}
