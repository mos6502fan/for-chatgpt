cmake_minimum_required(VERSION 3.20)
project(brainfuck VERSION 1.0.0 LANGUAGES CXX)

add_executable(brainfuck src/main.cpp)
target_compile_features(brainfuck PRIVATE cxx_std_20)

if(MSVC)
    target_compile_options(brainfuck PRIVATE /W4 /permissive-)
else()
    target_compile_options(brainfuck PRIVATE -Wall -Wextra -Wpedantic)
endif()
