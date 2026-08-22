#include <iostream>
#include "altitude_sensor.h"
#include "fuel_sensor.h"
#include "pressure_sensor.h"
#include "temperature_sensor.h"
#include "voltage_sensor.h"

int main(){
    TemperatureSensor tempSensor;
    std::cout<< "Sensor Name: " << tempSensor.getName()<< std::endl;
    std::cout<< "Current Reading: "<< tempSensor.getReading()<<" "<<tempSensor.getUnit()<< std::endl;

    tempSensor.generateReading();
    std::cout<< "Updated Reading: "<< tempSensor.getReading()<<" "<<tempSensor.getUnit()<< std::endl;

    VoltageSensor voltSensor;
    std::cout<< "Current Reading: "<< voltSensor.getReading()<<" "<<voltSensor.getUnit()<< std::endl;

    PressureSensor pressureSensor;
    AltitudeSensor altitudeSensor;
    FuelSensor fuelSensor;

    pressureSensor.generateReading();
    altitudeSensor.generateReading();
    fuelSensor.generateReading();

    std::cout << "Fuel Reading: " << fuelSensor.getReading()
              << " " << fuelSensor.getUnit() << '\n';

    return 0;
}
