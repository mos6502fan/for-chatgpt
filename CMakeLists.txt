cmake_minimum_required(VERSION 3.20)
project(TinyOSLab VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(tinyos_core
    src/memory.cpp
)
target_include_directories(tinyos_core PUBLIC include)

if(MSVC)
    target_compile_options(tinyos_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(tinyos_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(tinyos src/main.cpp)
target_link_libraries(tinyos PRIVATE tinyos_core)

include(CTest)
if(BUILD_TESTING)
    add_executable(tinyos_tests tests/memory_tests.cpp)
    target_link_libraries(tinyos_tests PRIVATE tinyos_core)
    add_test(NAME memory_tests COMMAND tinyos_tests)
endif()
