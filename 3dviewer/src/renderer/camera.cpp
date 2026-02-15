#include "renderer/camera.h"

Camera::Camera(Vec3 position, Vec3 up, float yaw, float pitch)
    : position(position)
    , front(Vec3(0.0f, 0.0f, -1.0f))
    , up(up)
    , right(Vec3(0.0f))
    , worldUp(up)
    , yaw(yaw)
    , pitch(pitch)
    , movementSpeed(2.5f)
    , mouseSensitivity(0.1f)
    , zoom(45.0f)
    , nearPlane(0.1f)
    , farPlane(1000.0f)
    , fov(45.0f)
{
    updateCameraVectors();
}

Mat4 Camera::getViewMatrix() const {
    return glm::lookAt(position, position + front, up);
}

Mat4 Camera::getProjectionMatrix(float aspectRatio) const {
    return glm::perspective(glm::radians(zoom), aspectRatio, nearPlane, farPlane);
}

void Camera::processKeyboard(int direction, float deltaTime) {
    float velocity = movementSpeed * deltaTime;
    if (direction == 0)
        position += front * velocity;
    if (direction == 1)
        position -= front * velocity;
    if (direction == 2)
        position -= right * velocity;
    if (direction == 3)
        position += right * velocity;
    if (direction == 4)
        position += worldUp * velocity;
    if (direction == 5)
        position -= worldUp * velocity;
}

void Camera::processMouseMovement(float xoffset, float yoffset, bool constrainPitch) {
    xoffset *= mouseSensitivity;
    yoffset *= mouseSensitivity;

    yaw += xoffset;
    pitch += yoffset;

    if (constrainPitch) {
        if (pitch > 89.0f)
            pitch = 89.0f;
        if (pitch < -89.0f)
            pitch = -89.0f;
    }

    updateCameraVectors();
}

void Camera::processMouseScroll(float yoffset) {
    zoom -= yoffset;
    if (zoom < 1.0f)
        zoom = 1.0f;
    if (zoom > 90.0f)
        zoom = 90.0f;
}

void Camera::focusOnPoint(const Vec3& point, float distance) {
    position = point - front * distance;
}

void Camera::setTarget(const Vec3& target) {
    front = glm::normalize(target - position);
    pitch = glm::degrees(asin(front.y));
    yaw = glm::degrees(atan2(front.z, front.x));
    updateCameraVectors();
}

void Camera::updateCameraVectors() {
    Vec3 newFront;
    newFront.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    newFront.y = sin(glm::radians(pitch));
    newFront.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    front = glm::normalize(newFront);
    right = glm::normalize(glm::cross(front, worldUp));
    up = glm::normalize(glm::cross(right, front));
}