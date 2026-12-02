cmake_minimum_required(VERSION 3.15)
set(CMAKE_CXX_STANDARD 17)

project(rayban VERSION 1.0
    DESCRIPTION "C++ implementation of the Ray Tracer Challenge"
    LANGUAGES C CXX)


add_executable(${PROJECT_NAME}
    src/main.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE include)

enable_testing()

find_package(Boost 1.55 REQUIRED)

add_subdirectory(tests)
