include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/release-1.12.1.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(Google_Tests_run
        ParserTest.cpp
        WordStatisticsTest.cpp
        FileReaderTest.cpp
        CSVWriterTest.cpp
        IntegrationTest.cpp)

target_link_libraries(Google_Tests_run word_count_lib gtest_main)