/*
** EPITECH PROJECT, 2025
** RayTracerProject
** File description:
** Camera
*/

#include "./Camera.hpp"
#include <iostream>

Camera::Camera()
    : origin(0, 0, 0),
      rotation(0, 0, 0),
      fov(90),
      resolutionWidth(1920),
      resolutionHeight(1080) {
    updateScreen();
}

Camera::~Camera() {
}

void Camera::updateScreen() {
    if (resolutionWidth <= 0 || resolutionHeight <= 0) {
        throw std::runtime_error("Invalid resolution");
    }
    if (fov <= 0 || fov >= 180) {
        throw std::runtime_error("Invalid FOV");
    }

    double aspectRatio = (double)resolutionWidth / resolutionHeight;
    double fovRad = fov * M_PI / 180.0;

    // Calculate screen dimensions at a fixed distance (1 unit away)
    double screenHeight = 2.0 * tan(fovRad / 2.0);
    double screenWidth = screenHeight * aspectRatio;

    // Viewplane in camera space (looking down negative Z-axis)
    Math::Point3D localOrigin(
        -screenWidth / 2, screenHeight / 2, -1);  // Top-left corner
    Math::Vector3D right(screenWidth, 0, 0);      // Horizontal vector
    Math::Vector3D down(0, -screenHeight, 0);     // Vertical vector (downward)

    // Create camera-to-world transformation matrix (Rotation + Translation)
    Math::Matrix4x4 camToWorld = 
        Math::Matrix4x4::Translation(origin.x, origin.y, origin.z) *
        Math::Matrix4x4::Rotation(rotation.x, rotation.y, rotation.z);

    // Transform screen to world space
    screen = Rectangle3D();
    screen.origin = camToWorld.transformPoint(localOrigin);
    screen.bottom_side = camToWorld.transformVector(right);
    screen.left_side = camToWorld.transformVector(down);
}

void Camera::setPosition(const Math::Point3D& pos)
{
    origin = pos;
    updateScreen();
}

void Camera::setRotation(const Math::Vector3D &rot) {
    rotation = rot;
    updateScreen();
}

void Camera::setFov(int newFov) {
    fov = newFov;
    updateScreen();
}

void Camera::setResolution(int width, int height) {
    resolutionWidth = width;
    resolutionHeight = height;
    updateScreen();
}

std::pair<int, int> Camera::getResolution() const {
    return {resolutionWidth, resolutionHeight};
}

Math::Point3D Camera::getPosition() const {
    return origin;
}

Math::Ray Camera::ray(double u, double v) const {
    // Compute point on the screen at (u, v)
    Math::Point3D pointOnScreen = screen.pointAt(u, v);
    // Compute direction from camera position to the screen point
    Math::Vector3D direction = pointOnScreen - origin;
    // Normalize the direction
    double length = direction.length();
    if (length == 0)
        throw std::runtime_error("Zero-length direction vector");
    direction = direction / length;
    return Math::Ray(origin, direction);
}
