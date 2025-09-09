cmake_minimum_required(VERSION 3.16)

# Banking Module
add_library(banking_module
    src/BankingModule.cpp
    src/Bank.cpp
    src/Cashier.cpp
    src/Queue.cpp
)

target_include_directories(banking_module PUBLIC
    include
    ../../common
)

# Banking Module Tests
add_executable(test_banking
    test/test_banking.cpp
)

target_link_libraries(test_banking banking_module)

target_include_directories(test_banking PRIVATE
    include
    ../../common
)