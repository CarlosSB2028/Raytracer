// Copyright 2025 <Epitech>
/*
** EPITECH PROJECT, 2025
** B-OOP-400 Raytracer
** File description:
** Camera class
*/

#pragma once

#include "Math.hpp"
#include "Screen.hpp"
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
    Camera();
    ~Camera();

    void updateScreen();
    void setPosition(const Math::Point3D& pos);
    void setRotation(const Math::Vector3D& rot);
    void setFov(int newFov);
    void setResolution(int width, int height);

    std::pair<int, int> getResolution() const;
    Math::Point3D getPosition() const;

    Math::Ray ray(double u, double v) const;
};