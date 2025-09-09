cmake_minimum_required(VERSION 3.16)
project(BankSimulation)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include common headers
include_directories(common)

# Add subdirectories for each module
add_subdirectory(module/banking)
add_subdirectory(module/client)
add_subdirectory(module/simulation)  
add_subdirectory(module/statistics)

# Main executable that combines all modules
add_executable(bank_simulation
    main.cpp
)

# Link all modules to main executable
target_link_libraries(bank_simulation
    banking_module
    client_module  
    simulation_module
    statistics_module
)

# Include directories for main
target_include_directories(bank_simulation PRIVATE
    common
    module/banking/include
    module/client/include
    module/simulation/include
    module/statistics/include
)