cmake_minimum_required(VERSION 3.20)

project(NEURALCACHE
    VERSION 1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(neuralcache
    cpp/src/main.cpp
)

target_include_directories(neuralcache PRIVATE
    cpp/include
)
enable_testing()
add_executable(cache_tests
    cpp/tests/cache_tests.cpp
)

target_include_directories(cache_tests PRIVATE
    cpp/include
)

add_test(NAME CacheTests COMMAND cache_tests)
add_executable(cache_benchmark
    benchmarks/cache_benchmark.cpp
)

target_include_directories(cache_benchmark PRIVATE
    cpp/include
)