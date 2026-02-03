#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>

/// Shader class - RAII wrapper for OpenGL shader programs
/// Automatically compiles shaders, links program, and cleans up on destruction
class Shader {
public:
    Shader(const std::string& vertexPath, const std::string& fragmentPath);
    ~Shader();

    // Delete copy constructor/assignment (resource ownership)
    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    // Move semantics
    Shader(Shader&& other) noexcept;
    Shader& operator=(Shader&& other) noexcept;

    void Use() const;
    [[nodiscard]] GLuint GetID() const { return m_program; }

    // Uniform setters
    void SetBool(const std::string& name, bool value) const;
    void SetInt(const std::string& name, int value) const;
    void SetFloat(const std::string& name, float value) const;
    void SetVec3(const std::string& name, const glm::vec3& value) const;
    void SetVec4(const std::string& name, const glm::vec4& value) const;
    void SetMat4(const std::string& name, const glm::mat4& value) const;

private:
    GLuint m_program;

    std::string ReadFile(const std::string& filepath);
    GLuint CompileShader(const std::string& source, GLenum type);
    void CheckCompileErrors(GLuint shader, GLenum type);
    void CheckLinkErrors(GLuint program);
};
