# Aircraft Sensor Monitoring System

A C++20 terminal application that simulates and monitors five aircraft-style sensors. The dashboard updates once per second, classifies each reading as `OK`, `WARNING`, `CRITICAL`, or `FAILED`, and records only meaningful status transitions in a chronological event log.

The simulation stops when a sensor reaches `FAILED` or when the user presses `Q`.

> The starting values, thresholds, and random update ranges are simulation parameters. They are not authoritative specifications for any real aircraft.

## Demo

![Aircraft sensor monitor running](img/sensor.gif)

## Final event log

![Final dashboard and status-transition event log](img/event-log.png)

## Features

- Five simulated sensors: temperature, voltage, hydraulic pressure, altitude, and fuel level
- Sensor-specific starting values, thresholds, and random reading changes
- Four monitoring states: `OK`, `WARNING`, `CRITICAL`, and `FAILED`
- Live terminal dashboard refreshed once per second
- Nonblocking `Q` input without requiring Enter
- Automatic shutdown when any sensor fails
- Chronological logging of initial states and status transitions
- Object-oriented design with inheritance and separated responsibilities

## Architecture

- `Sensor` defines the common sensor interface and shared reading/threshold data.
- Concrete sensor classes generate changes appropriate to their measurement.
- `SensorMonitor` evaluates readings and detects status transitions.
- `EventLog` stores timestamped, structured sensor events.
- `Display` renders the dashboard and final event history.
- `InputHandler` isolates macOS terminal input handling.
- `AircraftSystem` owns the components and orchestrates the simulation loop.

## Requirements

- macOS
- A C++20-compatible compiler such as Apple Clang
- CMake 3.20 or newer

The current input implementation uses the POSIX `termios` API and is therefore intended for macOS or another compatible Unix-like terminal.

## Build

From the repository root:

```bash
cmake -S . -B build
cmake --build build
```

If CMake was installed as a macOS application and is not on your shell's `PATH`, configure with:

```bash
/Applications/CMake.app/Contents/bin/cmake -S . -B build
/Applications/CMake.app/Contents/bin/cmake --build build
```

## Run

```bash
./build/aircraft_monitor
```

Run the application in an interactive terminal so that screen refresh and immediate keyboard input work correctly. Press `Q` to terminate the simulation.

## Project structure

```text
.
├── CMakeLists.txt
├── README.md
├── img/
├── include/
└── src/
```

## C++ concepts demonstrated

- Classes, structs, and scoped enums
- Public inheritance and virtual functions
- Header/source separation
- References and const correctness
- `std::optional`, `std::vector`, and `std::unordered_map`
- Random-number generation
- `std::chrono` timestamps
- Terminal I/O and RAII-based terminal restoration
- CMake-based multi-file builds
