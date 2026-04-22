cmake_minimum_required(VERSION 3.10)

project(MemoryRiver LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS -Wall -Wextra -O2")

# Create an executable named "code"
add_executable(code main.cpp MemoryRiver.hpp)

# Set C++14 standard
set_property(TARGET code PROPERTY CXX_STANDARD 14)
set_property(TARGET code PROPERTY CXX_STANDARD_REQUIRED ON)