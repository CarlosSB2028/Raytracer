/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Plane
*/

#ifndef PLANE_HPP
#define PLANE_HPP
#include "../../includes/Interface/IMaterial.hpp"
#include "../../includes/Interface/IPrimitive.hpp"

class Plane : public IPrimitive {
   public:
    Plane(const Math::Point3D &origin, const Math::Vector3D &normal,
        std::shared_ptr<IMaterial> material);
    Plane(const Plane &) = default;
    Plane &operator=(const Plane &) = default;
    hitData hits(const Math::Ray &ray) const override;
    std::shared_ptr<IMaterial> getMaterial() const;
    Math::Point3D getOrigin() const;
    Math::Vector3D getNormal() const;

   private:
    Math::Point3D _origin;
    Math::Vector3D _normal;
    std::shared_ptr<IMaterial> _material;
};

#endif  // PLANE_HPP
