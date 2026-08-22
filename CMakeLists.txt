# 3.25 is required for C++26 (cxx_std_26) support
cmake_minimum_required(VERSION 3.25)
project(OpenGLTemplate VERSION 1.0 LANGUAGES C CXX)

if(APPLE)
    message(FATAL_ERROR "macOS is not supported: Apple caps OpenGL at 4.1 and this template targets OpenGL 4.6. Use Windows or Linux.")
endif()

# Set C++26 standard
if(MSVC)
    # MSVC has no /std:c++26 mode yet, so CMake cannot request C++26 from it.
    # /std:c++latest enables MSVC's C++26 features as they land.
    set(PROJECT_CXX_STANDARD_FLAG /std:c++latest)
else()
    set(CMAKE_CXX_STANDARD 26)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
endif()
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler warnings (applied to our targets only, not third-party code)
if(MSVC)
    set(PROJECT_WARNING_FLAGS /W4)
else()
    set(PROJECT_WARNING_FLAGS -Wall -Wextra -Wpedantic)
endif()

# GLFW options (disable extras we don't need)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
if(UNIX)
    # Build both backends; GLFW selects at runtime (override with GLFW_PLATFORM env var)
    set(GLFW_BUILD_WAYLAND ON CACHE BOOL "" FORCE)
    set(GLFW_BUILD_X11 ON CACHE BOOL "" FORCE)
endif()

# Add subdirectories for dependencies
add_subdirectory(external/glfw)
add_subdirectory(external/glm)

# GLAD library
add_library(glad STATIC
    external/glad/src/gl.c
    external/glad/include/glad/gl.h
)
target_include_directories(glad PUBLIC external/glad/include)

# STB_image (header-only)
add_library(stb INTERFACE)
target_include_directories(stb INTERFACE external/stb)

# Engine library (our reusable RAII wrappers)
add_library(engine STATIC
    src/Shader.cpp
    src/Mesh.cpp
    src/Texture.cpp
    src/Camera.cpp
)

target_include_directories(engine PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    external/glad/include
    external/glfw/include
    external/glm
    external/stb
)

target_link_libraries(engine PUBLIC
    glad
    glfw
    glm
    stb
)

# PUBLIC so executables linking engine also compile with the right standard on MSVC
target_compile_options(engine PUBLIC ${PROJECT_CXX_STANDARD_FLAG})
target_compile_options(engine PRIVATE ${PROJECT_WARNING_FLAGS})

# Main executable
add_executable(demo
    src/main.cpp
)

target_link_libraries(demo PRIVATE engine)
target_compile_options(demo PRIVATE ${PROJECT_WARNING_FLAGS})

# Copy shaders to build directory
file(COPY ${CMAKE_SOURCE_DIR}/shaders DESTINATION ${CMAKE_BINARY_DIR})

# Platform-specific settings
if(WIN32)
    # Windows: No special flags needed
    set_property(TARGET demo PROPERTY WIN32_EXECUTABLE FALSE)
else()
    # Linux: Link OpenGL
    find_package(OpenGL REQUIRED)
    target_link_libraries(demo PRIVATE OpenGL::GL ${CMAKE_DL_LIBS})
endif()

# Installation
install(TARGETS demo DESTINATION bin)
install(DIRECTORY shaders/ DESTINATION bin/shaders)
