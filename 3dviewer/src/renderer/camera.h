#pragma once
#include "core/common.h"

class Camera {
public:
    Camera(Vec3 position = Vec3(0.0f, 0.0f, 5.0f),
           Vec3 up = Vec3(0.0f, 1.0f, 0.0f),
           float yaw = -90.0f,
           float pitch = 0.0f);

    Mat4 getViewMatrix() const;
    Mat4 getProjectionMatrix(float aspectRatio) const;

    void processKeyboard(int direction, float deltaTime);
    void processMouseMovement(float xoffset, float yoffset, bool constrainPitch = true);
    void processMouseScroll(float yoffset);
    void focusOnPoint(const Vec3& point, float distance);

    Vec3 getPosition() const { return position; }
    Vec3 getFront() const { return front; }
    float getZoom() const { return zoom; }

    void setPosition(const Vec3& pos) { position = pos; }
    void setTarget(const Vec3& target);

private:
    void updateCameraVectors();

    Vec3 position;
    Vec3 front;
    Vec3 up;
    Vec3 right;
    Vec3 worldUp;

    float yaw;
    float pitch;

    float movementSpeed;
    float mouseSensitivity;
    float zoom;

    float nearPlane;
    float farPlane;
    float fov;
};