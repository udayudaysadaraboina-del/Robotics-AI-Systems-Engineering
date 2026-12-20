cmake_minimum_required(VERSION 3.20)
project(04_struct_packing LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Werror -O1 -g -fsanitize=address,undefined)
add_link_options(-fsanitize=address,undefined)

find_package(GTest REQUIRED)
enable_testing()

add_library(struct_packing struct_packing.cpp)
target_include_directories(struct_packing PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(inspect_packing inspect_packing.cpp)
target_link_libraries(inspect_packing PRIVATE struct_packing)

add_executable(test_struct_packing test_struct_packing.cpp)
target_link_libraries(test_struct_packing PRIVATE struct_packing GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(test_struct_packing)
