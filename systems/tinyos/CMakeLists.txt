project(TinyOSLab VERSION 0.1.0 LANGUAGES CXX)

add_library(tinyos_core src/memory.cpp)
target_include_directories(tinyos_core PUBLIC include)

if(MSVC)
  target_compile_options(tinyos_core PRIVATE /W4 /permissive-)
else()
  target_compile_options(tinyos_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(tinyos src/main.cpp)
target_link_libraries(tinyos PRIVATE tinyos_core)

if(BUILD_TESTING)
  add_executable(tinyos_tests tests/memory_tests.cpp)
  target_link_libraries(tinyos_tests PRIVATE tinyos_core)
  add_test(NAME memory_tests COMMAND tinyos_tests)
endif()
