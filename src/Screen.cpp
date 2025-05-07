/*
** EPITECH PROJECT, 2025
** RayTracerProject
** File description:
** Screen
*/

#include "../includes/Screen.hpp"

Rectangle3D::Rectangle3D() : origin(0, 0, 0), bottom_side(1, 0, 0), left_side(0, 1, 0) {}
Rectangle3D::~Rectangle3D() {}

Math::Point3D Rectangle3D::pointAt(double u, double v) const
{
    if (u < 0 || u > 1 || v < 0 || v > 1) {
        throw std::out_of_range("u and v must be in the range [0, 1]");
    }
    return origin + (bottom_side * u) + (left_side * v);
}