cmake_minimum_required(VERSION 3.16)
project(Platformer VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable multi-processor compilation on MSVC
if(MSVC)
    add_compile_options(/MP)
    # Enable hot reload for faster development
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        add_compile_options(/ZI)
        add_link_options(/INCREMENTAL)
    endif()
endif()

# Generate compile_commands.json
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Set output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Dependencies
include(Dependencies.cmake)


add_subdirectory(Game)

