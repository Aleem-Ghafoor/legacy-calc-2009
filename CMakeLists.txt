cmake_minimum_required(VERSION 3.10)
project(LoanCalculator)

set(CMAKE_CXX_STANDARD 11)

# Find Google Test
find_package(GTest REQUIRED)

# Add your source files
add_executable(LoanTests 
    tests/LoanTest.cpp 
    Loan.cpp 
    Utils.cpp
)

# Link Google Test
target_link_libraries(LoanTests GTest::gtest GTest::gtest_main)

# Add include directories
target_include_directories(LoanTests PRIVATE 
    "C:/Users/Dubai Tech/vcpkg/installed/x64-mingw-dynamic/include"
)