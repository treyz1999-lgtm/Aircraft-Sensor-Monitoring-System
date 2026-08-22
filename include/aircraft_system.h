#pragma once

#include "altitude_sensor.h"
#include "pressure_sensor.h"
#include "fuel_sensor.h"
#include "temperature_sensor.h"
#include "voltage_sensor.h"

#include "sensor_monitor.h"


class AircraftSystem{
public:
    void run(); //this is the main function
    
// the system will contain the sensors and the monitor
private:
    TemperatureSensor tempSensor;
    VoltageSensor voltSensor;
    PressureSensor pressureSensor;
    FuelSensor fuelSensor;
    AltitudeSensor altSensor;

    SensorMonitor monitor;

};