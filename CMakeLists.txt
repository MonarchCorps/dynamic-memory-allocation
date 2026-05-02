cmake_minimum_required(VERSION 4.2)
project(dynamic_array C)

set(CMAKE_C_STANDARD 99)

add_executable(dynamic_array main.c
        dynarray.h
        dynarray.c)
