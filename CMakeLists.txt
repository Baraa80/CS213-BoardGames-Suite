cmake_minimum_required(VERSION 4.1)
project(CS213_BoardGames_Suite)

set(CMAKE_CXX_STANDARD 17)

add_executable(CS213_BoardGames_Suite 
        main.cpp
        XO_Game.cpp
        Numerical_Game.cpp
        SUS_Game.cpp
        Infinity_Game.cpp
        Memory_Game.cpp
        Misere_Game.cpp 
        Diamond_Game.cpp
        FourByFour_Game.cpp
        Pyramid_Game.cpp
        FourInRow_Game.cpp
        TTT5_Game.cpp
        Word_Game.cpp)
