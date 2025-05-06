// Copyright 2025 <Epitech>
/*
** EPITECH PROJECT, 2025
** B-OOP-400 Raytracer
** File description:
** Camera class
*/

#pragma once

#include "math.hpp"
#include "screen.hpp"
#include "Matrix4x4.hpp"

class Camera {
  private:
    Math::Point3D origin;       // Camera position
    Math::Vector3D rotation;      // Camera rotation (pitch, yaw, roll)
    Rectangle3D screen;           // Screen rectangle
    int fov;                      // Field of view
    int resolutionWidth;          // Screen resolution width
    int resolutionHeight;         // Screen resolution height

  public:
    Camera()
        : origin(0, 0, 0), rotation(0, 0, 0), fov(90), resolutionWidth(1920), resolutionHeight(1080)
    {
        updateScreen();
    }

    ~Camera();
    void updateScreen()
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

    void setPosition(const Math::Point3D& pos) { origin = pos; }
    void setRotation(const Math::Vector3D& rot) { rotation = rot; }
    void setFov(int newFov) { fov = newFov; }
    void setResolution(int width, int height)
    {
        resolutionWidth = width;
        resolutionHeight = height;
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
};