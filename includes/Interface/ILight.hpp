// Copyright 2025 <Epitech>
/*
** EPITECH PROJECT, 2025
** B-OOP-400 Raytracer
** File description:
** Lights Interface
*/

#ifndef ILIGHTS_HPP
#define ILIGHTS_HPP

#include <memory>
#include "../../src/math/Math.hpp"
#include "../Color.hpp"
#include "./IPrimitive.hpp"

class Lighting {
   public:
    Color color;
    float intensity;
};

class ILight {
   public:
    virtual ~ILight() = default;

    // Pure virtual function to get the color of the point after light
    // application
    virtual Lighting applyLight(const Math::Point3D &point,
        const Math::Vector3D &normal, const Math::Point3D &viewPos,
        Lighting color,
        const std::vector<std::shared_ptr<IPrimitive>> &primitives) const = 0;
    virtual std::unique_ptr<ILight> clone() const = 0;
};

#endif /* !ILIGHTS_HPP */
