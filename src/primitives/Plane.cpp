/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Plane
*/

#include "./Plane.hpp"

Plane::Plane(const Math::Point3D &origin, const Math::Vector3D &normal,
    std::shared_ptr<IMaterial> material)
    : _origin(origin), _normal(normal), _material(material) {
    _normal = _normal.normalized();
}

hitData Plane::hits(const Math::Ray &ray) const {
    hitData data;
    data.distance = -1;
    double denom = _normal.dot(ray.getDirection());

    if (std::abs(denom) > 1e-7) {
        Math::Vector3D p0l0 = _origin - ray.getOrigin();
        data.distance = p0l0.dot(_normal) / denom;
        if (data.distance >= 0) {
            data.intersection =
                ray.getOrigin() + ray.getDirection() * data.distance;
        }
        data.normal = _normal;
    }
    return data;
}

std::shared_ptr<IMaterial> Plane::getMaterial() const {
    return _material;
}

Math::Point3D Plane::getOrigin() const {
    return _origin;
}

Math::Vector3D Plane::getNormal() const {
    return _normal;
}
