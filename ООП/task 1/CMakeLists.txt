cmake_minimum_required(VERSION 3.24)
project(BigIntProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# The sources contain Russian comments and must be read as UTF-8 by MSVC.
if(MSVC)
    add_compile_options(/utf-8)
endif()

# Both the demo and the tests use the same implementation of BigInt.
add_library(bigint STATIC
    BigInt.h
    BigInt.cpp
    BigIntArithmetic.cpp
    BigIntMultiplication.cpp
    BigIntDivision.cpp
    BigIntComparison.cpp
    BigIntUnary.cpp
    BigIntIO.cpp
)
target_include_directories(bigint PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

add_executable(BigIntDemo main.cpp)
target_link_libraries(BigIntDemo PRIVATE bigint)

# Enables CTest and creates the BUILD_TESTING option (ON by default).
include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
