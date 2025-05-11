/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Cylinder
*/

#ifndef CYLINDER_HPP
#define CYLINDER_HPP

#include "IPrimitive.hpp"
#include "IMaterial.hpp"
#include "Matrix4x4.hpp"
#include "Math.hpp"

class Cylinder : public IPrimitive {
    public:
        Cylinder(
            const Math::Point3D& base_center,
            const Math::Vector3D& axis,
            double radius,
            double height,
            std::shared_ptr<IMaterial> material
        );
        ~Cylinder() = default;

        hitData hits(const Math::Ray& ray) const override;
        std::shared_ptr<IMaterial> getMaterial() const override;

        // Transformations
        void rotate(const Math::Vector3D& rotation);
        void translate(const Math::Vector3D& translation);
        void scale(double factor);

    private:
        Math::Point3D _base_center;
        Math::Vector3D _axis;
        double _radius;
        double _height;
        std::shared_ptr<IMaterial> _material;
        Math::Matrix4x4 _transform;  // Matrice de transformation
        Math::Matrix4x4 _invTransform; // Matrice inverse (pour les intersections)

        // Méthodes internes
        void updateTransform();
};

#endif // CYLINDER_HPP