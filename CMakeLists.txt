cmake_minimum_required(VERSION 4.0)
project(addRandom_PC_Simulation C)

set(CMAKE_C_STANDARD 11)

add_executable(addRandom_PC_Simulation main.c
        tool.h
        basic_graphics_driver.h
        game.h)
