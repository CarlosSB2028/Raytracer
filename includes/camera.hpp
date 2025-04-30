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

class Camera {
  private:
    Math::Point3D origin;
    Rectangle3D screen;

  public:
    Camera()
    {
        this->origin = Math::Point3D(0, 0, 0);
    }

    ~Camera();

    Math::Ray ray(double u, double v) const
    {
        Math::Point3D point = screen.pointAt(u, v);
        Math::Vector3D direction = point - origin;
        return Math::Ray(origin, direction);
    }
};