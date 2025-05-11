/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** PrimitiveGroup
*/

#include "../includes/PrimitiveGroup.hpp"
#include "../includes/Color.hpp"
#include <iostream>

hitData PrimitiveGroup::hits(const Math::Ray &ray) const {
    hitData closestHit;
    closestHit.distance = -1;

    for (const auto &primitive : _primitives) {
        hitData currentHit = primitive->hits(ray);
        if (currentHit.distance != -1 && (closestHit.distance == -1 || currentHit.distance < closestHit.distance)) {
            closestHit = currentHit; // Copie tous les champs (distance, intersection, normal)
        }
    }
    return closestHit;
}

void PrimitiveGroup::add(std::shared_ptr<IPrimitive> primitive)
{
    _primitives.push_back(std::move(primitive));
}

const std::vector<std::shared_ptr<IPrimitive>>& PrimitiveGroup::getPrimitives() const
{
    return _primitives;
}

std::shared_ptr<IMaterial> PrimitiveGroup::getMaterial() const {
    return nullptr;
}