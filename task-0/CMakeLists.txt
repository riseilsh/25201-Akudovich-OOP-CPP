cmake_minimum_required(VERSION 3.14)
project(task-0)

set(CMAKE_CXX_STANDARD 11)

add_library(word_count_lib
        FileReader.cpp
        Parser.cpp
        WordStatistics.cpp
        CSVWriter.cpp)
target_include_directories(word_count_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(task-0 main.cpp
        Google_tests/ParserTest.cpp
        Google_tests/WordStatisticsTest.cpp
        Google_tests/FileReaderTest.cpp
        Google_tests/CSVWriterTest.cpp
        Google_tests/IntegrationTest.cpp)
target_link_libraries(task-0 word_count_lib)

add_subdirectory(Google_tests)