cmake_minimum_required(VERSION 3.20)
project(Task0)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(task-0 main.cpp
        FileReader.cpp
        Parser.cpp
        WordCount.cpp
        WordStatistics.cpp
        CSVWriter.cpp)