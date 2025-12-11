cmake_minimum_required(VERSION 3.28)

project(CrossPlatformApp 
    VERSION 1.0.0 
    LANGUAGES C CXX 
    DESCRIPTION "C++20 cross-platform application"
)

# ============================================================================
# C++ Standard and Compiler Settings
# ============================================================================

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Default to Release build if not specified
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# ============================================================================
# Compiler-Specific Flags (Clang/GNU)
# ============================================================================

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    # Clang flags
    add_compile_options(
        -Wall
        -Wextra
        -Wpedantic
        -Wshadow
        -Wconversion
        -Wsign-conversion
        -Wnull-dereference
        -Wdouble-promotion
        -Wformat=2
        -fdiagnostics-color=always
    )
    
    # Clang-specific C++ flags
    add_compile_options(
        -fno-omit-frame-pointer
    )
    
    # Debug-specific flags
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        add_compile_options(-O0 -g3 -DDEBUG_BUILD)
    endif()
    
    # Release-specific flags
    if(CMAKE_BUILD_TYPE STREQUAL "Release")
        add_compile_options(-O3 -DNDEBUG)
        add_link_options(-s)  # Strip binaries
    endif()

elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU")
    # GCC/ARM flags
    add_compile_options(
        -Wall
        -Wextra
        -Wpedantic
        -Wshadow
        -Wconversion
        -Wsign-conversion
        -Wnull-dereference
        -Wdouble-promotion
        -Wformat=2
        -fdiagnostics-color=always
    )
    
    # Debug-specific flags
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        add_compile_options(-O0 -g3 -DDEBUG_BUILD)
    endif()
    
    # Release-specific flags
    if(CMAKE_BUILD_TYPE STREQUAL "Release")
        add_compile_options(-O3 -DNDEBUG)
        add_link_options(-s)  # Strip binaries
    endif()

endif()

# ============================================================================
# Windows-Specific Configuration
# ============================================================================

if(WIN32 OR CMAKE_SYSTEM_NAME STREQUAL "Windows")
    # Windows console subsystem
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -Wl,--subsystem,console")
    
    # Static linking for MSVCRT on Windows
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        add_compile_options(-fms-runtime-lib=static)
    endif()
endif()

# ============================================================================
# Main Executable
# ============================================================================

# Source files
set(SOURCES
    src/main.cpp
)

# Create executable
add_executable(app ${SOURCES})

# Set output directory for binaries
set_target_properties(app PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

# ============================================================================
# Cross-Compilation Information
# ============================================================================

message(STATUS "======================================================")
message(STATUS "Build Configuration")
message(STATUS "======================================================")
message(STATUS "Build Type:           ${CMAKE_BUILD_TYPE}")
message(STATUS "System:               ${CMAKE_SYSTEM_NAME}")
message(STATUS "Processor:            ${CMAKE_SYSTEM_PROCESSOR}")
message(STATUS "C++ Compiler:         ${CMAKE_CXX_COMPILER}")
message(STATUS "C++ Compiler ID:      ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "C++ Compiler Version: ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "C++ Standard:         ${CMAKE_CXX_STANDARD}")
message(STATUS "======================================================")
