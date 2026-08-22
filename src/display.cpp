#include "display.h"
#include<iostream>

void Display::renderDisplay(
    const SensorState& temperature,
    const SensorState& voltage,
    const SensorState& pressure,
    const SensorState& altitude,
    const SensorState& fuel
    ) const
{
    clearScreen();

    std::cout << "\t\t----Aircraft Sensor Monitor----\n";
    std::cout << temperature.sensorName << " [----- " << temperature.reading << ' ' << temperature.unit << " -----] " << statusToString(temperature.status) << '\n';
    std::cout << voltage.sensorName << " [----- " << voltage.reading << ' ' << voltage.unit << " -----] " << statusToString(voltage.status) << '\n';
    std::cout << pressure.sensorName << " [----- " << pressure.reading << ' ' << pressure.unit << " -----] " << statusToString(pressure.status) << '\n';
    std::cout << altitude.sensorName << " [----- " << altitude.reading << ' ' << altitude.unit << " -----] " << statusToString(altitude.status) << '\n';
    std::cout << fuel.sensorName << " [----- " << fuel.reading << ' ' << fuel.unit << " -----] " << statusToString(fuel.status) << '\n';
    std::cout << "\nPress Q to terminate monitoring.\n" << std::flush;
}

void Display::clearScreen() const
{
    // ANSI: clear the terminal and move the cursor to the top-left corner.
    std::cout << "\033[2J\033[H" << std::flush;
}

void Display::outputEventLog(
    const std::vector<SensorEvent>& events
) const
{
    std::cout << "\nEVENT LOG\n";
    std::cout << "----------------------------------------\n";

    for (std::size_t index = 0; index < events.size(); index++) {
        const SensorEvent& event = events[index];

        std::cout
            << event.state.sensorName << " | "
            << event.state.reading << ' '
            << event.state.unit << " | "
            << statusToString(event.state.status)
            << '\n';
    }

    std::cout << "----------------------------------------\n";
}

std::string Display::statusToString(SensorStatus status) const
{
    switch (status) {
        case SensorStatus::OK:
            return "OK";

        case SensorStatus::WARNING:
            return "WARNING";

        case SensorStatus::CRITICAL:
            return "CRITICAL";

        case SensorStatus::FAILED:
            return "FAILED";
    }

    return "UNKNOWN";
}
    
