/*
** EPITECH PROJECT, 2025
** sphere.hpp
** File description:
** _
*/

#ifndef RAYTRACER_SPHERE_H
    #define RAYTRACER_SPHERE_H

#include "./Math.hpp"
#include "./IPrimitives.hpp"
#include "./Color.hpp"

class Sphere : public IPrimitive {
    public:
        Sphere(const Math::Vector3D& position, int radius, const Color& color);
        Sphere(const Sphere&) = default;
        Sphere& operator=(const Sphere&) = default;

        hitData hits(const Math::Ray &ray) const override;
        Color getColor() const override;
        Math::Vector3D getPosition() const;
        double getRadius() const;
    private:
        Math::Vector3D _center;
        double _radius;
        Color _color;
};

#endif