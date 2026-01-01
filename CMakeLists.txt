cmake_minimum_required(VERSION 3.10)
project(GameWithAI)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Create external directory if it doesn't exist
file(MAKE_DIRECTORY "${PROJECT_SOURCE_DIR}/external")

# Check if stb_image exists, if not download it
if(NOT EXISTS "${PROJECT_SOURCE_DIR}/external/stb_image.h")
    message(STATUS "Downloading stb_image...")
    file(DOWNLOAD 
        "https://raw.githubusercontent.com/nothings/stb/master/stb_image.h"
        "${PROJECT_SOURCE_DIR}/external/stb_image.h"
        SHOW_PROGRESS)
endif()

# Add include directories BEFORE finding packages
include_directories(${PROJECT_SOURCE_DIR}/include)
include_directories(${PROJECT_SOURCE_DIR}/external)

# Find required packages
find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(SDL2 REQUIRED)
find_package(glm REQUIRED)

# Include directories for external libraries
include_directories(${SDL2_INCLUDE_DIRS})
include_directories(${GLEW_INCLUDE_DIRS})

# Source files
set(SOURCES
    src/main.cpp
    src/Shader.cpp
    src/Camera.cpp
    src/Terrain.cpp
    src/Skybox.cpp
    src/Cube.cpp
    src/Room.cpp
    src/Game.cpp
)

# Create executable
add_executable(GameWithAI ${SOURCES})

# Link libraries
target_link_libraries(GameWithAI
    OpenGL::OpenGL
    GLEW::GLEW
    SDL2::SDL2
)

# Copy resources and shaders to build directory
add_custom_command(TARGET GameWithAI POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${PROJECT_SOURCE_DIR}/shaders
    ${CMAKE_BINARY_DIR}/shaders
    COMMENT "Copying shaders to build directory")

add_custom_command(TARGET GameWithAI POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${PROJECT_SOURCE_DIR}/resources
    ${CMAKE_BINARY_DIR}/resources
    COMMENT "Copying resources to build directory")

# Set working directory for Visual Studio
set_property(TARGET GameWithAI PROPERTY VS_DEBUGGER_WORKING_DIRECTORY ${CMAKE_BINARY_DIR})

message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "SDL2 path: ${SDL2_LIBRARIES}")
message(STATUS "GLEW path: ${GLEW_LIBRARIES}")
