cmake_minimum_required(VERSION 3.14)
project(BitArray CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_COVERAGE   "Собрать с измерением покрытия кода (gcov)" OFF)
option(ENABLE_SANITIZERS "Собрать с AddressSanitizer и UBSan"        OFF)

add_library(bitarray_lib BitArray.cpp BitArray.h)
target_include_directories(bitarray_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_options(bitarray_lib PRIVATE -Wall -Wextra -Wpedantic)

add_executable(bitarray main.cpp)
target_link_libraries(bitarray PRIVATE bitarray_lib)

if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/release-1.12.1.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(bitarray_tests tests.cpp)
target_link_libraries(bitarray_tests PRIVATE bitarray_lib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(bitarray_tests)

if(ENABLE_COVERAGE)
    foreach(t bitarray_lib bitarray_tests)
        target_compile_options(${t} PRIVATE --coverage -O0 -g)
        target_link_options(${t} PRIVATE --coverage)
    endforeach()
endif()

if(ENABLE_SANITIZERS)
    foreach(t bitarray_lib bitarray_tests bitarray)
        target_compile_options(${t} PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
        target_link_options(${t} PRIVATE -fsanitize=address,undefined)
    endforeach()
endif()