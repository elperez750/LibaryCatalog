cmake_minimum_required(VERSION 4.3)
project(LibaryCatalog)

set(CMAKE_CXX_STANDARD 17)

add_executable(LibaryCatalog main.cpp
        classes.h
        bookClasses.cpp
        helperFunctions.h
        helperFunctions.cpp)
