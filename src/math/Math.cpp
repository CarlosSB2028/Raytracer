// Copyright 2025 <Epitech>
/*
** EPITECH PROJECT, 2025
** B-OOP-400 Raytracer
** File description:
** Complete math classes implementations
*/

#include "./Math.hpp"
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>
#include "../Exceptions/RayTracerException.hpp"

namespace Math {
    Vector3D::Vector3D() noexcept : x(0), y(0), z(0) {}
    Vector3D::Vector3D(double x, double y, double z) noexcept : x(x), y(y), z(z) {}
    Vector3D::~Vector3D() noexcept = default;

    double Vector3D::length() const noexcept { return std::sqrt(length_squared()); }

    double Vector3D::length_squared() const noexcept {
      return x * x + y * y + z * z;
    }

    double Vector3D::dot(const Vector3D &other) const noexcept {
      return x * other.x + y * other.y + z * other.z;
    }

    Vector3D Vector3D::cross(const Vector3D &other) const noexcept {
      return Vector3D(y * other.z - z * other.y, z * other.x - x * other.z,
                      x * other.y - y * other.x);
    }

    Vector3D Vector3D::normalized() const {
      const double len = length();
      if (len < std::numeric_limits<double>::epsilon()) {
        throw std::runtime_error("Cannot normalize a zero-length vector");
      }
      return *this / len;
    }

    Vector3D Vector3D::operator-() const noexcept { return Vector3D(-x, -y, -z); }

    Vector3D Vector3D::operator+(const Vector3D &other) const noexcept {
      return Vector3D(x + other.x, y + other.y, z + other.z);
    }

    Vector3D &Vector3D::operator+=(const Vector3D &other) noexcept {
      x += other.x;
      y += other.y;
      z += other.z;
      return *this;
    }

    Vector3D Vector3D::operator-(const Vector3D &other) const noexcept {
      return Vector3D(x - other.x, y - other.y, z - other.z);
    }

    Vector3D &Vector3D::operator-=(const Vector3D &other) noexcept {
      x -= other.x;
      y -= other.y;
      z -= other.z;
      return *this;
    }

    Vector3D Vector3D::operator*(const Vector3D &other) const noexcept {
      return Vector3D(x * other.x, y * other.y, z * other.z);
    }

    Vector3D &Vector3D::operator*=(const Vector3D &other) noexcept {
      x *= other.x;
      y *= other.y;
      z *= other.z;
      return *this;
    }

    Vector3D Vector3D::operator/(const Vector3D &other) const {
      if (other.x == 0 || other.y == 0 || other.z == 0) {
        throw std::runtime_error("Vector3D division by zero");
      }
      return Vector3D(x / other.x, y / other.y, z / other.z);
    }

    Vector3D &Vector3D::operator/=(const Vector3D &other) {
      if (other.x == 0 || other.y == 0 || other.z == 0) {
        throw std::runtime_error("Vector3D division by zero");
      }
      x /= other.x;
      y /= other.y;
      z /= other.z;
      return *this;
    }

    Vector3D Vector3D::operator*(double scalar) const noexcept {
      return Vector3D(x * scalar, y * scalar, z * scalar);
    }

    Vector3D &Vector3D::operator*=(double scalar) noexcept {
      x *= scalar;
      y *= scalar;
      z *= scalar;
      return *this;
    }

    Vector3D Vector3D::operator/(double scalar) const {
      if (scalar == 0) {
        throw std::runtime_error("Vector3D division by zero");
      }
      return *this * (1.0 / scalar);
    }

    Vector3D &Vector3D::operator/=(double scalar) {
      if (scalar == 0) {
        throw std::runtime_error("Vector3D division by zero");
      }
      x /= scalar;
      y /= scalar;
      z /= scalar;
      return *this;
    }

    bool Vector3D::operator==(const Vector3D &other) const noexcept {
      const double epsilon = std::numeric_limits<double>::epsilon();
      return std::abs(x - other.x) < epsilon && std::abs(y - other.y) < epsilon &&
             std::abs(z - other.z) < epsilon;
    }

    Point2D::Point2D() noexcept : u(0), v(0) {}
    Point2D::Point2D(double u, double v) noexcept : u(u), v(v) {}
    Point2D::~Point2D() noexcept = default;

    double Point2D::distance_to(const Point2D& other) const noexcept {
        double du = u - other.u;
        double dv = v - other.v;
        return std::sqrt(du * du + dv * dv);
    }

    bool Point2D::operator==(const Point2D& other) const noexcept {
        const double epsilon = std::numeric_limits<double>::epsilon();
        return std::abs(u - other.u) < epsilon &&
                std::abs(v - other.v) < epsilon;
    }

    Point3D::Point3D() noexcept : x(0), y(0), z(0) {}
    Point3D::Point3D(double x, double y, double z) noexcept : x(x), y(y), z(z) {}
    Point3D::~Point3D() noexcept = default;

    double Point3D::distance_to(const Point3D &other) const noexcept {
      return (*this - other).length();
    }

    double Point3D::distance_squared(const Point3D &other) const noexcept {
      return (*this - other).length_squared();
    }

    Point3D Point3D::operator+(const Vector3D &vector) const noexcept {
      return Point3D(x + vector.x, y + vector.y, z + vector.z);
    }

    Point3D &Point3D::operator+=(const Vector3D &vector) noexcept {
      x += vector.x;
      y += vector.y;
      z += vector.z;
      return *this;
    }

    bool Point3D::operator==(const Point3D &other) const noexcept {
      const double epsilon = std::numeric_limits<double>::epsilon();
      return std::abs(x - other.x) < epsilon && std::abs(y - other.y) < epsilon &&
             std::abs(z - other.z) < epsilon;
    }

    Vector3D Point3D::operator-(const Point3D &other) const noexcept {
      return Vector3D(x - other.x, y - other.y, z - other.z);
    }

    Ray::Ray() noexcept : origin(), direction() {}
    Ray::Ray(const Point3D &origin, const Vector3D &direction) noexcept
        : origin(origin), direction(direction) {}
    Ray::~Ray() noexcept = default;

    const Point3D &Ray::getOrigin() const noexcept { return origin; }
    const Vector3D &Ray::getDirection() const noexcept { return direction; }

    void Ray::setOrigin(const Point3D &newOrigin) noexcept { origin = newOrigin; }
    void Ray::setDirection(const Vector3D &newDirection) noexcept {
      direction = newDirection;
    }

    Point3D Ray::at(double t) const noexcept { return origin + direction * t; }
} // namespace Math