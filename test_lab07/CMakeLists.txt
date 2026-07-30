cmake_minimum_required(VERSION 4.1)
project(test_lab07)

set(CMAKE_CXX_STANDARD 14)

add_executable(test_lab07
        main.cpp
        Library/Utils.hpp
        Library/Functions.hpp
        Library/Functions.cpp)
