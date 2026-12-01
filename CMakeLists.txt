cmake_minimum_required(VERSION 3.10.0)
project(aoc-2026 VERSION 0.1.0 LANGUAGES C CXX)

add_executable(aoc-2026 main.cpp)

set(destination "${CMAKE_CURRENT_BINARY_DIR}/res")
add_custom_command(
    TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E create_symlink ${CMAKE_SOURCE_DIR}/res ${destination}
    # DEPENDS ${destination}
)

include(CTest)
enable_testing()
