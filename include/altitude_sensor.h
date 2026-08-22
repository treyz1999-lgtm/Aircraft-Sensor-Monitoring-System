#pragma once
#include "sensor.h"
#include <random>

class AltitudeSensor : public Sensor {
public:
    AltitudeSensor();
    void generateReading() override;

private:
    std::mt19937 generator;
    std::uniform_real_distribution<double> deltaDistribution;
};
