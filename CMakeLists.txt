cmake_minimum_required(VERSION 3.28)
project(AoC2026 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

set(AOC_WARNINGS 
  -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wno-sign-conversion
)

add_library(aoc_common STATIC common/src/utils.cpp)
target_include_directories(aoc_common PUBLIC common/include)
target_compile_options(aoc_common PRIVATE ${AOC_WARNINGS})
target_compile_definitions(aoc_common 
  PUBLIC 
  AOC_INPUT_DIR="${CMAKE_SOURCE_DIR}/inputs")

file(GLOB DAY_DIRS CONFIGURE_DEPENDS 
  LIST_DIRECTORIES true ${CMAKE_SOURCE_DIR}/days/day*)
foreach(DAY_DIR ${DAY_DIRS})
    if(IS_DIRECTORY ${DAY_DIR})
        get_filename_component(DAY ${DAY_DIR} NAME)
        file(GLOB DAY_SOURCES CONFIGURE_DEPENDS ${DAY_DIR}/*.cpp)
        add_executable(${DAY} ${DAY_SOURCES})
        target_link_libraries(${DAY} PRIVATE aoc_common)
        target_compile_options(${DAY} PRIVATE ${AOC_WARNINGS})
        target_compile_definitions(${DAY} PRIVATE AOC_DAY="${DAY}")
    endif()
endforeach()
