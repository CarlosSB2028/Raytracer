// Copyright 2025 <Epitech>
/*
** EPITECH PROJECT, 2025
** B-OOP-400 Raytracer
** File description:
** math classes implementations
*/

#include "../includes/math.hpp"
#include <cmath>

namespace Math {
    // Vector3D implementations
    Vector3D::Vector3D() : x(0), y(0), z(0) {}
    Vector3D::Vector3D(double x, double y, double z) : x(x), y(y), z(z) {}
    Vector3D::~Vector3D() {}
    double Vector3D::length() {
        return sqrt(x * x + y * y + z * z);
    }
    double Vector3D::dot(const Vector3D& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
    double Vector3D::getX() const { return x; }
    double Vector3D::getY() const { return y; }
    double Vector3D::getZ() const { return z; }

    Vector3D Vector3D::operator+(const Vector3D& other) const {
        return Vector3D(x + other.x, y + other.y, z + other.z);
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
    double Point3D::getX() const { return x; }
    double Point3D::getY() const { return y; }
    double Point3D::getZ() const { return z; }
    Point3D Point3D::operator+(const Vector3D& vector) const {
        return Point3D(x + vector.getX(), y + vector.getY(), z + vector.getZ());
    }
    Point3D& Point3D::operator+=(const Vector3D& vector) {
        x += vector.getX();
        y += vector.getY();
        z += vector.getZ();
        return *this;
    }
    Point3D Point3D::operator-(const Vector3D& vector) const {
        return Point3D(x - vector.getX(), y - vector.getY(), z - vector.getZ());
    }
    Point3D& Point3D::operator-=(const Vector3D& vector) {
        x -= vector.getX();
        y -= vector.getY();
        z -= vector.getZ();
        return *this;
    }
    Vector3D Point3D::operator-(const Point3D& other) const {
        return Vector3D(x - other.getX(), y - other.getY(), z - other.getZ());
    }
    Vector3D Point3D::operator+(const Point3D& other) const {
        return Vector3D(x + other.getX(), y + other.getY(), z + other.getZ());
    }

    // Matrix implementations
    Matrix::Matrix() : rows(0), cols(0) {}

    Matrix::Matrix(size_t rows, size_t cols) : rows(rows), cols(cols) {
        data.resize(rows, std::vector<double>(cols, 0.0));
    }

    Matrix::Matrix(size_t rows, size_t cols, double defaultValue) : rows(rows), cols(cols) {
        data.resize(rows, std::vector<double>(cols, defaultValue));
    }

    Matrix::Matrix(const std::vector<std::vector<double>> &data) : data(data) {
        rows = data.size();
        cols = rows > 0 ? data[0].size() : 0;
    }

    Matrix::~Matrix() {}

    double Matrix::get(size_t row, size_t col) const {
        if (row >= rows || col >= cols)
            throw std::out_of_range("Matrix indices out of range");
        return data[row][col];
    }

    void Matrix::set(size_t row, size_t col, double value) {
        if (row >= rows || col >= cols)
            throw std::out_of_range("Matrix indices out of range");
        data[row][col] = value;
    }

    size_t Matrix::getRows() const {
        return rows;
    }

    size_t Matrix::getCols() const {
        return cols;
    }

    Matrix Matrix::transpose() const {
        Matrix result(cols, rows);
        for (size_t i = 0; i < rows; i++) {
            for (size_t j = 0; j < cols; j++) {
                result.data[j][i] = data[i][j];
            }
        }
        return result;
    }

    double Matrix::determinant() const {
        if (rows != cols)
            throw std::runtime_error("Determinant can only be calculated for square matrices");
        if (rows == 1)
            return data[0][0];
        if (rows == 2)
            return data[0][0] * data[1][1] - data[0][1] * data[1][0];
        if (rows == 3) {
            return data[0][0] * (data[1][1] * data[2][2] - data[1][2] * data[2][1]) -
                   data[0][1] * (data[1][0] * data[2][2] - data[1][2] * data[2][0]) +
                   data[0][2] * (data[1][0] * data[2][1] - data[1][1] * data[2][0]);
        }
        double det = 0;
        for (size_t j = 0; j < cols; j++) {
            Matrix subMatrix(rows - 1, cols - 1);
            for (size_t i = 1; i < rows; i++) {
                size_t colIndex = 0;
                for (size_t k = 0; k < cols; k++) {
                    if (k != j) {
                        subMatrix.data[i - 1][colIndex++] = data[i][k];
                    }
                }
            }
            det += pow(-1, j) * data[0][j] * subMatrix.determinant();
        }
        return det;
    }

    Matrix Matrix::inverse() const {
        if (rows != cols)
            throw std::runtime_error("Only square matrices can be inverted");
        double det = determinant();
        if (fabs(det) < 1e-10)
            throw std::runtime_error("Matrix is not invertible (determinant is zero)");
        Matrix result(rows, cols);
        if (rows == 1) {
            result.data[0][0] = 1.0 / data[0][0];
            return result;
        }
        for (size_t i = 0; i < rows; i++) {
            for (size_t j = 0; j < cols; j++) {
                Matrix minor(rows - 1, cols - 1);
                for (size_t r = 0, mr = 0; r < rows; r++) {
                    if (r != i) {
                        for (size_t c = 0, mc = 0; c < cols; c++) {
                            if (c != j) {
                                minor.data[mr][mc] = data[r][c];
                                mc++;
                            }
                        }
                        mr++;
                    }
                }
                double cofactor = pow(-1.0, i + j) * minor.determinant();
                result.data[j][i] = cofactor / det;
            }
        }
        return result;
    }

    Matrix Matrix::identity(size_t size) {
        Matrix result(size, size, 0.0);
        for (size_t i = 0; i < size; i++) {
            result.data[i][i] = 1.0;
        }
        return result;
    }

    Vector3D Matrix::multiply(const Vector3D& vec) const {
        if (cols != 3)
            throw std::runtime_error("Matrix must have 3 columns to multiply with Vector3D");
        double x = data[0][0] * vec.getX() + data[0][1] * vec.getY() + data[0][2] * vec.getZ();
        double y = data[1][0] * vec.getX() + data[1][1] * vec.getY() + data[1][2] * vec.getZ();
        double z = data[2][0] * vec.getX() + data[2][1] * vec.getY() + data[2][2] * vec.getZ();
        return Vector3D(x, y, z);
    }

    Point3D Matrix::multiply(const Point3D& point) const {
        if (cols != 3)
            throw std::runtime_error("Matrix must have 3 columns to multiply with Point3D");
        double x = data[0][0] * point.getX() + data[0][1] * point.getY() + data[0][2] * point.getZ();
        double y = data[1][0] * point.getX() + data[1][1] * point.getY() + data[1][2] * point.getZ();
        double z = data[2][0] * point.getX() + data[2][1] * point.getY() + data[2][2] * point.getZ();
        return Point3D(x, y, z);
    }

    Matrix Matrix::operator+(const Matrix& other) const {
        if (rows != other.rows || cols != other.cols)
            throw std::runtime_error("Matrix dimensions must match for addition");
        Matrix result(rows, cols);
        for (size_t i = 0; i < rows; i++) {
            for (size_t j = 0; j < cols; j++) {
                result.data[i][j] = data[i][j] + other.data[i][j];
            }
        }
        return result;
    }

    Matrix& Matrix::operator+=(const Matrix& other) {
        if (rows != other.rows || cols != other.cols)
            throw std::runtime_error("Matrix dimensions must match for addition");
        for (size_t i = 0; i < rows; i++) {
            for (size_t j = 0; j < cols; j++) {
                data[i][j] += other.data[i][j];
            }
        }
        return *this;
    }

    Matrix Matrix::operator-(const Matrix& other) const {
        if (rows != other.rows || cols != other.cols)
            throw std::runtime_error("Matrix dimensions must match for subtraction");
        Matrix result(rows, cols);
        for (size_t i = 0; i < rows; i++) {
            for (size_t j = 0; j < cols; j++) {
                result.data[i][j] = data[i][j] - other.data[i][j];
            }
        }
        return result;
    }

    Matrix& Matrix::operator-=(const Matrix& other) {
        if (rows != other.rows || cols != other.cols)
            throw std::runtime_error("Matrix dimensions must match for subtraction");
        for (size_t i = 0; i < rows; i++) {
            for (size_t j = 0; j < cols; j++) {
                data[i][j] -= other.data[i][j];
            }
        }
        return *this;
    }

    Matrix Matrix::operator*(const Matrix& other) const {
        if (cols != other.rows)
            throw std::runtime_error("Matrix dimensions incompatible for multiplication");
        Matrix result(rows, other.cols, 0.0);
        for (size_t i = 0; i < rows; i++) {
            for (size_t j = 0; j < other.cols; j++) {
                for (size_t k = 0; k < cols; k++) {
                    result.data[i][j] += data[i][k] * other.data[k][j];
                }
            }
        }
        return result;
    }

    Matrix& Matrix::operator*=(const Matrix& other) {
        *this = *this * other;
        return *this;
    }

    Matrix Matrix::operator*(double scalar) const {
        Matrix result(rows, cols);
        for (size_t i = 0; i < rows; i++) {
            for (size_t j = 0; j < cols; j++) {
                result.data[i][j] = data[i][j] * scalar;
            }
        }
        return result;
    }

    Matrix& Matrix::operator*=(double scalar) {
        for (size_t i = 0; i < rows; i++) {
            for (size_t j = 0; j < cols; j++) {
                data[i][j] *= scalar;
            }
        }
        return *this;
    }


} // namespace Math