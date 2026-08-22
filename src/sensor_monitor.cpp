#include "sensor_monitor.h"

SensorState SensorMonitor::evaluateSensor(const Sensor& sensor)
{
    const double reading = sensor.getReading();

    const auto minFailure = sensor.getMinFailureThreshold();
    const auto maxFailure = sensor.getMaxFailureThreshold();
    const auto minCritical = sensor.getMinCriticalThreshold();
    const auto maxCritical = sensor.getMaxCriticalThreshold();
    const auto minWarning = sensor.getMinWarningThreshold();
    const auto maxWarning = sensor.getMaxWarningThreshold();

    const bool outsideFailureBounds =
        (minFailure.has_value() && reading <= minFailure.value()) ||
        (maxFailure.has_value() && reading >= maxFailure.value());

    const bool outsideCriticalBounds =
        (minCritical.has_value() && reading <= minCritical.value()) ||
        (maxCritical.has_value() && reading >= maxCritical.value());

    const bool outsideWarningBounds =
        (minWarning.has_value() && reading <= minWarning.value()) ||
        (maxWarning.has_value() && reading >= maxWarning.value());

    SensorStatus status;

    if (outsideFailureBounds) {
        status = SensorStatus::FAILED;
    } else if (outsideCriticalBounds) {
        status = SensorStatus::CRITICAL;
    } else if (outsideWarningBounds) {
        status = SensorStatus::WARNING;
    } else {
        status = SensorStatus::OK;
    }

    SensorState state{
        sensor.getName(),
        sensor.getUnit(),
        reading,
        status
    };

    const auto previous = previousStatuses.find(state.sensorName);
    const bool firstEvaluation = previous == previousStatuses.end();
    const bool statusChanged =
        !firstEvaluation && previous->second != state.status;

    if (firstEvaluation || statusChanged) {
        eventLog.addEvent(state);
    }

    previousStatuses[state.sensorName] = state.status;

    return state;
}

const EventLog& SensorMonitor::getEventLog() const
{
    return eventLog;
}
