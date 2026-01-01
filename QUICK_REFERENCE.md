# Quick Reference Guide

## Project Overview

This is a complete 3D graphics engine built with modern C++ and OpenGL 3.3 Core Profile. It provides:

- A full game loop with SDL2 window management
- FPS-style camera with physics
- Procedurally generated terrain with grid visualization
- Skybox rendering using cubemaps
- Modular shader system with separate vertex/fragment files

## Key Classes

### Shader (`include/Shader.h`)
Handles loading, compiling, and managing GLSL shader programs.

**Key Methods:**
- `Shader(const char* vertexPath, const char* fragmentPath)` - Constructor
- `void use()` - Activate shader program
- `setInt()`, `setFloat()`, `setVec3()`, `setMat4()` - Set uniforms

### Camera (`include/Camera.h`)
Implements FPS-style camera with physics.

**Key Methods:**
- `GetViewMatrix()` - Returns view matrix for rendering
- `GetProjectionMatrix()` - Returns perspective projection
- `ProcessKeyboard()` - Handle movement input
- `ProcessMouseMovement()` - Handle mouse look
- `UpdatePhysics()` - Apply gravity and velocity
- `Jump()` - Initiate jump when on ground

### Terrain (`include/Terrain.h`)
Renders a large flat plane with procedural grid.

**Key Methods:**
- `render()` - Render the terrain using shader

### Skybox (`include/Skybox.h`)
Renders a 6-face cubemap skybox.

**Key Methods:**
- `render()` - Render the skybox

### Game (`include/Game.h`)
Main game loop and window management.

**Key Methods:**
- `init()` - Initialize SDL2 and OpenGL
- `run()` - Main game loop
- `shutdown()` - Cleanup resources

## Shader Files

### terrain.vert / terrain.frag
- Transforms terrain vertices to screen space
- Fragment shader generates procedural grid pattern
- Uses `fract()` and `smoothstep()` for anti-aliased lines
- Applies fog for depth perception

### skybox.vert / skybox.frag
- Positions skybox cube vertices
- Fragment shader samples cubemap texture
- Removes translation from view matrix for infinite effect

## Building from Source

### Linux/macOS
```bash
chmod +x build.sh
./build.sh
```

### Windows
```cmd
build.bat
```

### Manual Build
```bash
cd gamewithAI
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

## Running

```bash
cd build
./GameWithAI          # Linux/macOS
GameWithAI.exe        # Windows
```

## Controls Reference

| Key | Action |
|-----|--------|
| W | Move forward |
| A | Move left |
| S | Move backward |
| D | Move right |
| SPACE | Jump |
| Mouse | Look around |
| ESC | Exit |

## Physics Parameters

These can be modified in `Camera.h`:

```cpp
const float GRAVITY = -9.81f;        // Downward acceleration (m/s²)
const float JUMP_FORCE = 10.0f;      // Jump impulse
const float SPEED = 5.0f;            // Movement speed
const float SENSITIVITY = 0.1f;      // Mouse sensitivity
const float MAX_PITCH = 89.0f;       // Pitch limit (degrees)
```

## Terrain Configuration

In `Game.cpp`, modify terrain creation:

```cpp
terrain = new Terrain(100.0f, 1.0f);  // Size, GridSpacing
```

- **Size**: World units (100 = 100x100 unit plane)
- **GridSpacing**: Distance between grid lines

## Performance Tips

1. **Reduce Grid Spacing**: Increase value for fewer grid calculations
2. **Enable Vsync**: Already enabled (60 FPS cap)
3. **Culling**: Back face culling is enabled
4. **Shader Optimization**: Consider pre-computing expensive calculations

## Common Issues & Solutions

### Shaders Not Found
- Ensure `shaders/` directory is in the same folder as the executable
- The CMakeLists.txt copies shaders automatically during build

### Textures Not Loading
- Create or place 6 JPEG images in the `resources/` directory
- Names must be: `right.jpg`, `left.jpg`, `top.jpg`, `bottom.jpg`, `front.jpg`, `back.jpg`
- Use the Python script in `resources/TEXTURE_PLACEHOLDER.txt` to generate test images

### Poor Performance
- Check OpenGL debug output for errors
- Reduce grid spacing or terrain size
- Verify GPU drivers are up-to-date
- Use release build: `cmake --build . --config Release`

### Compilation Errors
- Verify C++17 compiler support: `g++ --version` or `clang --version`
- Update your IDE/compiler to a recent version
- Ensure all dependencies are installed

## Extension Points

### Adding New Objects
1. Create new class inheriting from a base renderer
2. Implement vertex layout in constructor
3. Create corresponding shaders
4. Add to `Game::render()` method

### Custom Shaders
1. Create `.vert` and `.frag` files in `shaders/` directory
2. Load with `Shader shader("path/file.vert", "path/file.frag");`
3. Use `shader.use()` before rendering
4. Set uniforms with `shader.setFloat()`, `shader.setMat4()`, etc.

### Lighting System
Replace fragment shaders with:
- Normal mapping
- Diffuse lighting calculation
- Specular highlights
- Shadow sampling

### More Complex Objects
1. Create mesh loading system (OBJ/glTF)
2. Implement skeletal animation
3. Add material system
4. Use instancing for performance

## Code Style

The codebase follows these conventions:

- **Classes**: PascalCase (`Camera`, `Shader`)
- **Methods**: camelCase (`GetViewMatrix()`)
- **Constants**: UPPER_CASE (`GRAVITY`, `SPEED`)
- **Variables**: camelCase (`windowWidth`, `deltaTime`)
- **Comments**: Explain *why*, not *what*
- **Includes**: Always use full paths from project root

## Dependencies

- **SDL2**: Window and input management
- **GLEW**: OpenGL extension loading
- **GLM**: Mathematics (vectors, matrices)
- **stb_image**: Image loading for cubemap

All dependencies are automatically downloaded by CMake or pre-installed.

## Further Reading

- OpenGL Documentation: https://www.khronos.org/opengl/
- GLM Tutorials: https://glm.g-truc.net/0.9.9/
- SDL2 Documentation: https://wiki.libsdl.org/
- GLSL Reference: https://www.khronos.org/opengl/wiki/OpenGL_Shading_Language

---

**Created**: 2025
**Engine Version**: 1.0
**OpenGL Version**: 3.3 Core Profile
