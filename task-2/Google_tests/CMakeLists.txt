include(FetchContent)
FetchContent_Declare(googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(life_tests tests.cpp)
target_link_libraries(life_tests life_lib gtest_main)
add_test(NAME life_tests COMMAND life_tests)
