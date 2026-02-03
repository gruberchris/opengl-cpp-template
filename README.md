# OpenGL C++ Template

A modern C++17 template repository for creating OpenGL games and applications. Supports 2D, 2.5D, and 3D graphics with a clean RAII-based architecture.

![OpenGL Version](https://img.shields.io/badge/OpenGL-3.3%2B-blue)
![C++ Standard](https://img.shields.io/badge/C%2B%2B-17-orange)
![License](https://img.shields.io/badge/license-MIT-green)

## ✨ Features

- **Modern C++17** with RAII resource management
- **Cross-platform** (Linux, Windows, macOS)
- **CMake** build system
- **Versatile**: Perfect for 2D, 2.5D, or 3D games
- **Batteries Included**: GLFW, GLM, GLAD, STB_image
- **Demo Application**: Rotating colored 3D cube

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

## 🚀 Quick Start

### Prerequisites

- **C++17 compatible compiler** (GCC 7+, Clang 5+, MSVC 2017+)
- **CMake 3.15** or later
- **OpenGL 3.3** or later support

####  Linux (Ubuntu/Debian)
```bash
sudo apt-get install build-essential cmake libxrandr-dev libxinerama-dev \\
    libxcursor-dev libxi-dev libxext-dev libgl1-mesa-dev
```

#### macOS
```bash
brew install cmake
# OpenGL comes pre-installed
```

#### Windows
- Install [Visual Studio 2019+](https://visualstudio.microsoft.com/) with C++ Desktop Development
- Install [CMake](https://cmake.org/download/)

### Build Instructions

```bash
# Clone with submodules
git clone --recursive https://github.com/yourusername/OpenGL-CPP-Template.git
cd OpenGL-CPP-Template

# Build
mkdir build && cd build
cmake ..
cmake --build .

# Run the demo
./demo  # Linux/macOS
.\\demo.exe  # Windows
```

## 🎮 Using the Demo

**Controls:**
- `CTRL+Q` or `ESC`: Quit
- Close window: Also quits
- Window resizing: Automatically updates viewport and projection

The demo renders a rotating cube with each face colored differently, demonstrating 3D transforms and camera matrices.

## 🎨 Using This Template for Your Projects

### For 3D Games

The default configuration is perfect - use the perspective camera:

```cpp
Camera camera(45.0f, aspectRatio, 0.1f, 100.0f);
camera.SetPosition(glm::vec3(0, 2, 5));
```

### For 2D Games

Switch to orthographic projection:

```cpp
Camera camera;
camera.SetOrthographic(-10.0f, 10.0f, -7.5f, 7.5f);  // Left, Right, Bottom, Top
Mesh sprite = Mesh::CreateQuad();  // 2D quad instead of 3D cube
```

For sprite rendering, you'll want to:
1. Use the `Texture` class to load sprite images
2. Create quads with `Mesh::CreateQuad()`
3. Use orthographic camera projection
4. Position sprites with 2D transforms

### For 2.5D Games

Use orthographic camera with 3D meshes:

```cpp
camera.SetOrthographic(-10.0f, 10.0f, -7.5f, 7.5f);
// But still use 3D models and depth testing
glEnable(GL_DEPTH_TEST);
```

## 📚 Project Structure

```
OpenGL-CPP-Template/
├── CMakeLists.txt          # Build configuration
├── src/
│   ├── main.cpp            # Entry point & game loop
│   ├── Shader.cpp          # Shader RAII wrapper
│   ├── Mesh.cpp            # Mesh RAII wrapper  
│   ├── Texture.cpp         # Texture RAII wrapper
│   └── Camera.cpp          # Camera management
├── include/engine/
│   ├── Shader.h
│   ├── Mesh.h
│   ├── Texture.h
│   └── Camera.h
├── shaders/
│   ├── basic.vert          # Vertex shader
│   └── basic.frag          # Fragment shader
├── assets/textures/        # Texture files
├── external/               # Dependencies (submodules)
│   ├── glfw/               # Windowing library
│   ├── glm/                # Math library
│   ├── glad/               # OpenGL loader
│   └── stb/                # Image loading (STB_image)
└── examples/               # Future example projects
```

## 🛠️ Extending the Template

### Adding a New Class

1. Create header in `include/engine/YourClass.h`
2. Create implementation in `src/YourClass.cpp`
3. Add to `CMakeLists.txt` in the `engine` library:
   ```cmake
   add_library(engine STATIC
       ...
       src/YourClass.cpp
   )
   ```

### Adding New Shaders

1. Create `.vert`/`.frag` files in `shaders/`
2. Load them: `Shader myShader("shaders/custom.vert", "shaders/custom.frag");`

### Adding Textures

1. Place image files in `assets/textures/`
2. Load them: `Texture myTexture("assets/textures/sprite.png");`
3. Use in shader:
   ```cpp
   myTexture.Bind(0);  // Bind to texture unit 0
   shader.SetInt("textureSampler", 0);
   ```

## 🐛 Common Issues

### "GLFW: Failed to initialize"
- Ensure you have proper OpenGL drivers installed
- On Linux, you may need: `sudo apt-get install mesa-utils`

### Linker errors about OpenGL
- **Linux**: Install `libgl1-mesa-dev`
- **Windows**: Ensure you're using the correct Visual Studio generator
- **macOS**: Link OpenGL framework (already configured in CMakeLists.txt)

### Shader compilation errors
- Check that shader files exist in `shaders/` directory
- Ensure `shaders/` is copied to build directory (CMake handles this)

## 📖 Learning Resources

- [LearnOpenGL](https://learnopengl.com/) - Excellent modern OpenGL tutorial
- [OpenGL Reference](https://www.khronos.org/opengl/wiki/) - Official documentation
- [GLM Documentation](https://github.com/g-truc/glm/blob/master/manual.md) - Math library
- [GLFW Documentation](https://www.glfw.org/documentation.html) - Window management

## 🤝 Contributing

This is a template repository - fork it and make it your own! If you create something cool, feel free to share it.

## 📄 License

MIT License - See [LICENSE](LICENSE) file for details.

## 🙏 Acknowledgments

- **GLFW** - Window and input management
- **GLM** - OpenGL Mathematics library
- **GLAD** - OpenGL function loader
- **STB** - Sean Barrett's single-file libraries
- **LearnOpenGL.com** - Inspiration for code organization

---

**Ready to create your next game?** Fork this template and start building! 🎮✨
