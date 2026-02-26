cmake_minimum_required(VERSION 4.0)
project(Profiler)

set(CMAKE_CXX_STANDARD 20)

add_executable(Profiler test.cpp
        memory_profiler.h
        memory_profiler.cpp
)
