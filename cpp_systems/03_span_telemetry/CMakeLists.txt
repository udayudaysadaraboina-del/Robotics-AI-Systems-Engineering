cmake_minimum_required(VERSION 3.20)
project(03_span_telemetry LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(GTest REQUIRED)
enable_testing()

add_executable(test_span_telemetry
    span_telemetry.cpp
    test_span_telemetry.cpp
)
target_compile_options(test_span_telemetry PRIVATE
    -Wall -Wextra -Werror -O1 -g -fsanitize=address,undefined
)
target_link_options(test_span_telemetry PRIVATE -fsanitize=address,undefined)
target_link_libraries(test_span_telemetry PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(test_span_telemetry)
