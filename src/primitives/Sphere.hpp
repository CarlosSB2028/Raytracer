/*
** EPITECH PROJECT, 2025
** sphere.hpp
** File description:
** _
*/

#ifndef RAYTRACER_SPHERE_H
#define RAYTRACER_SPHERE_H

#include "../../includes/Interface/IMaterial.hpp"
#include "../../includes/Interface/IPrimitive.hpp"
#include "../math/Math.hpp"

class Sphere : public IPrimitive {
   public:
    Sphere(const Math::Vector3D &position, int radius,
        std::shared_ptr<IMaterial> material);
    Sphere(const Sphere &) = default;
    Sphere &operator=(const Sphere &) = default;

    hitData hits(const Math::Ray &ray) const override;
    std::shared_ptr<IMaterial> getMaterial() const;
    Math::Vector3D getPosition() const;
    double getRadius() const;

   private:
    Math::Vector3D _center;
    double _radius;
    std::shared_ptr<IMaterial> _material;
};

#endif
