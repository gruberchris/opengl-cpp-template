#pragma once

#include <glad/glad.h>
#include <vector>
#include <glm/glm.hpp>

struct Vertex {
    glm::vec3 position;
    glm::vec3 color;
    glm::vec2 texCoord;
};

/// Mesh class - RAII wrapper for VAO/VBO/EBO
/// Automatically manages OpenGL buffer objects and cleans up on destruction
class Mesh {
public:
    Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);
    ~Mesh();

    // Delete copy constructor/assignment
    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;

    // Move semantics
    Mesh(Mesh&& other) noexcept;
    Mesh& operator=(Mesh&& other) noexcept;

    void Draw() const;

    // Factory methods for common shapes
    static Mesh CreateCube();
    static Mesh CreateQuad();

private:
    GLuint m_VAO, m_VBO, m_EBO;
    unsigned int m_indexCount;

    void SetupMesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);
};
