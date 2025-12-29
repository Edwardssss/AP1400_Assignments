cmake_minimum_required(VERSION 3.13)
project(AP)

set(CMAKE_CXX_STANDARD 20)

find_package(GTest REQUIRED)

include_directories(include/)

add_executable(HW3
        src/main.cpp
        src/bst.cpp
        src/unit_test.cpp
)
target_link_libraries(HW3
        GTest::GTest
        GTest::Main
)