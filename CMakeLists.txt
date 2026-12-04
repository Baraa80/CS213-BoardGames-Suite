cmake_minimum_required(VERSION 4.1)
project(CS213_BoardGames_Suite)

set(CMAKE_CXX_STANDARD 23)

add_executable(CS213_BoardGames_Suite main.cpp
        XO_Game.cpp
        XO-Windows.cpp
        Numerical_Game.cpp
        Numerical_Game.h
        Numerical_Game.h)
