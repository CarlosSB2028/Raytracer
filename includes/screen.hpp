// Copyright 2025 <Epitech>
/*
** EPITECH PROJECT, 2025
** B-OOP-400 Raytracer
** File description:
** Screen class
*/

#pragma once

#include "math.hpp"

class Rectangle3D
{
public:
    Rectangle3D();
    ~Rectangle3D();
    Math::Point3D origin;
    Math::Vector3D bottom_side;
    Math::Vector3D left_side;

    Math::Point3D pointAt(double u, double v) const {
        return origin + (bottom_side * u) + (left_side * v);
    }
};