cmake_minimum_required(VERSION 3.24)
project(lab_4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8)
endif()

add_executable(lab_4 src/main.cpp)
target_include_directories(lab_4 PRIVATE include)

include(CTest)
if(BUILD_TESTING)
    include(FetchContent)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    set(BUILD_GMOCK OFF CACHE BOOL "Build Google Mock")
    FetchContent_Declare(
        googletest
        URL https://codeload.github.com/google/googletest/zip/refs/tags/v1.14.0
        URL_HASH SHA256=1f357c27ca988c3f7c6b4bf68a9395005ac6761f034046e9dde0896e3aba00e4
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    FetchContent_MakeAvailable(googletest)

    add_executable(lab_4_tests tests/TDoublyQueueTests.cpp)
    target_include_directories(lab_4_tests PRIVATE include)
    target_link_libraries(lab_4_tests PRIVATE GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(lab_4_tests)
endif()
