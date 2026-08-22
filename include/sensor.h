#pragma once

#include <optional>
#include <string>

class Sensor {
public:
    Sensor(
        const std::string& name,
        const std::string& unit,
        double initialReading
    );

    virtual ~Sensor() = default;
    virtual void generateReading() = 0;

    const std::string& getName() const;
    const std::string& getUnit() const;
    double getReading() const;

    std::optional<double> getMinWarningThreshold() const;
    std::optional<double> getMaxWarningThreshold() const;

    std::optional<double> getMinCriticalThreshold() const;
    std::optional<double> getMaxCriticalThreshold() const;

    std::optional<double> getMinFailureThreshold() const;
    std::optional<double> getMaxFailureThreshold() const;

    void updateReading(double delta);


protected:
    std::string name;
    std::string unit;
    double currentReading;

    std::optional<double> minWarningThreshold;
    std::optional<double> maxWarningThreshold;

    std::optional<double> minCriticalThreshold;
    std::optional<double> maxCriticalThreshold;

    std::optional<double> minFailureThreshold;
    std::optional<double> maxFailureThreshold;

};
