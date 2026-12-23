cmake_minimum_required(VERSION 3.14)
project(task-0)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(word_count_lib
        FileReader.cpp
        Parser.cpp
        WordStatistics.cpp
        CSVWriter.cpp)
target_include_directories(word_count_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(task-0 main.cpp)
target_link_libraries(task-0 PRIVATE word_count_lib)

enable_testing()
add_subdirectory(Google_tests)
