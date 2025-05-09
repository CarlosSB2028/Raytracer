/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Plane
*/

#include "../includes/Plane.hpp"

Plane::Plane(const Math::Point3D &origin, const Math::Vector3D &normal, const Color &color)
    : _origin(origin), _normal(normal), _color(color)
{
}

hitData Plane::hits(const Math::Ray &ray) const
{
    hitData data;
    data.distance = -1;
    double denom = _normal.dot(ray.getDirection());

    if (std::abs(denom) > 1e-7) {
        Math::Vector3D p0l0 = _origin - ray.getOrigin();
        data.distance = p0l0.dot(_normal) / denom;
    
        if (data.distance >= 0) {
            data.intersection = ray.getOrigin() + ray.getDirection() * data.distance;
        }
    }
    return data;
}

Color Plane::getColor() const
{
    return _color;
}

Math::Point3D Plane::getOrigin() const
{
    return _origin;
}

Math::Vector3D Plane::getNormal() const
{
    return _normal;
}