cmake_minimum_required(VERSION 3.13.1)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(edgevolution_tflite_micro)

file(GLOB app_sources src/*)
target_sources(app PRIVATE ${app_sources})
