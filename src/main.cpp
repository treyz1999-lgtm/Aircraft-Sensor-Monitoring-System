#include <iostream>
#include "temperature_sensor.h"

int main(){
    TemperatureSensor tempSensor;
    std::cout<< "Sensor Name: " << tempSensor.getName()<< std::endl;
    std::cout<< "Current Reading: "<< tempSensor.getReading()<<" "<<tempSensor.getUnit()<< std::endl;

    return 0;
}