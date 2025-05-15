// Copyright 2025 <Epitech>
/*
** EPITECH PROJECT, 2025
** B-OOP-400 Raytracer
** File description:
** Cone Interface
*/

#ifndef CONE_HPP
#define CONE_HPP

#include "../../includes/Interface/IMaterial.hpp"
#include "../../includes/Interface/IPrimitive.hpp"
#include "../math/Math.hpp"

class Cone : public IPrimitive {
   public:
    Cone(const Math::Point3D &apex, const Math::Vector3D &axis, double angle,
        std::shared_ptr<IMaterial> material,
        double height = std::numeric_limits<double>::infinity());

    hitData hits(const Math::Ray &ray) const noexcept override;
    std::shared_ptr<IMaterial> getMaterial() const noexcept override;

   private:
    Math::Point3D m_apex;
    Math::Vector3D m_axis;
    double m_angle;
    double m_angle_cos_sq;  // Pré-calcul pour optimisation
    double m_height;        // Hauteur maximale
    std::shared_ptr<IMaterial> m_material;
};

#endif
