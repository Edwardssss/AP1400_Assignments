cmake_minimum_required(VERSION 3.13)
project(AP)

set(CMAKE_CXX_STANDARD 20)

find_package(OpenSSL REQUIRED)
find_package(GTest REQUIRED)

include_directories(include/)

add_executable(HW2
        src/main.cpp
        src/server.cpp
        src/client.cpp
        src/crypto.cpp
        src/unit_test.cpp
)
target_link_libraries(HW2
        OpenSSL::SSL
        GTest::GTest
        GTest::Main
)