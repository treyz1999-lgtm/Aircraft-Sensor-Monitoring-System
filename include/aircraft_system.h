#pragma once

#include "temperature_sensor.h"
#include "voltage_sensor.h"
#include "pressure_sensor.h"
#include "altitude_sensor.h"
#include "fuel_sensor.h"
#include "sensor_monitor.h"
#include "display.h"
#include "input_handler.h"

class AircraftSystem {
public:
    void run();

private:
    TemperatureSensor tempSensor;
    VoltageSensor voltSensor;
    PressureSensor pressureSensor;
    AltitudeSensor altSensor;
    FuelSensor fuelSensor;

    SensorMonitor monitor;
    Display display;
    InputHandler inputHandler;
};
