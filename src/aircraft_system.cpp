#include "aircraft_system.h"

#include <chrono>
#include <thread>

void AircraftSystem::run()
{
    // Evaluate configured starting readings without generating first.
    SensorState tempState = monitor.evaluateSensor(tempSensor);
    SensorState voltState = monitor.evaluateSensor(voltSensor);
    SensorState pressureState = monitor.evaluateSensor(pressureSensor);
    SensorState fuelState = monitor.evaluateSensor(fuelSensor);
    SensorState altitudeState = monitor.evaluateSensor(altSensor);

    bool anySensorFailed =
        tempState.status == SensorStatus::FAILED ||
        voltState.status == SensorStatus::FAILED ||
        pressureState.status == SensorStatus::FAILED ||
        fuelState.status == SensorStatus::FAILED ||
        altitudeState.status == SensorStatus::FAILED;

    while (!anySensorFailed) {
        // Complete all updates first.
        tempSensor.generateReading();
        voltSensor.generateReading();
        pressureSensor.generateReading();
        fuelSensor.generateReading();
        altSensor.generateReading();

        // Then evaluate all updated readings.
        tempState = monitor.evaluateSensor(tempSensor);
        voltState = monitor.evaluateSensor(voltSensor);
        pressureState = monitor.evaluateSensor(pressureSensor);
        fuelState = monitor.evaluateSensor(fuelSensor);
        altitudeState = monitor.evaluateSensor(altSensor);

        anySensorFailed =
            tempState.status == SensorStatus::FAILED ||
            voltState.status == SensorStatus::FAILED ||
            pressureState.status == SensorStatus::FAILED ||
            fuelState.status == SensorStatus::FAILED ||
            altitudeState.status == SensorStatus::FAILED;

        if (!anySensorFailed) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
    }
}