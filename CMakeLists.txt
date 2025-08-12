# =============================================================================
# ROOT CMakeLists.txt (database-from-scratch/CMakeLists.txt)
# =============================================================================

cmake_minimum_required(VERSION 3.16)
project(DatabaseFromScratch 
    VERSION 0.1.0
    DESCRIPTION "A database built from scratch for learning"
    LANGUAGES CXX
)

# =============================================================================
# PROJECT SETTINGS
# =============================================================================

# C++ Standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build type default
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# =============================================================================
# COMPILER FLAGS
# =============================================================================

# Common flags
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0 -DDEBUG")
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")

# Platform-specific flags
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(
        -Wall                   # Enable most warnings
        -Wextra                 # Enable extra warnings
        -Wpedantic              # Enable pedantic warnings
        -Werror                 # Treat warnings as errors
        -Wno-unused-parameter   # Disable unused parameter warnings (common in interfaces)
    )
    
    # Debug flags
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        add_compile_options(-fsanitize=address -fsanitize=undefined)
        add_link_options(-fsanitize=address -fsanitize=undefined)
    endif()
    
elseif(CMAKE_CXX_COMPILER_ID MATCHES "MSVC")
    add_compile_options(
        /W4                     # Enable most warnings
        /WX                     # Treat warnings as errors
        /permissive-            # Enable conformance mode
    )
endif()

# =============================================================================
# INCLUDE DIRECTORIES
# =============================================================================

# Make include directory available to all targets
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# =============================================================================
# MAIN LIBRARY - All core database functionality
# =============================================================================

set(DATABASE_SOURCES
    # Common utilities
    src/common/types.cpp
    src/common/status.cpp
    
    # Storage layer
    src/storage/file_manager.cpp
    src/storage/page.cpp
    src/storage/storage_engine.cpp
    
    # Main database interface
    src/database.cpp
)

set(DATABASE_HEADERS
    # Common utilities
    include/database/common/types.h
    include/database/common/status.h
    
    # Storage layer
    include/database/storage/file_manager.h
    include/database/storage/page.h
    include/database/storage/storage_engine.h
    
    # Main database interface
    include/database/database.h
)

# Create the main library
add_library(database_lib STATIC ${DATABASE_SOURCES} ${DATABASE_HEADERS})

# Library properties
set_target_properties(database_lib PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    VERSION ${PROJECT_VERSION}
    OUTPUT_NAME "database"
)

# Include directories for the library
target_include_directories(database_lib 
    PUBLIC 
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# =============================================================================
# MAIN EXECUTABLE - CLI Interface
# =============================================================================

add_executable(database src/main.cpp)

# Link with the library
target_link_libraries(database 
    PRIVATE database_lib
)

# Set executable properties
set_target_properties(database PROPERTIES
    OUTPUT_NAME "database"
    CXX_STANDARD 17
)

# =============================================================================
# TESTING SETUP
# =============================================================================

# Enable testing
enable_testing()

# Find Google Test
find_package(GTest QUIET)

if(GTest_FOUND OR GTEST_FOUND)
    message(STATUS "Google Test found - enabling tests")
    
    # Test sources
    set(TEST_SOURCES
        tests/test_main.cpp
        tests/test_file_manager.cpp
        tests/test_page.cpp
        tests/test_storage_engine.cpp
        tests/test_integration.cpp
    )
    
    # Create test executable
    add_executable(database_tests ${TEST_SOURCES})
    
    # Link with Google Test and our library
    if(TARGET GTest::gtest AND TARGET GTest::gtest_main)
        # Modern CMake
        target_link_libraries(database_tests 
            PRIVATE 
                database_lib
                GTest::gtest 
                GTest::gtest_main
        )
    else()
        # Legacy CMake
        target_link_libraries(database_tests 
            PRIVATE 
                database_lib
                ${GTEST_LIBRARIES}
        )
        target_include_directories(database_tests PRIVATE ${GTEST_INCLUDE_DIRS})
    endif()
    
    # Add test to CTest
    add_test(NAME DatabaseTests COMMAND database_tests)
    
    # Individual test discovery (optional - for better IDE integration)
    if(COMMAND gtest_discover_tests)
        gtest_discover_tests(database_tests)
    endif()
    
else()
    message(WARNING "Google Test not found - tests disabled")
    message(STATUS "To install Google Test on Ubuntu: sudo apt-get install libgtest-dev")
    message(STATUS "To install Google Test on macOS: brew install googletest")
endif()

# =============================================================================
# OPTIONAL FEATURES
# =============================================================================

# Examples
option(BUILD_EXAMPLES "Build example programs" ON)
if(BUILD_EXAMPLES)
    add_executable(basic_usage examples/basic_usage.cpp)
    target_link_libraries(basic_usage PRIVATE database_lib)
endif()

# Benchmarks (if you add them later)
option(BUILD_BENCHMARKS "Build benchmark programs" OFF)
if(BUILD_BENCHMARKS)
    message(STATUS "Benchmarks enabled")
    # Will add benchmark targets here in later phases
endif()

# =============================================================================
# INSTALLATION (Optional - useful for packaging)
# =============================================================================

# Install targets
install(TARGETS database database_lib
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)

# Install headers
install(DIRECTORY include/
    DESTINATION include
    FILES_MATCHING PATTERN "*.h"
)

# =============================================================================
# PACKAGING (Optional - for creating distributable packages)
# =============================================================================

set(CPACK_PACKAGE_NAME "DatabaseFromScratch")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_DESCRIPTION ${PROJECT_DESCRIPTION})
set(CPACK_PACKAGE_CONTACT "your-email@example.com")

include(CPack)

# =============================================================================
# CUSTOM TARGETS (Utilities)
# =============================================================================

# Format code (if clang-format is available)
find_program(CLANG_FORMAT clang-format)
if(CLANG_FORMAT)
    add_custom_target(format
        COMMAND ${CLANG_FORMAT} -i -style=Google
            ${DATABASE_SOURCES} ${DATABASE_HEADERS}
            src/main.cpp tests/*.cpp examples/*.cpp
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        COMMENT "Formatting code with clang-format"
    )
endif()

# Clean build artifacts
add_custom_target(clean-all
    COMMAND ${CMAKE_COMMAND} -E rm -rf ${CMAKE_BINARY_DIR}
    COMMENT "Cleaning all build artifacts"
)

# =============================================================================
# DEVELOPMENT INFORMATION
# =============================================================================

# Print configuration summary
message(STATUS "=== Build Configuration ===")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "Build examples: ${BUILD_EXAMPLES}")
message(STATUS "Build benchmarks: ${BUILD_BENCHMARKS}")
if(GTest_FOUND OR GTEST_FOUND)
    message(STATUS "Tests: Enabled")
else()
    message(STATUS "Tests: Disabled (Google Test not found)")
endif()
message(STATUS "==========================")