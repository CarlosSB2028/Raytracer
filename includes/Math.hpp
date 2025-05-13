// Copyright 2025 <Epitech>
/*
** EPITECH PROJECT, 2025
** B-OOP-400 Raytracer
** File description:
** math classes definitions
*/

#ifndef MATH_HPP
#define MATH_HPP

#include <math.h>
#include <vector>
#include <stdexcept>

namespace Math {
    inline double toRadians(double degrees) {
        return degrees * (M_PI / 180.0);
    }
    class Vector3D
    {
    public:
        Vector3D();
        Vector3D(double x, double y, double z);
        ~Vector3D();
        double length() const;
        double dot(const Vector3D& other) const;
        Vector3D normalized() const;
        double x;
        double y;
        double z;

        Vector3D operator-() const;
        Vector3D operator+(const Vector3D& other) const;
        Vector3D& operator+=(const Vector3D& other);
        Vector3D operator-(const Vector3D& other) const;
        Vector3D& operator-=(const Vector3D& other);
        Vector3D operator*(const Vector3D& other) const;
        Vector3D& operator*=(const Vector3D& other);
        Vector3D operator/(const Vector3D& other) const;
        Vector3D& operator/=(const Vector3D& other);
        Vector3D operator*(double opps) const;
        Vector3D& operator*=(double opps);
        Vector3D operator/(double opps) const;
        Vector3D& operator/=(double opps);
        bool operator==(const Vector3D& other) const;
    };

    class Point3D
    {
    public:
        Point3D();
        Point3D(double x, double y, double z);
        ~Point3D();
        double x;
        double y;
        double z;

        bool operator==(const Point3D& other) const;
        Point3D operator+(const Vector3D& vector) const;
        Point3D& operator+=(const Vector3D& vector);
        Point3D operator-(const Vector3D& vector) const;
        Point3D& operator-=(const Vector3D& vector);
        Vector3D operator-(const Point3D& other) const;
        Vector3D operator+(const Point3D& other) const;
    };

    class Ray
    {
    private:
        Point3D origin;
        Vector3D direction;
    public:
        Ray() = default;
        Ray(const Point3D& origin, const Vector3D& direction)
            : origin(origin), direction(direction) {}
        ~Ray() = default;

        const Point3D& getOrigin() const {return origin;}
        const Vector3D& getDirection() const {return direction;}

        void setOrigin(const Point3D& origin) {this->origin = origin;}
        void setDirection(const Vector3D& direction) {this->direction = direction;}
    };
    inline Vector3D reflect(const Vector3D& incident, const Vector3D& normal) {
        return incident - normal * (2 * incident.dot(normal));
    }
}
#endif // MATH_HPP