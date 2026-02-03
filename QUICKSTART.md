# Quick Start Guide

Get up and running in 5 minutes!

## 1️⃣ Install Dependencies

### Linux (Ubuntu/Debian)
```bash
sudo apt-get install -y build-essential cmake git libxrandr-dev \\
    libxinerama-dev libxcursor-dev libxi-dev libxext-dev libgl1-mesa-dev
```

### macOS
```bash
brew install cmake
```

### Windows
- Install [Visual Studio 2019+](https://visualstudio.microsoft.com/) with C++ Desktop Development
- Install [CMake](https://cmake.org/download/)

## 2️⃣ Clone & Build

```bash
# Clone with submodules
git clone --recursive https://github.com/yourusername/OpenGL-CPP-Template.git
cd OpenGL-CPP-Template

# Build
mkdir build && cd build
cmake ..
cmake --build .

# Run
./demo
```

## 3️⃣ Verify It Works

You should see:
- A window titled "OpenGL C++ Template"
- A rotating colored 3D cube
- Console output showing OpenGL version

Press **CTRL+Q** or **ESC** to exit.

## 4️⃣ Start Coding!

Edit `src/main.cpp` to create your game. Key areas:

### Create Your Objects
```cpp
// Line 71: Replace the cube with your game objects
Mesh player = Mesh::CreateQuad();  // For 2D
Texture sprite("assets/textures/player.png");
```

### Game Loop
```cpp
// Line 84: Add your game logic here
processInput(window);
updateGameState(deltaTime);
render();
```

### Use RAII Classes
```cpp
// Automatic cleanup - no manual glDelete* calls!
Shader myShader("shaders/custom.vert", "shaders/custom.frag");
Mesh myMesh(vertices, indices);
Texture myTex("assets/my_texture.png");
Camera camera(45.0f, aspectRatio);
```

## 💡 Quick Tips

**For 2D Games:**
```cpp
camera->SetOrthographic(-10.0f, 10.0f, -7.5f, 7.5f);
Mesh sprite = Mesh::CreateQuad();
```

**For 3D Games:**
```cpp
camera->SetPerspective(45.0f, aspectRatio, 0.1f, 100.0f);
Mesh model = Mesh::CreateCube();
```

**Add New Shaders:**
1. Create `shaders/myshader.vert` and `shaders/myshader.frag`
2. Load: `Shader shader("shaders/myshader.vert", "shaders/myshader.frag");`

**Add New Classes:**
1. Header: `include/engine/MyClass.h`
2. Implementation: `src/MyClass.cpp`
3. Update `CMakeLists.txt` to include it

## 📚 Full Documentation

- [README.md](README.md) - Complete guide
- [BUILD.md](BUILD.md) - Detailed build instructions  
- [TEMPLATE_SETUP.md](TEMPLATE_SETUP.md) - Using as template
- [PROJECT_SUMMARY.md](PROJECT_SUMMARY.md) - What's included

## ❓ Troubleshooting

**"Submodule not found"**
```bash
git submodule update --init --recursive
```

**"GLFW failed to initialize"**
- Check graphics drivers are installed
- Linux: `sudo apt-get install mesa-utils`

**Shader errors**
- Ensure `shaders/` directory exists in build folder
- CMake automatically copies them

## 🎮 What Next?

1. Modify `src/main.cpp` to create your game
2. Add your assets to `assets/textures/`
3. Create new classes following the RAII pattern
4. Build frequently: `cmake --build .`
5. Have fun!

---

**Need help?** Read the full [README.md](README.md) or check [BUILD.md](BUILD.md).
