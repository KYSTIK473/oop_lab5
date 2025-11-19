cmake_minimum_required(VERSION 3.10)
project(LAB5)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(lab05_main 
    src/main.cpp 
    src/mem_res.cpp
)
target_include_directories(lab05_main PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.tar.gz
)
FetchContent_MakeAvailable(googletest)

add_executable(lab05_tests 
    tests/tests.cpp 
    src/mem_res.cpp
)
target_include_directories(lab05_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(lab05_tests gtest gtest_main)

enable_testing()
add_test(NAME lab05_tests COMMAND lab05_tests)