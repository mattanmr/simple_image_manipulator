cmake_minimum_required(VERSION 3.15)
project(SimpleImageManipulator VERSION 1.0.0 LANGUAGES CXX)

# C++17 for std::filesystem
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# Source files
set(SOURCES
    src/main.cpp
    src/file_handler.cpp
    src/image_processor.cpp
)

# Headers
set(HEADERS
    include/image_manipulator/file_handler.hpp
    include/image_manipulator/image_processor.hpp
)

# Create executable
add_executable(simple_image_manipulator ${SOURCES} ${HEADERS})

# Include directories
target_include_directories(simple_image_manipulator PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/external
)

# Link filesystem library (needed on some compilers)
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 9.0)
    target_link_libraries(simple_image_manipulator PRIVATE stdc++fs)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 9.0)
    target_link_libraries(simple_image_manipulator PRIVATE c++fs)
endif()

# Platform-specific settings
if(WIN32)
    # Enable console colors on Windows 10+
    target_compile_definitions(simple_image_manipulator PRIVATE _WIN32_WINNT=0x0A00)
endif()

# Compiler warnings
if(MSVC)
    target_compile_options(simple_image_manipulator PRIVATE /W4 /WX-)
else()
    target_compile_options(simple_image_manipulator PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Install target
install(TARGETS simple_image_manipulator DESTINATION bin)

# Print build info
message(STATUS "Simple Image Manipulator v${PROJECT_VERSION}")
message(STATUS "C++ Standard: C++${CMAKE_CXX_STANDARD}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
