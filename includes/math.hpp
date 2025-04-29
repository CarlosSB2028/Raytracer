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
    class Vector3D
    {
    private:
        double x;
        double y;
        double z;
    public:
        Vector3D();
        Vector3D(double x, double y, double z);
        ~Vector3D();
        double length();
        double dot(const Vector3D& other) const;
        double getX() const;
        double getY() const;
        double getZ() const;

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
    };

    class Point3D
    {
    private:
        double x;
        double y;
        double z;
    public:
        Point3D();
        Point3D(double x, double y, double z);
        ~Point3D();
        double getX() const;
        double getY() const;
        double getZ() const;

        Point3D operator+(const Vector3D& vector) const;
        Point3D& operator+=(const Vector3D& vector);
        Point3D operator-(const Vector3D& vector) const;
        Point3D& operator-=(const Vector3D& vector);
        Vector3D operator-(const Point3D& other) const;
        Vector3D operator+(const Point3D& other) const;
    };

    class Matrix
    {
    private:
        std::vector<std::vector<double>> data;
        size_t rows;
        size_t cols;
    public:
        Matrix();
        Matrix(size_t rows, size_t cols);
        Matrix(size_t rows, size_t cols, double defaultValue);
        Matrix(const std::vector<std::vector<double>> &data);
        ~Matrix();

        double get(size_t row, size_t col) const;
        void set(size_t row, size_t col, double value);
        size_t getRows() const;
        size_t getCols() const;

        Matrix transpose() const;
        double determinant() const;
        Matrix inverse() const;
        static Matrix identity(size_t size);

        Vector3D multiply(const Vector3D& vec) const;

        Point3D multiply(const Point3D& point) const;

        Matrix operator+(const Matrix& other) const;
        Matrix& operator+=(const Matrix& other);
        Matrix operator-(const Matrix& other) const;
        Matrix& operator-=(const Matrix& other);
        Matrix operator*(const Matrix& other) const;
        Matrix& operator*=(const Matrix& other);
        Matrix operator*(double scalar) const;
        Matrix& operator*=(double scalar);
    };

    class Ray
    {
    private:
        Math::Point3D origin;
        Math::Vector3D direction;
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
}
#endif // MATH_HPP