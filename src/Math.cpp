// Copyright 2025 <Epitech>
/*
** EPITECH PROJECT, 2025
** B-OOP-400 Raytracer
** File description:
** math classes implementations
*/

#include "../includes/Math.hpp"
#include <cmath>
namespace Math {
    // Vector3D implementations
    Vector3D::Vector3D() : x(0), y(0), z(0) {}
    Vector3D::Vector3D(double x, double y, double z) : x(x), y(y), z(z) {}
    Vector3D::~Vector3D() {}
    double Vector3D::length() const {
        return sqrt(x * x + y * y + z * z);
    }
    double Vector3D::dot(const Vector3D& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
    Vector3D Vector3D::operator+(const Vector3D& other) const {
        return Vector3D(x + other.x, y + other.y, z + other.z);
    }
    Vector3D Vector3D::operator-() const {
        return Vector3D(-x, -y, -z);
    }
    Vector3D& Vector3D::operator+=(const Vector3D& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    Vector3D Vector3D::operator-(const Vector3D& other) const {
        return Vector3D(x - other.x, y - other.y, z - other.z);
    }
    Vector3D& Vector3D::operator-=(const Vector3D& other) {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }
    Vector3D Vector3D::operator*(const Vector3D& other) const {
        return Vector3D(x * other.x, y * other.y, z * other.z);
    }
    Vector3D Vector3D::normalized() const {
        double len = length();
        if (len == 0) throw std::runtime_error("Cannot normalize a zero-length vector");
        return Vector3D(x / len, y / len, z / len);
    }
    Vector3D& Vector3D::operator*=(const Vector3D& other) {
        x *= other.x;
        y *= other.y;
        z *= other.z;
        return *this;
    }
    Vector3D Vector3D::operator/(const Vector3D& other) const {
        return Vector3D(x / other.x, y / other.y, z / other.z);
    }
    Vector3D& Vector3D::operator/=(const Vector3D& other) {
        x /= other.x;
        y /= other.y;
        z /= other.z;
        return *this;
    }
    Vector3D Vector3D::operator*(double opps) const {
        return Vector3D(x * opps, y * opps, z * opps);
    }
    Vector3D& Vector3D::operator*=(double opps) {
        x *= opps;
        y *= opps;
        z *= opps;
        return *this;
    }
    Vector3D Vector3D::operator/(double opps) const {
        return Vector3D(x / opps, y / opps, z / opps);
    }
    bool Vector3D::operator==(const Vector3D& other) const {
        return x == other.x && y == other.y && z == other.z;
    }
    Vector3D& Vector3D::operator/=(double opps) {
        x /= opps;
        y /= opps;
        z /= opps;
        return *this;
    }
    // Point3D implementations
    Point3D::Point3D() : x(0), y(0), z(0) {}
    Point3D::Point3D(double x, double y, double z) : x(x), y(y), z(z) {}
    Point3D::~Point3D() {}
    Point3D Point3D::operator+(const Vector3D& vector) const {
        return Point3D(x + vector.x, y + vector.y, z + vector.z);
    }
    Point3D& Point3D::operator+=(const Vector3D& vector) {
        x += vector.x;
        y += vector.y;
        z += vector.z;
        return *this;
    }
    bool Point3D::operator==(const Point3D& other) const {
        return x == other.x && y == other.y && z == other.z;
    }
    Point3D Point3D::operator-(const Vector3D& vector) const {
        return Point3D(x - vector.x, y - vector.y, z - vector.z);
    }
    Point3D& Point3D::operator-=(const Vector3D& vector) {
        x -= vector.x;
        y -= vector.y;
        z -= vector.z;
        return *this;
    }
    Vector3D Point3D::operator-(const Point3D& other) const {
        return Vector3D(x - other.x, y - other.y, z - other.z);
    }
    Vector3D Point3D::operator+(const Point3D& other) const {
        return Vector3D(x + other.x, y + other.y, z + other.z);
    }
} // namespace Math