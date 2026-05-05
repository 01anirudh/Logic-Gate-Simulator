cmake_minimum_required(VERSION 3.14)
project(LogicGateSimulator VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler warnings
if (MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

include_directories(include)

add_executable(simulator
    src/main.cpp
    src/gate.cpp
    src/circuit.cpp
    src/parser.cpp
)

# Optional: enable optimisations for release builds
target_compile_options(simulator PRIVATE
    $<$<CONFIG:Release>:-O2>
)
