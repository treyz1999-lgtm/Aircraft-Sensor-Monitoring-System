#include "temperature_sensor.h"

TemperatureSensor::TemperatureSensor()
    : Sensor("Temperature Sensor", "C", 10.0) // Initial reading set to 10.0 degrees Celsius, will change later
    {
        //empty for now, but if we want to do anything during initialization, we can do it here later.
    }