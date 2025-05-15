/*
** EPITECH PROJECT, 2025
** Fractal.cpp
** File description:
** _
*/

#include "./Fractal.hpp"

Fractal::Fractal(std::shared_ptr<IMaterial> material) : _material(material) {
}

hitData Fractal::hits(const Math::Ray &ray) const {
    hitData result;
    result.distance = -1;

    double t = 0.0;
    double minDistance = 1000.0;

    for (int i = 0; i < 100; i++) {
        Math::Point3D p = ray.at(t);

        double d = distance(p);
        minDistance = std::min(minDistance, d);

        if (d < _epsilon) {
            result.distance = t;
            result.intersection = p;
            result.normal = normal(p);
            break;
        }

        if (t > 1000.0)
            break;

        t += d;
    }

    return result;
}

Math::Vector3D Fractal::normal(const Math::Point3D &point) const {
    const double h = 0.001;

    double dx = distance(Math::Point3D(point.x + h, point.y, point.z)) -
                distance(Math::Point3D(point.x - h, point.y, point.z));
    double dy = distance(Math::Point3D(point.x, point.y + h, point.z)) -
                distance(Math::Point3D(point.x, point.y - h, point.z));
    double dz = distance(Math::Point3D(point.x, point.y, point.z + h)) -
                distance(Math::Point3D(point.x, point.y, point.z - h));

    return Math::Vector3D(dx, dy, dz).normalized();
}

std::shared_ptr<IMaterial> Fractal::getMaterial() const {
    return _material;
}
