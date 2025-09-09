cmake_minimum_required(VERSION 3.16)

# Statistics Module
add_library(statistics_module
    src/StatisticsModule.cpp
    src/StatisticManager.cpp
    src/Metrics.cpp
    src/Reporter.cpp
)

target_include_directories(statistics_module PUBLIC
    include
    ../../common
)