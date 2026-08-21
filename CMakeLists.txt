cmake_minimum_required(VERSION 3.20)

project(AircraftSensorMonitor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(aircraft_monitor
    src/main.cpp
    src/sensor.cpp
    src/temperature_sensor.cpp
)

target_include_directories(aircraft_monitor PRIVATE include)