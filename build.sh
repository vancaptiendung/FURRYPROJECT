#!/bin/bash

# 3D Graphics Engine Build Script

set -e

echo "=================================="
echo "3D Graphics Engine - Build Script"
echo "=================================="

# Check if CMake is installed
if ! command -v cmake &> /dev/null; then
    echo "Error: CMake is not installed. Please install CMake first."
    exit 1
fi

# Create build directory if it doesn't exist
if [ ! -d "build" ]; then
    echo "Creating build directory..."
    mkdir -p build
fi

# Check if external directory exists
if [ ! -d "external" ]; then
    echo "Creating external directory..."
    mkdir -p external
fi

# Navigate to build directory
cd build

# Run CMake
echo "Running CMake configuration..."
cmake ..

# Build the project
echo "Building project..."
cmake --build . --config Release

echo ""
echo "=================================="
echo "Build complete!"
echo "=================================="
echo ""
echo "To run the application:"
echo "  cd build"
echo "  ./GameWithAI"
echo ""
echo "Make sure the following directories exist relative to the executable:"
echo "  - shaders/"
echo "  - resources/"
echo ""
