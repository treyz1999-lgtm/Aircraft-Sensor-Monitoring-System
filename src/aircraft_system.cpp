#include "aircraft_system.h"

#include <chrono>
#include <iostream>
#include <thread>

void AircraftSystem::run()
{
    // Evaluate configured starting readings without generating first.
    SensorState tempState = monitor.evaluateSensor(tempSensor);
    SensorState voltState = monitor.evaluateSensor(voltSensor);
    SensorState pressureState = monitor.evaluateSensor(pressureSensor);
    SensorState altitudeState = monitor.evaluateSensor(altSensor);
    SensorState fuelState = monitor.evaluateSensor(fuelSensor);

    display.renderDisplay(tempState, voltState, pressureState, altitudeState, fuelState);

    bool anySensorFailed =
        tempState.status == SensorStatus::FAILED ||
        voltState.status == SensorStatus::FAILED ||
        pressureState.status == SensorStatus::FAILED ||
        altitudeState.status == SensorStatus::FAILED ||
        fuelState.status == SensorStatus::FAILED;

    while (!anySensorFailed) {
        // Complete all updates first.
        tempSensor.generateReading();
        voltSensor.generateReading();
        pressureSensor.generateReading();
        altSensor.generateReading();
        fuelSensor.generateReading();

        // Then evaluate all updated readings.
        tempState = monitor.evaluateSensor(tempSensor);
        voltState = monitor.evaluateSensor(voltSensor);
        pressureState = monitor.evaluateSensor(pressureSensor);
        altitudeState = monitor.evaluateSensor(altSensor);
        fuelState = monitor.evaluateSensor(fuelSensor);

        display.renderDisplay(tempState, voltState, pressureState, altitudeState, fuelState);

        anySensorFailed =
            tempState.status == SensorStatus::FAILED ||
            voltState.status == SensorStatus::FAILED ||
            pressureState.status == SensorStatus::FAILED ||
            altitudeState.status == SensorStatus::FAILED ||
            fuelState.status == SensorStatus::FAILED;

        if (!anySensorFailed) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
    }

    std::cout << "\nSIMULATION TERMINATED\n";
    display.outputEventLog(monitor.getEventLog().getEvents());
}
