// Copyright 2025 <Epitech>
/*
** EPITECH PROJECT, 2025
** B-OOP-400 Raytracer
** File description:
** Matrix4x4 class declaration
*/

#ifndef MATRIX4X4_HPP
#define MATRIX4X4_HPP

#include "Math.hpp"

namespace Math {

class Matrix4x4 {
   public:
    double m[4][4];

    Matrix4x4();
    static Matrix4x4 Identity();
    static Matrix4x4 Translation(double x, double y, double z);
    static Matrix4x4 Rotation(double x, double y, double z);
    static Matrix4x4 Scaling(double x, double y, double z);
    static Matrix4x4 Shear(double xy, double xz, double yx, double yz, double zx, double zy);

    static Matrix4x4 applyTransformations(double sx, double sy, double sz,
                                   double rx, double ry, double rz,
                                   double tx, double ty, double tz,
                                   double xy, double xz, double yx,
                                   double yz, double zx, double zy);

    Point3D transformPoint(const Point3D &p) const;
    Vector3D transformVector(const Vector3D &v) const;
    Matrix4x4 inverse() const;

    Matrix4x4 operator*(const Matrix4x4 &other) const;
};

} // namespace Math

#endif // MATRIX4X4_HPP
