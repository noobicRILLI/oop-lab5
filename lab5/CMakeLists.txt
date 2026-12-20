# ============================================================================
#  Лабораторная работа № 5. «Жизненный цикл объектов C++ и Виртуальность»
#  Консольное приложение (Visual Studio / CMake): пять независимых программ,
#  каждая со своей функцией main().
# ============================================================================
cmake_minimum_required(VERSION 3.16)
project(oop_lab5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Пять последовательных программ-заданий лабораторной работы.
foreach(task task1 task2 task3 task4 task5)
    add_executable(${task} ${task}.cpp)
    if(MSVC)
        # Исходники в UTF-8: корректная кириллица в строковых литералах.
        target_compile_options(${task} PRIVATE /utf-8)
    endif()
endforeach()
