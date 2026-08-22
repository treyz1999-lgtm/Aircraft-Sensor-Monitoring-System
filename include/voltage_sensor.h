#pragma once
#include "sensor.h"
#include <random>

class VoltageSensor : public Sensor {
public:
    VoltageSensor();
    void generateReading() override;

private:
    std::mt19937 generator;
    std::uniform_real_distribution<double> deltaDistribution;
};
