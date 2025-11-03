cmake_minimum_required(VERSION 3.10)
project(memcpy_soa_demo LANGUAGES CXX)

# Compiler-agnostic C++20 configuration
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Compiler flags:
#   -Wall: all major warnings;
#   -Wextra: extra warnings;
#   -Wpedantic: strict ISO c++ compliance;
#   -O3: maximum optimization
add_compile_options(-Wall -Wextra -Wpedantic -O3)

add_executable(memcpy_soa_demo src/main.cpp)
#sepearte benchmarch
add_executable(benchmark benchmark/benchmark.cpp)
