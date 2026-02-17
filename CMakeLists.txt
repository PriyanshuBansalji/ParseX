cmake_minimum_required(VERSION 3.10)
project(Edulang)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source files
set(SOURCES
    src/main.cpp
    src/lexer.cpp
    src/parser.cpp
    src/ast.cpp
    src/symbol_table.cpp
    src/semantic_analyzer.cpp
    src/code_generator.cpp
)

# Create executable
add_executable(edulang ${SOURCES})

# Include directories
target_include_directories(edulang PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

# Compiler flags
if(MSVC)
    target_compile_options(edulang PRIVATE /W4)
else()
    target_compile_options(edulang PRIVATE -Wall -Wextra -pedantic)
endif()

# Output directory
set_target_properties(edulang PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
