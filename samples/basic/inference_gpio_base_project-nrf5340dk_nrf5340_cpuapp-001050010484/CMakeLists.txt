cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(measure_context_switch)

target_sources(app PRIVATE 
    src/main.c
    src/model.cpp
)


# Enable C++ support
set_property(SOURCE src/main.c PROPERTY LANGUAGE CXX)