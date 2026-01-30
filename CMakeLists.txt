cmake_minimum_required(VERSION 3.20)
project(c2DefenseSimulation LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(common)
add_subdirectory(c2)
add_subdirectory(simulated-unit)
