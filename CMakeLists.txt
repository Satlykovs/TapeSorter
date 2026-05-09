cmake_minimum_required(VERSION 3.25)
project(TapeSorter)

set(CMAKE_CXX_STANDARD 20)

include_directories(include)


include(FetchContent)


set(FETCHCONTENT_QUIET OFF)

FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.17.0
        GIT_PROGRESS   TRUE
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

file(GLOB_RECURSE SOURCES "src/*.cpp")
file(GLOB_RECURSE HEADERS "include/*.hpp")
file(GLOB_RECURSE TESTS "tests/*.cpp")

add_executable(TapeSorter main.cpp ${SOURCES} ${HEADERS})

add_executable(TapeTests ${TESTS} ${SOURCES})

target_link_libraries(TapeTests GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(TapeTests)