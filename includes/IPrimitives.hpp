// Copyright 2025 <Epitech>
/*
** EPITECH PROJECT, 2025
** B-OOP-400 Raytracer
** File description:
** Primitives Interface
*/

#ifndef IPRIMITIVE_HPP
#define IPRIMITIVE_HPP

#include "Math.hpp"
#include <SFML/Graphics.hpp>

namespace RayTracer
{
    class IPrimitive
    {
    public:
        virtual ~IPrimitive() = default;
        // Method to check if a ray hits the shape
        virtual double hits(const Math::Ray &ray) const = 0;
        // Method to get the color of the shape
        virtual sf::Color getColor() const = 0;

    };
}
#endif