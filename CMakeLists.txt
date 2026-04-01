cmake_minimum_required(VERSION 3.10)
project(IrelandRailSpectralAnalysis)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set compiler flags
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Main executable
add_executable(rail_analysis
    src/Matrix.cpp
    src/RailNetwork.cpp
    src/Analysis.cpp
    src/IO.cpp
    src/Outputs.cpp
    src/main.cpp
)

# Test executable
add_executable(test_matrix
    tests/test_matrix.cpp
    src/Matrix.cpp
)

# Output directories
set_target_properties(rail_analysis PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

set_target_properties(test_matrix PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# Add test
enable_testing()
add_test(NAME MatrixTests COMMAND test_matrix)
