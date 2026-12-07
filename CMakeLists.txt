cmake_minimum_required(VERSION 3.10.0)
project(aoc-2026 VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(day-one one.cpp)
add_executable(day-two two.cpp)
add_executable(day-three three.cpp)

get_property(targets DIRECTORY PROPERTY BUILDSYSTEM_TARGETS)
foreach(t ${targets})
    target_compile_definitions(${t} PRIVATE RES_DIR="${CMAKE_SOURCE_DIR}/res/")
endforeach()

include(CTest)
enable_testing()
