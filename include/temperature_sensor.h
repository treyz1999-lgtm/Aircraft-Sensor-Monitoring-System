#pragma once
#include "sensor.h"
#include <random>

class TemperatureSensor : public Sensor {
public:
    TemperatureSensor();
    void generateReading() override;

private:
    std::mt19937 generator;
    std::uniform_real_distribution<double> deltaDistribution;
};
