cmake_minimum_required(VERSION 3.20)
project(hexview VERSION 1.0.0 LANGUAGES CXX)

add_executable(hexview src/main.cpp)
target_compile_features(hexview PRIVATE cxx_std_20)

if(MSVC)
    target_compile_options(hexview PRIVATE /W4 /permissive-)
else()
    target_compile_options(hexview PRIVATE -Wall -Wextra -Wpedantic)
endif()
