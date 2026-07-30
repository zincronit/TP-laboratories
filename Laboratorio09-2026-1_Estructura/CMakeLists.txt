cmake_minimum_required(VERSION 4.1)
project(Laboratorio09_2026_1_Estructura)

set(CMAKE_CXX_STANDARD 14)

add_executable(Laboratorio09_2026_1_Estructura
        main.cpp
        Bibliotecas/Utils.hpp
        Bibliotecas/Functions.hpp
        Bibliotecas/Functions.cpp
        Bibliotecas/Structs/Medico.hpp
        Bibliotecas/Structs/Fecha.hpp
        Bibliotecas/Structs/Hora.hpp
        Bibliotecas/Structs/Codigo.hpp
        Bibliotecas/Structs/Atencion.hpp)
