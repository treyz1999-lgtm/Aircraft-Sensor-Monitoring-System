#pragma once
#include "sensor.h"
#include <random>

class PressureSensor : public Sensor {
public:
    PressureSensor();
    void generateReading() override;

private:
    std::mt19937 generator;
    std::uniform_real_distribution<double> deltaDistribution;
};
