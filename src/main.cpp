#include <iostream>
#include "altitude_sensor.h"
#include "fuel_sensor.h"
#include "pressure_sensor.h"
#include "temperature_sensor.h"
#include "voltage_sensor.h"
#include "sensor_monitor.h"
#include <string>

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

    SensorMonitor monitor;
    tempSensor.generateReading();

    SensorState tempState = monitor.evaluateSensor(tempSensor);

    std::cout<< "Sensor's name: "<<tempState.sensorName<< "\n";
    std::cout<<"Sensor's reading: "<<tempState.reading<<" "<< tempState.unit<< "\n";

    if (tempState.status == SensorStatus::OK){
        std::cout<<"Status: OK \n";
    }
    else if (tempState.status == SensorStatus::WARNING){
        std::cout<<"Status: WARNING \n";
    }
    else if (tempState.status == SensorStatus::CRITICAL){
        std::cout<<"Status: CRITICAL \n";
    }




    return 0;
}
