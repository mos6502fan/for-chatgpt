cmake_minimum_required(VERSION 3.20)
project(life VERSION 1.0.0 LANGUAGES CXX)

add_executable(life src/main.cpp)
target_compile_features(life PRIVATE cxx_std_20)

if(MSVC)
    target_compile_options(life PRIVATE /W4 /permissive-)
else()
    target_compile_options(life PRIVATE -Wall -Wextra -Wpedantic)
endif()
