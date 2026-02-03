# OpenGL C++ Template

A production-ready C++17 template for OpenGL game development. Designed for 2D, 2.5D, and 3D projects with modern RAII resource management and clean architecture.

![OpenGL Version](https://img.shields.io/badge/OpenGL-3.3%2B-blue)
![C++ Standard](https://img.shields.io/badge/C%2B%2B-17-orange)
![License](https://img.shields.io/badge/license-MIT-green)

## Features

- **Modern C++17** with automatic resource cleanup (RAII)
- **Cross-platform**: Linux, Windows, macOS
- **CMake build system** with minimal configuration
- **Versatile**: Supports 2D, 2.5D, and 3D graphics
- **Core libraries included**: GLFW (windowing), GLM (math), GLAD (loader), STB_image (textures)
- **Working demo**: Rotating colored 3D cube with game loop

## 🎯 The "Killer Feature": RAII (Resource Acquisition Is Initialization)

In C, managing OpenGL resources is manual and error-prone:

```c
// C style - easy to forget cleanup!
GLuint texture;
glGenTextures(1, &texture);
// ... use texture ...
// Did you remember to call glDeleteTextures? Memory leak if not!
```

In C++, we use **Destructors** for automatic cleanup:

```cpp
// C++ RAII style - automatic cleanup!
class Texture {
    GLuint id;
public:
    Texture(const char* path) {
        glGenTextures(1, &id);
        // ... load texture ...
    }
    ~Texture() {
        glDeleteTextures(1, &id); // Automatically cleaned up!
    }
};
```

**This single feature prevents 90% of memory leaks** that appear late in complex projects. When a `Texture` object goes out of scope, its destructor is called automatically, cleaning up GPU resources.

## 📁 Code Organization Through Encapsulation

This template demonstrates clean separation of concerns:

- **Shader class**: Handles reading shader files, compiling, linking, and setting uniforms
- **Mesh class**: Manages VAO/VBO/EBO and provides a simple `Draw()` method
- **Texture class**: Loads images using STB_image and handles OpenGL texture objects
- **Camera class**: Manages View and Projection matrices with support for both Perspective (3D) and Orthographic (2D) modes

All classes follow RAII principles - they acquire resources in constructors and release them in destructors.

## Quick Start

### Dependencies

**Required:**
- C++17 compiler (GCC 7+, Clang 5+, MSVC 2017+)
- CMake 3.15+
- OpenGL 3.3+ support

**Install system packages:**

```bash
# Linux (Ubuntu/Debian)
sudo apt-get install build-essential cmake libxrandr-dev libxinerama-dev \
    libxcursor-dev libxi-dev libxext-dev libgl1-mesa-dev

# macOS
brew install cmake

# Windows
# Install Visual Studio 2019+ with C++ Desktop Development
# Install CMake from cmake.org
```

### Building

```bash
# Clone with submodules (important!)
git clone --recursive https://github.com/yourusername/OpenGL-CPP-Template.git
cd OpenGL-CPP-Template

# Build
mkdir build && cd build
cmake ..
cmake --build .

# Run demo
./demo        # Linux/macOS
demo.exe      # Windows
```

**Demo Controls:**
- `CTRL+Q` or `ESC`: Quit
- Window resize: Automatically adjusts viewport

## Using This Template

### For 3D Games
Use the default perspective camera setup:
```cpp
Camera camera(45.0f, aspectRatio, 0.1f, 100.0f);
camera.SetPosition(glm::vec3(0, 2, 5));
Mesh cube = Mesh::CreateCube();
```

### For 2D Games
Switch to orthographic projection:
```cpp
Camera camera;
camera.SetOrthographic(-10.0f, 10.0f, -7.5f, 7.5f);  // left, right, bottom, top
Mesh sprite = Mesh::CreateQuad();
Texture tex("assets/textures/sprite.png");
```

### For 2.5D Games
Orthographic camera + 3D meshes:
```cpp
camera.SetOrthographic(-10.0f, 10.0f, -7.5f, 7.5f);
glEnable(GL_DEPTH_TEST);  // Still use depth testing
Mesh cube = Mesh::CreateCube();
```

## Project Structure

```
OpenGL-CPP-Template/
├── CMakeLists.txt          # Build configuration
├── src/                    # Source files
│   ├── main.cpp            # Entry point & game loop
│   ├── Shader.cpp          # Shader management (RAII)
│   ├── Mesh.cpp            # VAO/VBO/EBO wrapper (RAII)
│   ├── Texture.cpp         # Texture loading (RAII)
│   └── Camera.cpp          # Camera matrices
├── include/engine/         # Public headers
│   ├── Shader.h
│   ├── Mesh.h
│   ├── Texture.h
│   └── Camera.h
├── shaders/                # GLSL shaders
│   ├── basic.vert
│   └── basic.frag
├── assets/textures/        # Texture files (create as needed)
├── scripts/                # Build scripts
│   └── build-deps.sh       # Dependency checker
└── external/               # Dependencies (git submodules)
    ├── glfw/               # Windowing (submodule)
    ├── glm/                # Math library (submodule)
    ├── glad/               # OpenGL loader
    └── stb/                # STB_image header
```

## Extending the Template

**Add a new class:**
1. Create `include/engine/YourClass.h` and `src/YourClass.cpp`
2. Add to `CMakeLists.txt`: `add_library(engine STATIC ... src/YourClass.cpp)`

**Add shaders:**
Place in `shaders/`, load with: `Shader s("shaders/custom.vert", "shaders/custom.frag");`

**Add textures:**
Place in `assets/textures/`, load with: `Texture t("assets/textures/sprite.png");`

## Common Issues

**GLFW fails to initialize:** Install OpenGL drivers (`mesa-utils` on Linux)

**Missing submodules:** Run `git submodule update --init --recursive`

**Shader not found:** Ensure you run the executable from the project root directory

## Learn More

- [LearnOpenGL.com](https://learnopengl.com/) - Modern OpenGL tutorial
- [OpenGL Wiki](https://www.khronos.org/opengl/wiki/) - Official reference
- [GLFW Docs](https://www.glfw.org/documentation.html) - Window management
- [GLM Manual](https://github.com/g-truc/glm/blob/master/manual.md) - Math library

## License

MIT License - See [LICENSE](LICENSE) file.

---

**Ready to build your game?** Click "Use this template" on GitHub to get started! 🎮
