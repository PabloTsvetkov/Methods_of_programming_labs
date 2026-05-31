cmake_minimum_required(VERSION 4.1)
project(ptech_3)

set(CMAKE_CXX_STANDARD 20)

add_executable(ptech_3 main.cpp
        generator/XorshiftRotationGenerator.cpp
        generator/MiddleSquareLCGMixGenerator.cpp
        generator/CustomMWCGenerator.cpp
        stats_util.hpp
        tests.hpp
        misc.hpp
)
