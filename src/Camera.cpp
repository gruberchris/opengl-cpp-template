#include "engine/Camera.h"

Camera::Camera(float fov, float aspectRatio, float nearPlane, float farPlane)
    : m_position(0.0f, 0.0f, 3.0f),
      m_front(0.0f, 0.0f, -1.0f),
      m_up(0.0f, 1.0f, 0.0f),
      m_worldUp(0.0f, 1.0f, 0.0f),
      m_pitch(0.0f),
      m_yaw(-90.0f),
      m_mode(ProjectionMode::Perspective),
      m_fov(fov),
      m_aspectRatio(aspectRatio),
      m_nearPlane(nearPlane),
      m_farPlane(farPlane),
      m_orthoLeft(-1.0f), m_orthoRight(1.0f), m_orthoBottom(-1.0f), m_orthoTop(1.0f),
      m_orthoNear(-1.0f), m_orthoFar(1.0f) {
    
    UpdateCameraVectors();
    SetPerspective(fov, aspectRatio, nearPlane, farPlane);
}

void Camera::SetPerspective(float fov, float aspectRatio, float nearPlane, float farPlane) {
    m_mode = ProjectionMode::Perspective;
    m_fov = fov;
    m_aspectRatio = aspectRatio;
    m_nearPlane = nearPlane;
    m_farPlane = farPlane;
    m_projection = glm::perspective(glm::radians(fov), aspectRatio, nearPlane, farPlane);
}

void Camera::SetOrthographic(float left, float right, float bottom, float top, float nearPlane, float farPlane) {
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

void Camera::SetRotation(float pitch, float yaw) {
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

void Camera::UpdateAspectRatio(float aspectRatio) {
    if (m_mode == ProjectionMode::Perspective) {
        SetPerspective(m_fov, aspectRatio, m_nearPlane, m_farPlane);
    } else {
        // For orthographic, adjust based on aspect ratio
        float halfHeight = (m_orthoTop - m_orthoBottom) * 0.5f;
        float halfWidth = halfHeight * aspectRatio;
        SetOrthographic(-halfWidth, halfWidth, -halfHeight, halfHeight, m_orthoNear, m_orthoFar);
    }
}

void Camera::UpdateCameraVectors() {
    glm::vec3 front;
    front.x = cos(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
    front.y = sin(glm::radians(m_pitch));
    front.z = sin(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
    m_front = glm::normalize(front);

    m_right = glm::normalize(glm::cross(m_front, m_worldUp));
    m_up = glm::normalize(glm::cross(m_right, m_front));
}
