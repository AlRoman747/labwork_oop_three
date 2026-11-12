cmake_minimum_required(VERSION 3.20)
project(lab_03 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Библиотека с классами лабы
add_library(lab_03_lib
    temperature.cpp
    temperature_set.cpp
)
target_include_directories(lab_03_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
if(MSVC)
    target_compile_options(lab_03_lib PUBLIC /W4)
else()
    target_compile_options(lab_03_lib PUBLIC -Wall -Wextra -Wpedantic)
endif()

# Основная программа
add_executable(lab_03 main.cpp)
target_link_libraries(lab_03 PRIVATE lab_03_lib)

# Google Test: сначала ищем установленный, иначе скачиваем
find_package(GTest QUIET)
if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    )
    # для Windows: не подменять рантайм компилятора
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
endif()

enable_testing()
add_executable(lab_03_tests tests.cpp)
target_link_libraries(lab_03_tests PRIVATE lab_03_lib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(lab_03_tests)
