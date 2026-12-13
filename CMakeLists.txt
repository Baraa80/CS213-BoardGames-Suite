cmake_minimum_required(VERSION 4.1)
project(CS213_BoardGames_Suite)

set(CMAKE_CXX_STANDARD 17)

add_executable(CS213_BoardGames_Suite main.cpp
        XO_Game.cpp
        XO-Windows.cpp
        Numerical_Game.cpp
        Numerical_Game.h
        Numerical_Game.h
        SUS_Game.cpp
        SUS_Game.h
        SUS_Game.h
        Infinity_Game.cpp
        Memory_Game.cpp)
