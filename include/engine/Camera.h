#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

enum class ProjectionMode {
    Perspective,
    Orthographic
};

/// Camera class - Manages view and projection matrices
/// Supports both Perspective (3D) and Orthographic (2D) projection modes
class Camera {
public:
    Camera(float fov = 45.0f, float aspectRatio = 16.0f / 9.0f, float nearPlane = 0.1f, float farPlane = 100.0f);

    // Projection mode
    void SetPerspective(float fov, float aspectRatio, float nearPlane, float farPlane);
    void SetOrthographic(float left, float right, float bottom, float top, float nearPlane = -1.0f, float farPlane = 1.0f);
    
    // Camera transform
    void SetPosition(const glm::vec3& position);
    void SetRotation(float pitch, float yaw);
    void LookAt(const glm::vec3& target, const glm::vec3& up = glm::vec3(0.0f, 1.0f, 0.0f));

    // Matrices
    [[nodiscard]] glm::mat4 GetViewMatrix() const;
    [[nodiscard]] glm::mat4 GetProjectionMatrix() const { return m_projection; }

    // Getters
    [[nodiscard]] glm::vec3 GetPosition() const { return m_position; }
    [[nodiscard]] glm::vec3 GetFront() const { return m_front; }
    [[nodiscard]] glm::vec3 GetUp() const { return m_up; }
    [[nodiscard]] glm::vec3 GetRight() const { return m_right; }

    // Update aspect ratio (useful for window resize)
    void UpdateAspectRatio(float aspectRatio);

private:
    // Camera attributes
    glm::vec3 m_position;
    glm::vec3 m_front;
    glm::vec3 m_up;
    glm::vec3 m_right;
    glm::vec3 m_worldUp;

    // Euler angles
    float m_pitch;
    float m_yaw;

    // Projection
    ProjectionMode m_mode;
    glm::mat4 m_projection;

    // Perspective params
    float m_fov;
    float m_aspectRatio;
    float m_nearPlane;
    float m_farPlane;

    // Orthographic params
    float m_orthoLeft, m_orthoRight, m_orthoBottom, m_orthoTop;
    float m_orthoNear, m_orthoFar;

    void UpdateCameraVectors();
};
