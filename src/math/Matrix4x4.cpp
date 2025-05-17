/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Matrix4x4
*/

#include "./Matrix4x4.hpp"
#include <cmath>

namespace Math {

Matrix4x4::Matrix4x4() {
  for (int i = 0; i < 4; ++i)
    for (int j = 0; j < 4; ++j)
      m[i][j] = (i == j) ? 1.0 : 0.0;
}

Matrix4x4 Matrix4x4::Identity() {
  return Matrix4x4();
}

Matrix4x4 Matrix4x4::Translation(double x, double y, double z) {
  Matrix4x4 mat = Identity();
  mat.m[0][3] = x;
  mat.m[1][3] = y;
  mat.m[2][3] = z;
  return mat;
}

Matrix4x4 Matrix4x4::Rotation(double x, double y, double z) {
  Matrix4x4 rx = Identity();
  rx.m[1][1] = cos(x); rx.m[1][2] = -sin(x);
  rx.m[2][1] = sin(x); rx.m[2][2] = cos(x);

  Matrix4x4 ry = Identity();
  ry.m[0][0] = cos(y); ry.m[0][2] = sin(y);
  ry.m[2][0] = -sin(y); ry.m[2][2] = cos(y);

  Matrix4x4 rz = Identity();
  rz.m[0][0] = cos(z); rz.m[0][1] = -sin(z);
  rz.m[1][0] = sin(z); rz.m[1][1] = cos(z);

  return rz * ry * rx;
}

Matrix4x4 Matrix4x4::Scaling(double x, double y, double z) {
  Matrix4x4 mat = Identity();
  mat.m[0][0] = x;
  mat.m[1][1] = y;
  mat.m[2][2] = z;
  return mat;
}

Matrix4x4 Matrix4x4::Shear(double xy, double xz, double yx, double yz, double zx, double zy) {
  Matrix4x4 mat = Identity();
  mat.m[0][1] = xy; mat.m[0][2] = xz;
  mat.m[1][0] = yx; mat.m[1][2] = yz;
  mat.m[2][0] = zx; mat.m[2][1] = zy;
  return mat;
}

Matrix4x4 Matrix4x4::applyTransformations(double sx, double sy, double sz,double rx, double ry, double rz,
                                          double tx, double ty, double tz, double xy, double xz, double yx,
                                          double yz, double zx, double zy) {
  return Translation(tx, ty, tz) * Rotation(rx, ry, rz) * Scaling(sx, sy, sz) * Shear(xy, xz, yx, yz, zx, zy);
}

// Transformation d'un point
Point3D Matrix4x4::transformPoint(const Point3D& p) const {
    return {m[0][0] * p.x + m[0][1] * p.y + m[0][2] * p.z + m[0][3],
            m[1][0] * p.x + m[1][1] * p.y + m[1][2] * p.z + m[1][3],
            m[2][0] * p.x + m[2][1] * p.y + m[2][2] * p.z + m[2][3]};
}

// Transformation d'un vecteur
Vector3D Matrix4x4::transformVector(const Vector3D& v) const {
    return {m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z,
            m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z,
            m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z};
}

// Inversion de la matrice (pour une matrice de transformation uniquement)
Matrix4x4 Matrix4x4::inverse() const {
    Matrix4x4 inv = *this;

    // Simple inversion pour une matrice de transformation 3D
    inv.m[0][3] = -m[0][3];
    inv.m[1][3] = -m[1][3];
    inv.m[2][3] = -m[2][3];

    return inv;
}

Matrix4x4 Matrix4x4::operator*(const Matrix4x4& other) const {
    Matrix4x4 result;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            result.m[i][j] = m[i][0] * other.m[0][j] +
                             m[i][1] * other.m[1][j] +
                             m[i][2] * other.m[2][j] +
                             m[i][3] * other.m[3][j];
        }
    }
    return result;
}
} // namespace Math
