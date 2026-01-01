# Installation & Setup Guide

## Prerequisites

### Linux (Ubuntu/Debian)
```bash
sudo apt-get update
sudo apt-get install -y \
    build-essential \
    cmake \
    libsdl2-dev \
    libglew-dev \
    libglm-dev
```

### macOS
```bash
brew install sdl2 glew cmake
```

### Windows
1. Install CMake: https://cmake.org/download/
2. Install Visual Studio 2019 or newer (with C++ development tools)
3. Install vcpkg (optional, for easier dependency management):
   ```cmd
   git clone https://github.com/Microsoft/vcpkg.git
   cd vcpkg
   .\vcpkg integrate install
   .\vcpkg install sdl2:x64-windows glew:x64-windows
   ```

## Initial Setup (All Platforms)

1. **Navigate to project directory:**
   ```bash
   cd /home/yguy/Documents/gamewithAI
   ```

2. **Create and configure build directory:**
   ```bash
   mkdir -p build
   cd build
   cmake ..
   ```

3. **Build the project:**
   ```bash
   cmake --build . --config Release
   ```

4. **Run the application:**
   ```bash
   ./GameWithAI          # Linux/macOS
   # or
   GameWithAI.exe        # Windows
   ```

## Creating Test Cubemap Images

The engine needs 6 cubemap images in the `resources/` directory.

### Option 1: Using Python (Quick Test)
```python
from PIL import Image, ImageDraw

def create_colored_square(color_tuple, filename):
    """Create a simple colored square image"""
    img = Image.new('RGB', (512, 512), color_tuple)
    draw = ImageDraw.Draw(img)
    draw.rectangle([20, 20, 492, 492], outline='white', width=10)
    img.save(filename)

# Create 6 cubemap faces
faces = {
    'right.jpg': (255, 0, 0),      # Red
    'left.jpg': (0, 255, 0),       # Green
    'top.jpg': (0, 0, 255),        # Blue
    'bottom.jpg': (255, 255, 0),   # Yellow
    'front.jpg': (255, 0, 255),    # Magenta
    'back.jpg': (0, 255, 255)      # Cyan
}

import os
os.chdir('resources')
for name, color in faces.items():
    create_colored_square(color, name)
```

### Option 2: Using Real Textures
Download free cubemap textures from:
- https://learnopengl.com/data/textures/skybox/ (recommended)
- https://www.humus.name/index.php?page=Textures (high quality)
- https://sketchfab.com/ (search for skybox)

Extract and rename to match expected names.

### Option 3: Using GIMP or Photoshop
Create 6 separate 512x512 images with distinct colors or patterns, then save as:
- `right.jpg` (East face)
- `left.jpg` (West face)
- `top.jpg` (Up face)
- `bottom.jpg` (Down face)
- `front.jpg` (South face)
- `back.jpg` (North face)

## Troubleshooting Installation

### CMake Not Found
**Error:** `cmake: command not found`
- **Solution:** Install CMake via your package manager or from cmake.org

### SDL2/GLEW Not Found
**Error:** `SDL2 not found` or `GLEW not found`

**Linux:**
```bash
sudo apt-get install libsdl2-dev libglew-dev
```

**macOS:**
```bash
brew install sdl2 glew
```

**Windows (with vcpkg):**
```cmd
vcpkg install sdl2:x64-windows glew:x64-windows
cmake -DCMAKE_TOOLCHAIN_FILE=C:\path\to\vcpkg\scripts\buildsystems\vcpkg.cmake ..
```

### C++17 Not Supported
**Error:** `unrecognized command line option '-std=c++17'`
- **Solution:** Update your compiler
  - Linux: `sudo apt-get install g++-9` (or higher)
  - macOS: `brew install gcc@11`
  - Windows: Update Visual Studio

### Permission Denied on Linux
**Error:** `./GameWithAI: Permission denied`
```bash
chmod +x build/GameWithAI
./build/GameWithAI
```

## Project Structure Verification

After setup, your directory should look like this:

