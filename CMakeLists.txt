cmake_minimum_required(VERSION 3.16)
project(Expected_Zadania LANGUAGES CXX)

foreach(n RANGE 1 5)
    add_subdirectory(zadanie_${n})
endforeach()
