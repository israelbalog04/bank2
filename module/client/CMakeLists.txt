cmake_minimum_required(VERSION 3.16)

# Client Module
add_library(client_module
    src/ClientModule.cpp
    src/AbstractClient.cpp
    src/Client.cpp
    src/VIPClient.cpp
    src/AbstractOperation.cpp
    src/Operations.cpp
)

target_include_directories(client_module PUBLIC
    include
    ../../common
)