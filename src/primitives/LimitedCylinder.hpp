/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** LimitedCylinder
*/

#ifndef LIMITEDCYLINDER_HPP
#define LIMITEDCYLINDER_HPP

#include "../../includes/Interface/IMaterial.hpp"
#include "../../includes/Interface/IPrimitive.hpp"
#include "../math/Math.hpp"

class LimitedCylinder : public IPrimitive {
   public:
    LimitedCylinder(const Math::Point3D &base, const Math::Vector3D &axis,
        double radius, double height, std::shared_ptr<IMaterial> material);

    hitData hits(const Math::Ray &ray) const noexcept override;
    std::shared_ptr<IMaterial> getMaterial() const noexcept override;

   private:
    Math::Point3D m_base;
    Math::Vector3D m_axis;
    double m_radius;
    double m_radius_sq;  // Pré-calcul
    double m_height;
    std::shared_ptr<IMaterial> m_material;

    // Optimisations
    Math::Vector3D m_inv_axis;  // Pour calculs rapides
    double m_dot_threshold = 1e-6;
};

#endif
