/*
** EPITECH PROJECT, 2025
** RayTracerProject
** File description:
** Camera
*/

#include "../includes/Camera.hpp"

Camera::Camera() : origin(0, 0, 0), rotation(0, 0, 0), fov(90), resolutionWidth(1920), resolutionHeight(1080)
{
    updateScreen();
}

Camera::~Camera()
{
}

void Camera::updateScreen()
{
    double aspectRatio = (double)resolutionWidth / resolutionHeight;
    double fovRad = fov * M_PI / 180.0;
    double height = 2.0 * tan(fovRad / 2.0);
    double width = height * aspectRatio;

    // Viewplane in camera space
    Math::Point3D localOrigin(-width/2, -height/2, -1);
    Math::Vector3D right(width, 0, 0);
    Math::Vector3D up(0, height, 0);

    // Camera to world matrix
    Math::Matrix4x4 camToWorld;
    camToWorld = camToWorld.fromRotationTranslation(rotation, origin);

    screen = Rectangle3D();
    screen.origin = camToWorld.transformPoint(localOrigin);
    screen.bottom_side = camToWorld.transformVector(right);
    screen.left_side = camToWorld.transformVector(up);
}

void Camera::setPosition(const Math::Point3D& pos)
{
    origin = pos;
    updateScreen();
}

void Camera::setRotation(const Math::Vector3D& rot)
{
    rotation = rot;
    updateScreen();
}

void Camera::setFov(int newFov)
{
    fov = newFov;
    updateScreen();
}

void Camera::setResolution(int width, int height)
{
    resolutionWidth = width;
    resolutionHeight = height;
    updateScreen();
}

std::pair<int, int> Camera::getResolution() const
{
    return { resolutionWidth, resolutionHeight };
}

Math::Ray Camera::ray(double u, double v) const

{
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
