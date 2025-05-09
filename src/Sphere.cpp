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

hitData Sphere::hits(const Math::Ray &ray) const
{
    Math::Vector3D occ = Math::Vector3D(ray.getOrigin().x - _center.x, ray.getOrigin().y - _center.y, ray.getOrigin().z - _center.z);
    Math::Vector3D oc = Math::Vector3D(occ.x, occ.y, occ.z);
    double a = ray.getDirection().dot(ray.getDirection());
    double b = 2.0 * oc.dot(ray.getDirection());
    double c = oc.dot(oc) - _radius * _radius;
    double discriminant = b * b - 4 * a * c;
    hitData data;
    data.distance = -1;

    if (discriminant < 0)
        return data;
    else {
        double sqrtDiscriminant = sqrt(discriminant);
        double t1 = (-b - sqrtDiscriminant) / (2.0 * a);
        double t2 = (-b + sqrtDiscriminant) / (2.0 * a);

        // Return the smallest positive solution > 0.1
        if (t1 > 0.1) {
            data.distance = t1;
        } else if (t2 > 0.1) {
            data.distance = t2;
        }

        if (data.distance > 0) {
            data.intersection = Math::Point3D(
                ray.getOrigin().x + data.distance * ray.getDirection().x,
                ray.getOrigin().y + data.distance * ray.getDirection().y,
                ray.getOrigin().z + data.distance * ray.getDirection().z
            );
        }
        return data;
    }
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
