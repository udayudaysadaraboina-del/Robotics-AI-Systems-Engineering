cmake_minimum_required(VERSION 3.20)
project(02_vector_memory LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(GTest REQUIRED)
enable_testing()

# 1. Unit tests with strict warnings + AddressSanitizer + UBSan
add_executable(test_vector_memory
    vector_memory.cpp
    test_vector_memory.cpp
)
target_compile_options(test_vector_memory PRIVATE
    -Wall -Wextra -Werror -O1 -g -fsanitize=address,undefined
)
target_link_options(test_vector_memory PRIVATE -fsanitize=address,undefined)
target_link_libraries(test_vector_memory PRIVATE GTest::gtest_main)

# 2. Benchmark binary with -O2 optimization and NO sanitizer overhead
add_executable(benchmark_vector
    vector_memory.cpp
    benchmark_vector.cpp
)
target_compile_options(benchmark_vector PRIVATE -Wall -Wextra -Werror -O2)

include(GoogleTest)
gtest_discover_tests(test_vector_memory)
