// Copyright 2025 <Epitech>
/*
** EPITECH PROJECT, 2025
** B-OOP-400 Raytracer
** File description:
** Lights Interface
*/

#ifndef ILIGHTS_HPP
#define ILIGHTS_HPP

#include "Math.hpp"
#include "Color.hpp"
#include <memory>

class ILight {
public:
    virtual ~ILight() = default;

    // Pure virtual function to get the color of the point after light application
    virtual Color applyLight(const Math::Point3D& point, Color color) const = 0;
    virtual std::unique_ptr<ILight> clone() const = 0;
};

#endif

