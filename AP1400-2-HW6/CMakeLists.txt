cmake_minimum_required(VERSION 3.13)
project(AP)

set(CMAKE_CXX_STANDARD 20)

find_package(GTest REQUIRED)

include_directories(include/)

add_executable(HW6
        src/main.cpp
        src/unit_test.cpp
)
target_link_libraries(HW6
        GTest::GTest
        GTest::Main
)

configure_file(${CMAKE_SOURCE_DIR}/AP1400-2-HW6/resources/flights.txt ${CMAKE_CURRENT_BINARY_DIR}/flights.txt COPYONLY)
configure_file(${CMAKE_SOURCE_DIR}/AP1400-2-HW6/resources/lung_cancer.csv ${CMAKE_CURRENT_BINARY_DIR}/lung_cancer.csv COPYONLY)