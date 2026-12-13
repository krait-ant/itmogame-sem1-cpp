cmake_minimum_required(VERSION 3.16)
project(DynamicArray LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(GTest REQUIRED)

add_executable(ArrayTests
  src/Array.cpp
  test/ArrayTests.cpp
)

target_include_directories(ArrayTests PRIVATE src)
target_link_libraries(ArrayTests PRIVATE GTest::gtest_main)
target_compile_options(ArrayTests PRIVATE
  $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic>
)

include(GoogleTest)
gtest_discover_tests(ArrayTests)
