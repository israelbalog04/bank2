cmake_minimum_required(VERSION 3.16)

# Simulation Module
add_library(simulation_module
    src/SimulationModule.cpp
    src/TimeManager.cpp
    src/EventScheduler.cpp
    src/SimulationEngine.cpp
)

target_include_directories(simulation_module PUBLIC
    include
    ../../common
)