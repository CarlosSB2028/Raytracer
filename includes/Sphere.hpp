/*
** EPITECH PROJECT, 2025
** sphere.hpp
** File description:
** _
*/

#ifndef RAYTRACER_SPHERE_H
    #define RAYTRACER_SPHERE_H

#include "./Math.hpp"

class Sphere {
  public:
    Math::Point3D center;
    double radius;

    Sphere(const Math::Point3D &center, double radius)
        : center(center), radius(radius)
    {}

    bool hits(const Math::Ray &ray) const
    {
        Math::Vector3D oc = ray.getOrigin() - center;

        double a = ray.getDirection().dot(ray.getDirection());
        double b = 2.0 * ray.getDirection().dot(oc);
        double c = oc.dot(oc) - radius * radius;

        double discriminant = b * b - 4 * a * c;

        // If discriminant is non-negative, the ray intersects
        return discriminant >= 0;
    }
};

#endif