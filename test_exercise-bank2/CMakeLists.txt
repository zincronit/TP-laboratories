cmake_minimum_required(VERSION 4.2)
project(test_exercise_bank2)

set(CMAKE_CXX_STANDARD 14)

add_executable(test_exercise_bank2
        main.cpp
        Library/Functions.cpp
        Library/Functions.hpp
        Library/Utils.hpp
        Library/Structs/Account.hpp
        Library/Structs/Customer.hpp
        Library/Structs/Node.hpp
        Library/Structs/List.hpp)
