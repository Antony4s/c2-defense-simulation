# C2 Defense Simulation (MVP)

A minimal Command & Control simulation written in modern C++.

## Components
- **c2**: central command server
- **simulated-unit**: remote unit simulator
- **common**: shared protocol and networking layer

## Features
- TCP communication
- Custom binary/text protocol
- Heartbeat monitoring
- CMake-based, cross-platform
- C++17

## Build
```bash
cmake -S . -B out/build
cmake --build out/build