```
gamewithAI/
├── build/                          # Build output (created by CMake)
│   ├── GameWithAI                 # Executable (Linux/macOS)
│   ├── GameWithAI.exe             # Executable (Windows)
│   ├── shaders/                   # Copied by CMake
│   │   ├── terrain.vert
│   │   ├── terrain.frag
│   │   ├── skybox.vert
│   │   └── skybox.frag
│   └── resources/                 # Copied by CMake
│       ├── right.jpg
│       ├── left.jpg
│       ├── top.jpg
│       ├── bottom.jpg
│       ├── front.jpg
│       └── back.jpg
├── external/                      # Dependencies (auto-downloaded)
│   ├── glm/
│   └── stb_image.h
├── include/                       # Header files
│   ├── Camera.h
│   ├── Game.h
│   ├── Shader.h
│   ├── Skybox.h
│   └── Terrain.h
├── src/                          # Source files
│   ├── main.cpp
│   ├── Camera.cpp
│   ├── Game.cpp
│   ├── Shader.cpp
│   ├── Skybox.cpp
│   └── Terrain.cpp
├── shaders/                      # Shader files
│   ├── terrain.vert
│   ├── terrain.frag
│   ├── skybox.vert
│   └── skybox.frag
├── resources/                    # Game assets
│   ├── TEXTURE_PLACEHOLDER.txt
│   ├── right.jpg
│   ├── left.jpg
│   ├── top.jpg
│   ├── bottom.jpg
│   ├── front.jpg
│   └── back.jpg
├── CMakeLists.txt               # Build configuration
├── README.md                    # Full documentation
├── QUICK_REFERENCE.md           # Quick reference guide
├── SETUP.md                     # This file
├── build.sh                     # Linux/macOS build script
├── build.bat                    # Windows build script
└── .gitignore                   # Git ignore rules
```

## Running the Build Scripts

### Linux/macOS
```bash
chmod +x build.sh
./build.sh
```

### Windows
```cmd
build.bat
```

These scripts will:
1. Create the build directory if needed
2. Run CMake configuration
3. Build the project in Release mode
4. Display run instructions

## Development Workflow

After initial setup:

1. **Make code changes** in `src/` or `include/`
2. **Rebuild:**
   ```bash
   cd build
   cmake --build . --config Release
   ```
3. **Run:**
   ```bash
   ./GameWithAI
   ```

For faster iteration, use Debug mode:
```bash
cmake --build . --config Debug
```

## IDE Setup

### Visual Studio Code
1. Install C/C++ Extension Pack
2. Open the project folder
3. Install CMake extension
4. Press Ctrl+Shift+P and run "CMake: Configure"
5. Press Ctrl+Shift+P and run "CMake: Build"

### Visual Studio (Windows)
1. File → Open → CMake...
2. Select CMakeLists.txt
3. Press Ctrl+Shift+B to build
4. Ctrl+F5 to run with debugging

### CLion (JetBrains)
1. File → Open → Select project directory
2. CLion automatically detects CMake project
3. Press Ctrl+F9 to build
4. Shift+F10 to run

## Next Steps

1. Review [QUICK_REFERENCE.md](QUICK_REFERENCE.md) for API usage
2. Check [README.md](README.md) for feature documentation
3. Modify `Camera.h` physics constants to customize gameplay
4. Add your own shaders and objects following existing patterns
5. Experiment with terrain settings and materials

## Getting Help

If you encounter issues:

1. **Check OpenGL Support:** Add this to `Game.cpp` after context creation:
   ```cpp
   std::cout << "GL Version: " << glGetString(GL_VERSION) << std::endl;
   ```

2. **Enable Debug Output:**
   - The engine automatically enables OpenGL debug output if available
   - Watch the console for shader compilation and runtime errors

3. **Verify Dependencies:**
   ```bash
   glxinfo | grep "OpenGL"                # Linux
   glxinfo | grep "GLEW"                  # Linux
   pkg-config --cflags --libs sdl2 glew   # Linux
   ```

---

**Last Updated:** 2025
**Status:** Ready for Development
