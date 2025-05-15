/*
** EPITECH PROJECT, 2025
** Fractal.hpp
** File description:
** _
*/

#ifndef FRACTAL_HPP
#define FRACTAL_HPP

#include <memory>
#include <string>
#include "../../includes/Interface/IMaterial.hpp"
#include "../../includes/Interface/IPrimitive.hpp"
#include "../math/Math.hpp"

class Fractal : public IPrimitive {
   public:
    Fractal(std::shared_ptr<IMaterial> material);
    virtual ~Fractal() = default;

    hitData hits(const Math::Ray &ray) const override;
    std::shared_ptr<IMaterial> getMaterial() const override;

    virtual double distance(const Math::Point3D &point) const = 0;
    virtual Math::Vector3D normal(const Math::Point3D &point) const;

   protected:
    std::shared_ptr<IMaterial> _material;
    int _maxIterations = 300;
    double _bailout = 2.0;
    double _epsilon = 0.001;
};

#endif  // FRACTAL_HPP
