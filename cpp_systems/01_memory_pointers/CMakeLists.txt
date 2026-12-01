cmake_minimum_required(VERSION 3.20)
project(01_memory_pointers LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Werror -O1 -g -fsanitize=address,undefined)
add_link_options(-fsanitize=address,undefined)

find_package(GTest REQUIRED)
enable_testing()

add_library(sensor_memory sensor_memory.cpp)
target_include_directories(sensor_memory PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(inspect_memory inspect_memory.cpp)
target_link_libraries(inspect_memory PRIVATE sensor_memory)

add_executable(test_sensor_memory test_sensor_memory.cpp)
target_link_libraries(test_sensor_memory PRIVATE sensor_memory GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(test_sensor_memory)
