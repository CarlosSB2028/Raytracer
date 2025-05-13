/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Disk
*/

#ifndef DISK_HPP
#define DISK_HPP

#include "IPrimitive.hpp"
#include "IMaterial.hpp"
#include "Math.hpp"

class Disk : public IPrimitive {
    public:
        Disk(const Math::Point3D& center, const Math::Vector3D& normal, double radius, std::shared_ptr<IMaterial> material);

        hitData hits(const Math::Ray& ray) const override;
        std::shared_ptr<IMaterial> getMaterial() const override;

    private:
        Math::Point3D _center;
        Math::Vector3D _normal;
        double _radius;
        std::shared_ptr<IMaterial> _material;
};

#endif