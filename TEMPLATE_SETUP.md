# Using This Template for Your Projects

This guide explains how to use this repository as a GitHub template to create new game projects.

## Step 1: Create a New Repository from This Template

### On GitHub:
1. Click the **"Use this template"** button at the top of this repository
2. Choose **"Create a new repository"**
3. Name your new project (e.g., `my-awesome-game`)
4. Choose public or private
5. Click **"Create repository from template"**

### Or via GitHub CLI:
```bash
gh repo create my-awesome-game --template yourusername/OpenGL-CPP-Template --public
cd my-awesome-game
```

## Step 2: Clone Your New Repository

```bash
git clone --recursive https://github.com/yourusername/my-awesome-game.git
cd my-awesome-game
```

⚠️ **Important**: Use `--recursive` to clone the dependency submodules (GLFW, GLM).

If you forget `--recursive`, initialize submodules manually:
```bash
git submodule update --init --recursive
```

## Step 3: Customize for Your Project

### Update Project Name

Edit `CMakeLists.txt` (line 2):
```cmake
project(MyAwesomeGame VERSION 1.0 LANGUAGES C CXX)
```

Edit executable name (line 45):
```cmake
add_executable(my_game
    src/main.cpp
)
```

### Update README.md

Replace the template README with your project's:
- Project description
- Screenshots/GIFs
- Build instructions specific to your game
- Credits and acknowledgments

### Update License

Edit `LICENSE` to include your name and year:
```
Copyright (c) 2026 Your Name
```

Or choose a different license if preferred.

## Step 4: Customize Window Title

Edit `src/main.cpp` (line 47):
```cpp
GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "My Awesome Game", nullptr, nullptr);
```

## Step 5: Start Building Your Game

Now you're ready to start coding! Here's what to modify:

### Replace the Demo Cube

In `src/main.cpp`, replace the cube demo with your game logic:

**For 3D games:**
```cpp
// Load your 3D models
Mesh playerModel = LoadModel("assets/models/player.obj");

// In game loop
shader.Use();
// ... set transforms ...
playerModel.Draw();
```

**For 2D games:**
```cpp
// Switch to orthographic
camera->SetOrthographic(-800.0f, 800.0f, -600.0f, 600.0f);

// Create sprites
Mesh sprite = Mesh::CreateQuad();
Texture playerTexture("assets/textures/player.png");

// In game loop
playerTexture.Bind(0);
shader.Use();
// ... set transform ...
sprite.Draw();
```

### Add Your Own Classes

Follow the existing pattern:
1. Add header to `include/engine/`
2. Add implementation to `src/`
3. Update `CMakeLists.txt`

Example for a Player class:
```cmake
add_library(engine STATIC
    src/Shader.cpp
    src/Mesh.cpp
    src/Texture.cpp
    src/Camera.cpp
    src/Player.cpp  # Add your class here
)
```

### Add Your Assets

Place your game assets in:
- `assets/textures/` - PNG, JPG images
- `assets/models/` - 3D models (if you add a model loader)
- `assets/sounds/` - Audio files (if you add audio)

## Step 6: Update Dependencies

If you need to update GLFW, GLM, etc:

```bash
cd external/glfw
git pull origin master
cd ../glm
git pull origin master
cd ../..
git add external/
git commit -m "Update dependencies"
```

## Step 7: Commit Your Changes

```bash
git add .
git commit -m "Initial project setup from template"
git push
```

## Building on Different Platforms

### Linux
```bash
mkdir build && cd build
cmake ..
make -j$(nproc)
./my_game
```

### Windows (Visual Studio)
```bash
mkdir build && cd build
cmake .. -G "Visual Studio 17 2022"
cmake --build . --config Release
.\\Release\\my_game.exe
```

### macOS
```bash
mkdir build && cd build
cmake ..
make -j$(sysctl -n hw.ncpu)
./my_game
```

## Tips for Success

### Keep Dependencies Updated
Periodically update submodules to get bug fixes and new features.

### Use Version Control
Commit frequently with meaningful messages. Your future self will thank you!

### Don't Commit Build Artifacts
The `.gitignore` is already configured - don't commit the `build/` directory.

### Test on Multiple Platforms
If targeting multiple platforms, test regularly on each.

### Add CI/CD
Consider adding GitHub Actions to automatically build/test your project:
```yaml
# .github/workflows/build.yml
name: Build
on: [push, pull_request]
jobs:
  build:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v3
        with:
          submodules: recursive
      - name: Install dependencies
        run: |
          sudo apt-get update
          sudo apt-get install -y libxrandr-dev libxinerama-dev libxcursor-dev \\
                                   libxi-dev libxext-dev libgl1-mesa-dev
      - name: Build
        run: |
          mkdir build && cd build
          cmake ..
          make
```

## Troubleshooting

### "Submodule not found" errors
```bash
git submodule update --init --recursive --force
```

### CMake can't find dependencies
Make sure you cloned with `--recursive`. If not:
```bash
git submodule update --init --recursive
```

### Build errors after template changes
```bash
rm -rf build/
mkdir build && cd build
cmake ..
cmake --build .
```

## Need Help?

- Check [README.md](README.md) for common issues
- Review [LearnOpenGL](https://learnopengl.com/) tutorials
- Open an issue in your repository

---

**Happy game development!** 🎮✨
