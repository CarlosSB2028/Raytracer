/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** GroupPrimitive
*/

#include "../includes/GroupPrimitive.hpp"
#include "../includes/Color.hpp"
#include <iostream>

hitData GroupPrimitive::hits(const Math::Ray &ray) const
{
    hitData closestHit;
    closestHit.distance = -1;
    double newDistance = -1;

    for (const auto &primitive : _primitives) {
        newDistance = primitive->hits(ray).distance;
        if (newDistance != -1 && (closestHit.distance == -1 || newDistance < closestHit.distance)) {
            closestHit.distance = newDistance;
            closestHit.intersection = primitive->hits(ray).intersection;
        }
    }
    return closestHit;
}

Color GroupPrimitive::getColor() const
{
    if (_primitives.empty()) {
        return {0, 0, 0};
    }
    return _primitives[0]->getColor();
}

void GroupPrimitive::addPrimitive(std::unique_ptr<IPrimitive> primitive)
{
    _primitives.push_back(std::move(primitive));
}