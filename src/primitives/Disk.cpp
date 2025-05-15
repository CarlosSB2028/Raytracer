/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Disk
*/

#include "./Disk.hpp"
#include <cmath>

Disk::Disk(const Math::Point3D &center, const Math::Vector3D &normal,
    double radius, std::shared_ptr<IMaterial> material)
    : _center(center),
      _normal(normal.normalized()),
      _radius(radius),
      _material(material) {
}

hitData Disk::hits(const Math::Ray &ray) const {
    hitData result;
    result.distance = -1;

    double denom = _normal.dot(ray.getDirection());
    if (std::abs(denom) < 1e-6)
        return result;  // Rayon parallèle

    double t = (_center - ray.getOrigin()).dot(_normal) / denom;
    if (t < 0)
        return result;  // Derrière la caméra

    Math::Point3D intersection = ray.getOrigin() + ray.getDirection() * t;
    if ((intersection - _center).length() > _radius)
        return result;

    result.distance = t;
    result.intersection = intersection;
    result.normal = _normal;
    return result;
}

std::shared_ptr<IMaterial> Disk::getMaterial() const {
    return _material;
}
