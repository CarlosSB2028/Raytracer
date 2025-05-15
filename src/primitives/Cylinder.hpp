/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Cylinder
*/

#ifndef CYLINDER_HPP
#define CYLINDER_HPP

#include "../../includes/Interface/IMaterial.hpp"
#include "../../includes/Interface/IPrimitive.hpp"
#include "../math/Math.hpp"

class Cylinder : public IPrimitive {
   public:
    Cylinder(const Math::Point3D &base, const Math::Vector3D &axis,
        double radius, std::shared_ptr<IMaterial> material, 
        double height);

    hitData hits(const Math::Ray &ray) const noexcept override;
    std::shared_ptr<IMaterial> getMaterial() const noexcept override;

   private:
    Math::Point3D m_base;
    Math::Vector3D m_axis;
    double m_radius;
    double m_radius_sq;
    double m_height; // Hauteur du cylindre (infini par défaut)
    std::shared_ptr<IMaterial> m_material;
};

#endif
