/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Sphere
*/

#include "../includes/Sphere.hpp"

Sphere::Sphere(const Math::Vector3D& position, int radius, const Color& color)
    : _center(position), _radius(radius), _color(color)
{
}

double Sphere::hits(const Math::Ray &ray) const
{
    Math::Vector3D occ = Math::Vector3D(ray.getOrigin().x - _center.x, ray.getOrigin().y - _center.y, ray.getOrigin().z - _center.z);
    Math::Vector3D oc = Math::Vector3D(occ.x, occ.y, occ.z);
    double a = ray.getDirection().dot(ray.getDirection());
    double b = 2.0 * oc.dot(ray.getDirection());
    double c = oc.dot(oc) - _radius * _radius;
    double discriminant = b * b - 4 * a * c;

    if (discriminant < 0)
        return -1;
    else
        return (-b - sqrt(discriminant)) / (2.0 * a);
}

Color Sphere::getColor() const
{
    return _color;
}

Math::Vector3D Sphere::getPosition() const
{
    return _center;
}

double Sphere::getRadius() const
{
    return _radius;
}
