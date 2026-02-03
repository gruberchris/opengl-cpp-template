#include "engine/Camera.h"

Camera::Camera(float fov, float aspectRatio, float nearPlane, float farPlane)
    : m_position(0.0f, 0.0f, 3.0f),
      m_front(0.0f, 0.0f, -1.0f),
      m_up(0.0f, 1.0f, 0.0f),
      m_right(1.0f, 0.0f, 0.0f),
      m_worldUp(0.0f, 1.0f, 0.0f),
      m_pitch(0.0f),
      m_yaw(-90.0f),
      m_mode(ProjectionMode::Perspective),
      m_projection(1.0f),
      m_fov(fov),
      m_aspectRatio(aspectRatio),
      m_nearPlane(nearPlane),
      m_farPlane(farPlane),
      m_orthoLeft(-1.0f), m_orthoRight(1.0f), m_orthoBottom(-1.0f), m_orthoTop(1.0f),
      m_orthoNear(-1.0f), m_orthoFar(1.0f) {
    
    UpdateCameraVectors();
    SetPerspective(fov, aspectRatio, nearPlane, farPlane);
}

void Camera::SetPerspective(const float fov, const float aspectRatio, const float nearPlane, const float farPlane) {
    m_mode = ProjectionMode::Perspective;
    m_fov = fov;
    m_aspectRatio = aspectRatio;
    m_nearPlane = nearPlane;
    m_farPlane = farPlane;
    m_projection = glm::perspective(glm::radians(fov), aspectRatio, nearPlane, farPlane);
}

void Camera::SetOrthographic(const float left, const float right, const float bottom, const float top, const float nearPlane, const float farPlane) {
    m_mode = ProjectionMode::Orthographic;
    m_orthoLeft = left;
    m_orthoRight = right;
    m_orthoBottom = bottom;
    m_orthoTop = top;
    m_orthoNear = nearPlane;
    m_orthoFar = farPlane;
    m_projection = glm::ortho(left, right, bottom, top, nearPlane, farPlane);
}

void Camera::SetPosition(const glm::vec3& position) {
    m_position = position;
}

void Camera::SetRotation(const float pitch, const float yaw) {
    m_pitch = pitch;
    m_yaw = yaw;
    UpdateCameraVectors();
}

void Camera::LookAt(const glm::vec3& target, const glm::vec3& up) {
    m_front = glm::normalize(target - m_position);
    m_right = glm::normalize(glm::cross(m_front, up));
    m_up = glm::normalize(glm::cross(m_right, m_front));
}

glm::mat4 Camera::GetViewMatrix() const {
    return glm::lookAt(m_position, m_position + m_front, m_up);
}

void Camera::UpdateAspectRatio(const float aspectRatio) {
    if (m_mode == ProjectionMode::Perspective) {
        SetPerspective(m_fov, aspectRatio, m_nearPlane, m_farPlane);
    } else {
        // For orthographic, adjust based on aspect ratio
        const float halfHeight = (m_orthoTop - m_orthoBottom) * 0.5f;
        const float halfWidth = halfHeight * aspectRatio;
        SetOrthographic(-halfWidth, halfWidth, -halfHeight, halfHeight, m_orthoNear, m_orthoFar);
    }
}

void Camera::UpdateCameraVectors() {
    glm::vec3 front;
    front.x = glm::cos(glm::radians(m_yaw)) * glm::cos(glm::radians(m_pitch));
    front.y = glm::sin(glm::radians(m_pitch));
    front.z = glm::sin(glm::radians(m_yaw)) * glm::cos(glm::radians(m_pitch));
    m_front = glm::normalize(front);

    m_right = glm::normalize(glm::cross(m_front, m_worldUp));
    m_up = glm::normalize(glm::cross(m_right, m_front));
}
