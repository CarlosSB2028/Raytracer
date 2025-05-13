// Copyright 2025 <Epitech>
/*
** EPITECH PROJECT, 2025
** B-OOP-400 Raytracer
** File description:
** Cone Interface
*/

#ifndef CONE_HPP
#define CONE_HPP

#include "IPrimitive.hpp"
#include "IMaterial.hpp"
#include "Math.hpp"

class Cone : public IPrimitive {
public:
    Cone(const Math::Point3D& apex, 
         const Math::Vector3D& axis,
         double angle,
         std::shared_ptr<IMaterial> material);

    hitData hits(const Math::Ray& ray) const noexcept override;
    std::shared_ptr<IMaterial> getMaterial() const noexcept override;

private:
    Math::Point3D m_apex;
    Math::Vector3D m_axis;
    double m_angle;
    double m_angle_cos_sq;  // Pré-calcul pour optimisation
    std::shared_ptr<IMaterial> m_material;
};

#endif
