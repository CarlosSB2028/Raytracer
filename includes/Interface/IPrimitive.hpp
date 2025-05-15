// Copyright 2025 <Epitech>
/*
** EPITECH PROJECT, 2025
** B-OOP-400 Raytracer
** File description:
** Primitives Interface
*/

#ifndef IPRIMITIVE_HPP
#define IPRIMITIVE_HPP

#include <memory>
#include "../../src/math/Math.hpp"
#include "./IMaterial.hpp"

class IPrimitive;
class ILight;

struct hitData {
    double distance;
    Math::Point3D intersection;
    Math::Vector3D normal;
};

class IPrimitive {
   public:
    virtual ~IPrimitive() = default;
    virtual hitData hits(const Math::Ray &ray) const = 0;
    virtual std::shared_ptr<IMaterial> getMaterial() const = 0;
};

#endif
