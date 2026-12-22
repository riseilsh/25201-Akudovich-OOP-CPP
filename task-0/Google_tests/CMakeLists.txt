include(FetchContent)

FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/release-1.12.1.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(unit_tests
        ParserTest.cpp
        WordStatisticsTest.cpp
        FileReaderTest.cpp
        CSVWriterTest.cpp
        IntegrationTest.cpp)
target_link_libraries(unit_tests PRIVATE word_count_lib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(unit_tests)