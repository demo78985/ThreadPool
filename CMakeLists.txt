cmake_minimum_required(VERSION 3.16)

project(
        ThreadPool
        VERSION 1.0.0
        DESCRIPTION "Simple Thread Pool library"
        LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(
        ThreadPool
        src/ThreadPool.cpp
)

target_compile_features(
        ThreadPool PUBLIC cxx_std_20
)

target_compile_options(
        ThreadPool PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

target_include_directories(
        ThreadPool
        PUBLIC ${PROJECT_SOURCE_DIR}/include
)

add_subdirectory(examples)