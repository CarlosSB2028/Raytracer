/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Plane
*/

#ifndef PLANE_HPP
#define PLANE_HPP
#include "IPrimitive.hpp"

class Plane : public IPrimitive {
    public:
        Plane(const Math::Point3D &origin, const Math::Vector3D &normal, const Color &color);
        Plane(const Plane&) = default;
        Plane& operator=(const Plane&) = default;

        hitData hits(const Math::Ray &ray) const override;
        Color getColor() const override;
        Math::Point3D getOrigin() const;
        Math::Vector3D getNormal() const;
    private:
        Math::Point3D _origin;
        Math::Vector3D _normal;
        Color _color;

};

#endif // PLANE_HPP
