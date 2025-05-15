/*
** EPITECH PROJECT, 2025
** Triangle.cpp
** File description:
** _
*/

#include "./Triangle.hpp"
#include <cmath>

Triangle::Triangle(const Math::Point3D &v0, const Math::Point3D &v1,
    const Math::Point3D &v2, std::shared_ptr<IMaterial> material)
    : _v0(v0), _v1(v1), _v2(v2), _material(material) {
    Math::Vector3D edge1 = _v1 - _v0;
    Math::Vector3D edge2 = _v2 - _v0;
    Math::Vector3D crossProduct = edge1.cross(edge2);

    double length = crossProduct.length();
    if (length < 1e-6) {
        _normal = Math::Vector3D(0, 1, 0);
    } else {
        _normal = crossProduct / length;
    }
}

hitData Triangle::hits(const Math::Ray &ray) const {
    hitData result;
    result.distance = -1;

    // Implementation of Möller–Trumbore algorithm for ray-triangle intersection
    Math::Vector3D edge1 = _v1 - _v0;
    Math::Vector3D edge2 = _v2 - _v0;
    Math::Vector3D h = ray.getDirection().cross(edge2);
    double a = edge1.dot(h);

    if (fabs(a) < 1e-6)
        return result;

    double f = 1.0 / a;
    Math::Vector3D s = ray.getOrigin() - _v0;
    double u = f * s.dot(h);

    if (u < 0.0 || u > 1.0)
        return result;

    Math::Vector3D q = s.cross(edge1);
    double v = f * ray.getDirection().dot(q);

    if (v < 0.0 || u + v > 1.0)
        return result;

    // Calculate intersection point
    double t = f * edge2.dot(q);

    if (t > 1e-6) {
        result.distance = t;
        result.intersection = ray.at(t);
        result.normal = _normal;
        return result;
    }

    return result;
}

std::shared_ptr<IMaterial> Triangle::getMaterial() const {
    return _material;
}
