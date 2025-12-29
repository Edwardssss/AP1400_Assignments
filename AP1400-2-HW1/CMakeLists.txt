cmake_minimum_required(VERSION 3.13)
project(AP)

set(CMAKE_CXX_STANDARD 14)

find_package(GTest REQUIRED)

include_directories(include/)

add_executable(HW1
        src/main.cpp
        src/hw1.cpp
        src/unit_test.cpp
)
target_link_libraries(HW1
        GTest::GTest
        GTest::Main
)

