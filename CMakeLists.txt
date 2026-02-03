cmake_minimum_required(VERSION 3.15)
project(OpenGLTemplate VERSION 1.0 LANGUAGES C CXX)

# Set C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler warnings
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# GLFW options (disable extras we don't need)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_WAYLAND OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_X11 ON CACHE BOOL "" FORCE)

# Add subdirectories for dependencies
add_subdirectory(external/glfw)
add_subdirectory(external/glm)

# GLAD library
add_library(glad STATIC
    external/glad/src/glad.c
    external/glad/include/glad/glad.h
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

# Main executable
add_executable(demo
    src/main.cpp
)

target_link_libraries(demo PRIVATE engine)

# Copy shaders to build directory
file(COPY ${CMAKE_SOURCE_DIR}/shaders DESTINATION ${CMAKE_BINARY_DIR})

# Platform-specific settings
if(WIN32)
    # Windows: No special flags needed
    set_property(TARGET demo PROPERTY WIN32_EXECUTABLE FALSE)
elseif(APPLE)
    # macOS: Link frameworks
    target_link_libraries(demo PRIVATE "-framework OpenGL" "-framework Cocoa" "-framework IOKit" "-framework CoreVideo")
else()
    # Linux: Link OpenGL and X11
    find_package(OpenGL REQUIRED)
    target_link_libraries(demo PRIVATE OpenGL::GL ${CMAKE_DL_LIBS})
endif()

# Installation
install(TARGETS demo DESTINATION bin)
install(DIRECTORY shaders/ DESTINATION bin/shaders)
