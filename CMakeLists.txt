cmake_minimum_required(VERSION 3.20)

project(AircraftSensorMonitor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(aircraft_monitor
    src/main.cpp
    src/sensor.cpp
    src/temperature_sensor.cpp
    src/voltage_sensor.cpp
    src/pressure_sensor.cpp
    src/altitude_sensor.cpp
    src/fuel_sensor.cpp
    src/sensor_monitor.cpp
    src/event_log.cpp
    src/aircraft_system.cpp
    src/display.cpp
    src/input_handler.cpp
)

target_include_directories(aircraft_monitor PRIVATE include)
