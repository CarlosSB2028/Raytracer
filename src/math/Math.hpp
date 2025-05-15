// Copyright 2025 <Epitech>
/*
** EPITECH PROJECT, 2025
** B-OOP-400 Raytracer
** File description:
** math classes definitions
*/

#ifndef MATH_HPP
#define MATH_HPP

#include <cmath>
#include <limits>
#include <stdexcept>

namespace Math {

inline double toRadians(double degrees) noexcept {
    return degrees * (M_PI / 180.0);
}

inline double toDegrees(double radians) noexcept {
    return radians * (180.0 / M_PI);
}

class Vector3D {
public:
  double x, y, z;

  Vector3D() noexcept;
  Vector3D(double x, double y, double z) noexcept;
  ~Vector3D() noexcept;

  double length() const noexcept;
  double length_squared() const noexcept;
  double dot(const Vector3D &other) const noexcept;
  Vector3D cross(const Vector3D &other) const noexcept;
  Vector3D normalized() const;

  Vector3D operator-() const noexcept;
  Vector3D operator+(const Vector3D &other) const noexcept;
  Vector3D &operator+=(const Vector3D &other) noexcept;
  Vector3D operator-(const Vector3D &other) const noexcept;
  Vector3D &operator-=(const Vector3D &other) noexcept;
  Vector3D operator*(const Vector3D &other) const noexcept;
  Vector3D &operator*=(const Vector3D &other) noexcept;
  Vector3D operator/(const Vector3D &other) const;
  Vector3D &operator/=(const Vector3D &other);
  Vector3D operator*(double scalar) const noexcept;
  Vector3D &operator*=(double scalar) noexcept;
  Vector3D operator/(double scalar) const;
  Vector3D &operator/=(double scalar);
  bool operator==(const Vector3D &other) const noexcept;
};

class Point2D {
public:
  double u, v;

  Point2D() noexcept;
  Point2D(double u, double v) noexcept;
  ~Point2D() noexcept;

  double distance_to(const Point2D& other) const noexcept;
  bool operator==(const Point2D& other) const noexcept;
};


class Point3D {
public:
  double x, y, z;

  Point3D() noexcept;
  Point3D(double x, double y, double z) noexcept;
  ~Point3D() noexcept;

  double distance_to(const Point3D &other) const noexcept;
  double distance_squared(const Point3D &other) const noexcept;

  Point3D operator+(const Vector3D &vector) const noexcept;
  Point3D &operator+=(const Vector3D &vector) noexcept;
  bool operator==(const Point3D &other) const noexcept;
  Vector3D operator-(const Point3D &other) const noexcept;
};

class Ray {
private:
  Point3D origin;
  Vector3D direction;

public:
  Ray() noexcept;
  Ray(const Point3D &origin, const Vector3D &direction) noexcept;
  ~Ray() noexcept;

  const Point3D &getOrigin() const noexcept;
  const Vector3D &getDirection() const noexcept;
  void setOrigin(const Point3D &origin) noexcept;
  void setDirection(const Vector3D &direction) noexcept;

  Point3D at(double t) const noexcept;
};

inline Vector3D reflect(const Vector3D &incident, const Vector3D &normal) {
  return incident - normal * (2 * incident.dot(normal));
}

} // namespace Math

#endif // MATH_HPP