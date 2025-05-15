/*
** EPITECH PROJECT, 2025
** Triangle.hpp
** File description:
** _
*/

#ifndef TRIANGLE_HPP
#define TRIANGLE_HPP

#include "../../includes/Interface/IMaterial.hpp"
#include "../../includes/Interface/IPrimitive.hpp"
#include "../math/Math.hpp"

class Triangle : public IPrimitive {
   public:
    Triangle(const Math::Point3D &v0, const Math::Point3D &v1,
        const Math::Point3D &v2, std::shared_ptr<IMaterial> material);

    hitData hits(const Math::Ray &ray) const override;
    std::shared_ptr<IMaterial> getMaterial() const override;

   private:
    Math::Point3D _v0, _v1, _v2;
    Math::Vector3D _normal;
    std::shared_ptr<IMaterial> _material;
};

#endif  // TRIANGLE_HPP
