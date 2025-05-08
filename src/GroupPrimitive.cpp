/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** GroupPrimitive
*/

#include "../includes/GroupPrimitive.hpp"
#include "../includes/Color.hpp"
#include <iostream>

double GroupPrimitive::hits(const Math::Ray &ray) const
{
    double closestDistance = -1;
    double newDistance = -1;

    for (const auto &primitive : _primitives) {
        newDistance = primitive.hits(ray);
        if (newDistance != -1 && (closestDistance == -1 || newDistance < closestDistance)) {
            closestDistance = newDistance;
        }
    }
    return closestDistance;
}

Color GroupPrimitive::getColor() const
{
    if (_primitives.empty()) {
        return {0, 0, 0};
    }
    return _primitives[0].getColor();
}

void GroupPrimitive::addPrimitive(const IPrimitive &primitive)
{
    _primitives.push_back(primitive);
}