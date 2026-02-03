#pragma once

#include <glad/glad.h>
#include <string>

/// Texture class - RAII wrapper for OpenGL textures
/// Automatically loads texture from file and cleans up on destruction
class Texture {
public:
    explicit Texture(const std::string& path);
    ~Texture();

    // Delete copy constructor/assignment
    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    // Move semantics
    Texture(Texture&& other) noexcept;
    Texture& operator=(Texture&& other) noexcept;

    void Bind(unsigned int slot = 0) const;
    void Unbind() const;

    GLuint GetID() const { return m_texture; }
    int GetWidth() const { return m_width; }
    int GetHeight() const { return m_height; }

private:
    GLuint m_texture;
    int m_width, m_height, m_channels;

    void LoadFromFile(const std::string& path);
};
