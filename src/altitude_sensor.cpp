#include "altitude_sensor.h"

AltitudeSensor::AltitudeSensor()
    : Sensor("Altitude Sensor", "FT", 10000.0),
      generator(std::random_device{}()),
      deltaDistribution(-100.0, 100.0)
{
    // Upper operating limits for this simulation; low altitude is contextual.
    maxWarningThreshold = 25000.0;
    maxCriticalThreshold = 35000.0;
    maxFailureThreshold = 45000.0;
}

void AltitudeSensor::generateReading()
{
    updateReading(deltaDistribution(generator));
}
