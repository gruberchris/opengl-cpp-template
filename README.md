# OpenGL C++ Template

A production-ready C++26 template for OpenGL game development. Designed for 2D, 2.5D, and 3D projects with modern RAII resource management and clean architecture.

![OpenGL Version](https://img.shields.io/badge/OpenGL-4.6-blue)
![C++ Standard](https://img.shields.io/badge/C%2B%2B-26-orange)
![License](https://img.shields.io/badge/license-MIT-green)

## Features

- **Modern C++26** with automatic resource cleanup (RAII)
- **Cross-platform**: Windows and Linux (X11 and Wayland, selected at runtime)
- **OpenGL 4.6 core profile** — the latest OpenGL version
- **CMake build system** with minimal configuration
- **Versatile**: Supports 2D, 2.5D, and 3D graphics
- **Core libraries included**: GLFW (windowing), GLM (math), GLAD (loader), STB_image (textures)
- **CI included**: A GitHub Actions workflow builds Windows and Linux automatically — it carries over into projects minted from this template
- **Working demo**: Rotating colored 3D cube with game loop

> **Note:** macOS is not supported. Apple caps OpenGL at 4.1 (deprecated since macOS 10.14), and this template targets OpenGL 4.6. The build fails at configure time on macOS with a clear error.

## 🎯 RAII (Resource Acquisition Is Initialization)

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

**This prevents many memory leaks** that appear late in C++ projects. When a `Texture` object goes out of scope, its destructor is called automatically, cleaning up GPU resources.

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
- C++26 compiler (GCC 14+, Clang 17+, or current Visual Studio 2022 — MSVC builds with `/std:c++latest` since it has no dedicated C++26 flag yet)
- CMake 3.25+
- A GPU driver with OpenGL 4.6 core profile support (Mesa 20+, NVIDIA 418+, or any recent Windows driver)

**Install system packages:**

```bash
# Linux (Ubuntu/Debian) — X11 and Wayland backends
# gcc-14 is the minimum GCC with C++26 support (Ubuntu 24.04 defaults to GCC 13)
sudo apt-get install build-essential gcc-14 g++-14 cmake xorg-dev \
    libwayland-dev libxkbcommon-dev libgl1-mesa-dev
export CC=gcc-14 CXX=g++-14   # before running cmake, if gcc-14 is not your default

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

# Run demo (from the build directory — shaders are copied there)
./demo                # Linux
.\Debug\demo.exe      # Windows (or .\Release\demo.exe)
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
├── .github/workflows/      # CI (Windows + Linux builds)
├── scripts/                # Build scripts
│   └── build-deps.sh       # Linux dependency checker
└── external/               # Dependencies (git submodules)
    ├── glfw/               # Windowing (submodule, 3.5.1)
    ├── glm/                # Math library (submodule)
    ├── glad/               # OpenGL 4.6 core loader (generated, vendored)
    └── stb/                # STB_image header
```

## Extending the Template

**Add a new class:**
1. Create `include/engine/YourClass.h` and `src/YourClass.cpp`
2. Add to `CMakeLists.txt`: `add_library(engine STATIC ... src/YourClass.cpp)`

**Add shaders:**
Place in `shaders/`, load with: `Shader s("shaders/custom.vert", "shaders/custom.frag");`

**Add textures:**
Create an assets directory (e.g. `assets/textures/`), copy it to the build directory in `CMakeLists.txt` the same way `shaders/` is copied, then load with: `Texture t("assets/textures/sprite.png");`

**Regenerate the GLAD loader** (e.g. to add extensions):

```bash
uvx --from glad2 glad --api 'gl:core=4.6' --extensions '' --out-path external/glad --reproducible c
```

## Common Issues

**GLFW fails to initialize:** Install OpenGL drivers (`mesa-utils` on Linux)

**Window creation fails:** Your GPU/driver must support OpenGL 4.6 core profile — check with `glxinfo | grep "core profile version"` on Linux

**Missing submodules:** Run `git submodule update --init --recursive`

**Shader not found:** Run the executable from the build directory — shaders are copied there at configure time

## Learn More

- [LearnOpenGL.com](https://learnopengl.com/) - Modern OpenGL tutorial
- [OpenGL Wiki](https://www.khronos.org/opengl/wiki/) - Official reference
- [GLFW Docs](https://www.glfw.org/documentation.html) - Window management
- [GLM Manual](https://github.com/g-truc/glm/blob/master/manual.md) - Math library

## License

MIT License - See [LICENSE](LICENSE) file.

---

**Ready to build your game?** Click "Use this template" on GitHub to get started! 🎮
