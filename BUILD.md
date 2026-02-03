# Build Instructions

Detailed instructions for building this OpenGL C++ template on different platforms.

## Prerequisites

### All Platforms
- **CMake 3.15+**: [Download here](https://cmake.org/download/)
- **C++17 Compiler**: GCC 7+, Clang 5+, or MSVC 2017+
- **Git**: For cloning submodules

### Linux (Ubuntu/Debian)

Install development libraries:
```bash
sudo apt-get update
sudo apt-get install -y \\
    build-essential \\
    cmake \\
    git \\
    libxrandr-dev \\
    libxinerama-dev \\
    libxcursor-dev \\
    libxi-dev \\
    libxext-dev \\
    libgl1-mesa-dev
```

For other distributions, install equivalent packages for:
- X11 RandR, Xinerama, Xcursor, Xi, Xext extensions
- Mesa OpenGL development files

### macOS

```bash
# Install Xcode Command Line Tools
xcode-select --install

# Install CMake via Homebrew
brew install cmake
```

OpenGL comes pre-installed on macOS.

### Windows

1. Install [Visual Studio 2019 or later](https://visualstudio.microsoft.com/)
   - Select "Desktop development with C++"
2. Install [CMake](https://cmake.org/download/)
   - Add CMake to system PATH during installation
3. Install [Git](https://git-scm.com/download/win)

## Clone Repository

**Important**: Clone with `--recursive` to fetch submodules:

```bash
git clone --recursive https://github.com/yourusername/OpenGL-CPP-Template.git
cd OpenGL-CPP-Template
```

If you already cloned without `--recursive`:
```bash
git submodule update --init --recursive
```

## Build Steps

### Linux / macOS

```bash
# Create build directory
mkdir build
cd build

# Configure
cmake ..

# Build
cmake --build . -j$(nproc)  # Linux
cmake --build . -j$(sysctl -n hw.ncpu)  # macOS

# Run
./demo
```

### Windows (Visual Studio)

#### Option 1: Command Line

```cmd
:: Create build directory
mkdir build
cd build

:: Configure (Visual Studio 2022)
cmake .. -G "Visual Studio 17 2022" -A x64

:: Build
cmake --build . --config Release

:: Run
.\\Release\\demo.exe
```

#### Option 2: Visual Studio IDE

1. Open Visual Studio
2. File → Open → CMake → Select `CMakeLists.txt`
3. Visual Studio will automatically configure the project
4. Select Release configuration
5. Build → Build All
6. Run (F5 or Ctrl+F5)

### Windows (MinGW)

```bash
mkdir build
cd build
cmake .. -G "MinGW Makefiles"
cmake --build .
demo.exe
```

## Build Configuration

### Debug Build

```bash
mkdir build-debug
cd build-debug
cmake .. -DCMAKE_BUILD_TYPE=Debug
cmake --build .
```

Debug builds include:
- Debug symbols for debugging
- No optimization
- Additional runtime checks

### Release Build

```bash
mkdir build-release
cd build-release
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
```

Release builds include:
- Full optimization (-O3)
- Stripped symbols
- Better performance

## Compiler Warnings

By default, the project compiles with strict warnings:
- GCC/Clang: `-Wall -Wextra -Wpedantic`
- MSVC: `/W4`

To treat warnings as errors (recommended for development):
```bash
cmake .. -DWARNINGS_AS_ERRORS=ON
```

## Troubleshooting

### Missing Dependencies on Linux

If CMake fails with missing library errors:

**X11 Extensions Missing:**
```bash
sudo apt-get install libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev
```

**OpenGL Missing:**
```bash
sudo apt-get install libgl1-mesa-dev
```

**GLFW Build Failing:**
Make sure all X11 development packages are installed. Check `build/external/glfw/CMakeFiles/CMakeError.log` for specific missing libraries.

### Submodule Errors

If you get "submodule not initialized" errors:
```bash
git submodule update --init --recursive --force
```

### CMake Can't Find OpenGL (Windows)

Ensure you have:
1. Graphics drivers installed
2. Visual Studio C++ Desktop Development workload installed

### "GLAD not found" Errors

GLAD is included in `external/glad/` and built as part of the project. If you get errors:
```bash
# Verify GLAD files exist
ls external/glad/include/glad/glad.h
ls external/glad/src/glad.c

# Clean and rebuild
rm -rf build/
mkdir build && cd build
cmake ..
cmake --build .
```

### Shader Loading Errors at Runtime

Shaders are automatically copied to the build directory. If you get "shader not found":

**Manual fix:**
```bash
# Copy shaders to build directory
cp -r shaders/ build/shaders/
```

**Check CMakeLists.txt** includes:
```cmake
file(COPY ${CMAKE_SOURCE_DIR}/shaders DESTINATION ${CMAKE_BINARY_DIR})
```

### Performance Issues

1. Make sure you're running a **Release** build
2. Check GPU drivers are up to date
3. Verify OpenGL version: The demo prints OpenGL version on startup

## Custom Build Options

### Disable Specific Warnings

```bash
cmake .. -DCMAKE_CXX_FLAGS="-Wno-unused-parameter"
```

### Specify Compiler

```bash
# GCC
cmake .. -DCMAKE_C_COMPILER=gcc-11 -DCMAKE_CXX_COMPILER=g++-11

# Clang
cmake .. -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++
```

### Enable Sanitizers (Debug Builds)

Address Sanitizer (detects memory errors):
```bash
cmake .. -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="-fsanitize=address"
```

Undefined Behavior Sanitizer:
```bash
cmake .. -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="-fsanitize=undefined"
```

## IDE Integration

### Visual Studio Code

1. Install C/C++ and CMake Tools extensions
2. Open project folder
3. Select kit (compiler) when prompted
4. Build with Ctrl+Shift+B

Add `.vscode/settings.json`:
```json
{
    "cmake.configureOnOpen": true,
    "cmake.buildDirectory": "${workspaceFolder}/build"
}
```

### CLion

1. Open project folder
2. CLion automatically detects CMake
3. Build → Build Project (Ctrl+F9)
4. Run → Run 'demo' (Shift+F10)

### Xcode (macOS)

```bash
mkdir build-xcode
cd build-xcode
cmake .. -G "Xcode"
open OpenGLTemplate.xcodeproj
```

## Continuous Integration

Example GitHub Actions workflow (`.github/workflows/build.yml`):

```yaml
name: Build

on: [push, pull_request]

jobs:
  linux:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v3
        with:
          submodules: recursive
      
      - name: Install dependencies
        run: |
          sudo apt-get update
          sudo apt-get install -y libxrandr-dev libxinerama-dev \\
                                   libxcursor-dev libxi-dev libgl1-mesa-dev
      
      - name: Build
        run: |
          mkdir build && cd build
          cmake .. -DCMAKE_BUILD_TYPE=Release
          cmake --build .
  
  windows:
    runs-on: windows-latest
    steps:
      - uses: actions/checkout@v3
        with:
          submodules: recursive
      
      - name: Build
        run: |
          mkdir build
          cd build
          cmake .. -G "Visual Studio 17 2022" -A x64
          cmake --build . --config Release
  
  macos:
    runs-on: macos-latest
    steps:
      - uses: actions/checkout@v3
        with:
          submodules: recursive
      
      - name: Build
        run: |
          mkdir build && cd build
          cmake .. -DCMAKE_BUILD_TYPE=Release
          cmake --build .
```

## Clean Build

If you encounter build issues, start fresh:

```bash
# Remove build directory
rm -rf build/

# Remove CMake cache
rm CMakeCache.txt

# Rebuild
mkdir build && cd build
cmake ..
cmake --build .
```

## Performance Tips

1. **Use Release builds** for final testing and distribution
2. **Profile your code** to find bottlenecks
3. **Check VSync settings** - may limit FPS to monitor refresh rate
4. **Monitor GPU usage** with tools like:
   - Linux: `nvidia-smi` (NVIDIA), `radeontop` (AMD)
   - Windows: Task Manager → Performance → GPU
   - macOS: Activity Monitor → Window → GPU History

## Next Steps

After successful build:
1. Run `./demo` (or `demo.exe`)
2. Verify the rotating cube renders
3. Check console output for OpenGL version
4. Start modifying `src/main.cpp` for your game!

---

**Still having issues?** Check the [README.md](README.md) or open an issue on GitHub.
