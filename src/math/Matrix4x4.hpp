/*
** EPITECH PROJECT, 2025
** RayTracerProject
** File description:
** Matrix4x4
*/

#ifndef MATRIX4X4_HPP_
#define MATRIX4X4_HPP_

#include "Math.hpp"

namespace Math {
class Matrix4x4 {
   public:
    double m[4][4];

    // Identity matrix
    Matrix4x4();

    // Apply matrix to a point (homogeneous coords)
    Math::Point3D transformPoint(const Math::Point3D &p) const {
        double x = m[0][0] * p.x + m[0][1] * p.y + m[0][2] * p.z + m[0][3];
        double y = m[1][0] * p.x + m[1][1] * p.y + m[1][2] * p.z + m[1][3];
        double z = m[2][0] * p.x + m[2][1] * p.y + m[2][2] * p.z + m[2][3];
        return {x, y, z};
    }

    // Apply matrix to a vector (no translation)
    Math::Vector3D transformVector(const Math::Vector3D &v) const {
        double x = m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z;
        double y = m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z;
        double z = m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z;
        return {x, y, z};
    }

    Matrix4x4 fromRotationTranslation(
        const Math::Vector3D &rot, const Math::Point3D &pos) {
        double pitch = rot.x, yaw = rot.y, roll = rot.z;
        double cp = cos(pitch), sp = sin(pitch);
        double cy = cos(yaw), sy = sin(yaw);
        double cr = cos(roll), sr = sin(roll);

        Matrix4x4 mat;

        // Construct rotation matrix (Z * X * Y order)
        mat.m[0][0] = cy * cr;
        mat.m[0][1] = -cy * sr;
        mat.m[0][2] = sy;
        mat.m[1][0] = sp * sy * cr + cp * sr;
        mat.m[1][1] = -sp * sy * sr + cp * cr;
        mat.m[1][2] = -sp * cy;
        mat.m[2][0] = -cp * sy * cr + sp * sr;
        mat.m[2][1] = cp * sy * sr + sp * cr;
        mat.m[2][2] = cp * cy;

        // Translation
        mat.m[0][3] = pos.x;
        mat.m[1][3] = pos.y;
        mat.m[2][3] = pos.z;

        // Homogeneous coordinate
        mat.m[3][0] = 0;
        mat.m[3][1] = 0;
        mat.m[3][2] = 0;
        mat.m[3][3] = 1;

        return mat;
    }
};
}  // namespace Math

#endif /* !MATRIX4X4_HPP_ */
