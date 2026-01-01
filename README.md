# 3D Graphics Engine - SDL2 + OpenGL

A modern C++ 3D graphics engine built with SDL2, OpenGL 3.3 Core, GLEW, and GLM.

## Features

- **FPS Camera System**: Mouse look (Pitch/Yaw) with WASD movement
- **Physics Simulation**: Gravity and jumping mechanics
- **Procedural Terrain**: Large flat plane with GPU-generated grid pattern
- **Skybox**: 6-face cubemap rendering for immersive environment
- **Modern OpenGL**: VAO, VBO, EBO, separated shader files
- **Modular Architecture**: Clean, well-commented C++ code

## Project Structure

```
gamewithAI/
├── src/                  # C++ implementation files
│   ├── main.cpp
│   ├── Game.cpp
│   ├── Camera.cpp
│   ├── Terrain.cpp
│   ├── Skybox.cpp
│   └── Shader.cpp
├── include/              # C++ header files
│   ├── Game.h
│   ├── Camera.h
│   ├── Terrain.h
│   ├── Skybox.h
│   └── Shader.h
├── shaders/              # GLSL shader files
│   ├── terrain.vert
│   ├── terrain.frag
│   ├── skybox.vert
│   └── skybox.frag
├── resources/            # Game assets (6 cubemap images)
│   ├── right.jpg
│   ├── left.jpg
│   ├── top.jpg
│   ├── bottom.jpg
│   ├── front.jpg
│   └── back.jpg
├── build/                # Build output directory
├── CMakeLists.txt        # CMake build configuration
└── README.md             # This file
```

## Requirements

- C++17 or higher
- CMake 3.10+
- SDL2
- GLEW
- GLM (automatically downloaded if not present)
- stb_image (automatically downloaded if not present)
- OpenGL 3.3+ support

## Installation

### Ubuntu/Debian

```bash
sudo apt-get install libsdl2-dev libglew-dev cmake build-essential
```

### macOS (with Homebrew)

```bash
brew install sdl2 glew cmake
```

### Windows

Download and install:
- SDL2 from https://www.libsdl.org/download-2.0.php
- GLEW from http://glew.sourceforge.net/
- CMake from https://cmake.org/

## Building

```bash
cd gamewithAI
mkdir build
cd build
cmake ..
cmake --build .
```

The executable will be created in the `build/` directory.

## Running

```bash
cd build
./GameWithAI
```

**Note:** Ensure the `shaders/` and `resources/` directories are in the same directory as the executable, or modify the shader/resource paths in the code.

## Controls

- **WASD**: Move forward, backward, left, right
- **Mouse**: Look around (Pitch/Yaw)
- **SPACE**: Jump
- **ESC**: Exit application

## Camera System

The FPS camera implements:
- **Position**: 3D world space position
- **View Matrix**: Computed from position and front vector
- **Projection Matrix**: 45° FOV perspective
- **Mouse Input**: Processes relative mouse movement for looking around
- **Keyboard Input**: Continuous input for smooth movement
- **Constraints**: Pitch is clamped to [-89, 89] degrees to prevent gimbal lock

## Terrain Rendering

The terrain is rendered as a large flat plane (100x100 units) with:
- **Procedural Grid Pattern**: Generated in the fragment shader using `fract()` and `smoothstep()`
- **Anti-aliasing**: Uses `fwidth()` for smooth grid lines
- **Fog Effect**: Distance-based fog for depth perception
- **Dynamic**: No texture needed; grid is computed per-pixel

## Skybox Implementation

The skybox features:
- **Cubemap Texture**: Loads 6 images (right, left, top, bottom, front, back)
- **View Matrix Manipulation**: Removes translation to create infinite effect
- **Depth Testing**: Renders at maximum depth (GL_LEQUAL) to appear behind everything
- **Automatic Scaling**: Follows camera position while maintaining appearance of infinity

## Physics System

Simple physics implementation includes:
- **Gravity**: Constant downward acceleration (-9.81 m/s²)
- **Velocity**: Tracked per frame for smooth motion
- **Jumping**: Impulse-based jump when on ground
- **Ground Detection**: Simple Y-coordinate collision (y <= 0)

## Shader Architecture

### Terrain Shaders

**terrain.vert**: Transforms vertex positions to clip space

**terrain.frag**: Procedurally generates grid pattern with:
```glsl
float gridLine = gridPattern(fs_in.fragPos);
vec2 grid = abs(fract(pos.xz / gridSpacing) - 0.5);
```

### Skybox Shaders

**skybox.vert**: Passes cube coordinates as texture coordinates

**skybox.frag**: Simple cubemap sampling

## Performance Considerations

- **Depth Testing**: Enabled by default
- **Face Culling**: Enabled (CCW front face)
- **VSync**: Enabled (60 FPS cap)
- **Minimal Overdraw**: Skybox rendered with GL_LEQUAL to avoid redundant rendering

## Troubleshooting

**Shader Compilation Errors**
- Ensure shader files are in the correct directory
- Check OpenGL version support (requires 3.3+)
- Verify shader syntax in the GLSL files

**Missing Textures**
- Ensure cubemap images are in the `resources/` directory
- Image names must be exactly: `right.jpg`, `left.jpg`, `top.jpg`, `bottom.jpg`, `front.jpg`, `back.jpg`
- Recommended resolution: 512x512 or higher

**Build Issues**
- Run `cmake --version` to verify CMake is installed
- Check that SDL2 and GLEW are properly installed
- On Linux, ensure development headers are installed

## Future Enhancements

- Lighting system (Phong, PBR)
- Multiple objects and meshes
- Normal mapping
- Shadow mapping
- Audio system
- Particle effects
- Performance profiling
- Collision detection

## Code Structure

All classes follow modern C++ practices:
- RAII for resource management
- Move semantics where applicable
- Clear separation of concerns
- Extensive comments for clarity
- Constructor initialization lists
- const-correctness

## References

- OpenGL Learning: https://learnopengl.com/
- GLM Documentation: https://glm.g-truc.net/
- SDL2 Documentation: https://wiki.libsdl.org/
- GLEW Documentation: http://glew.sourceforge.net/
