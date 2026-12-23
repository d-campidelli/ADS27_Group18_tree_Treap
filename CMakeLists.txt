cmake_minimum_required(VERSION 3.20)
project(Treap CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)  # -std=c++20, not gnu++20
add_compile_options(-O2 -Wall -Wextra -Werror)

# Tests: with AddressSanitizer
add_executable(treap_test tests/test.cpp src/treap.cpp)
target_include_directories(treap_test PRIVATE src)
if(MINGW)
    # g++ on Windows (MinGW) comes without the AddressSanitizer library
    message(WARNING "MinGW: tests are built WITHOUT AddressSanitizer. Use Linux or WSL to check for leaks.")
else()
    target_compile_options(treap_test PRIVATE -fsanitize=address)
    target_link_options(treap_test PRIVATE -fsanitize=address)
endif()

enable_testing()
add_test(NAME treap_test COMMAND treap_test)

# Benchmark: without it, because it would distort the timings
add_executable(treap_bench bench/bench.cpp src/treap.cpp)
target_include_directories(treap_bench PRIVATE src)