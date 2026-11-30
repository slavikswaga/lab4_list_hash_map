cmake_minimum_required(VERSION 3.10.0)
project(lab4_list VERSION 0.1.0 LANGUAGES C CXX)


include_directories(${CMAKE_SOURCE_DIR})

add_executable(lab4_list main.cpp
    list.hpp)

