/*
** EPITECH PROJECT, 2025
** Mesh.hpp
** File description:
** _
*/

#ifndef MESH_HPP
#define MESH_HPP

#include "../../includes/Interface/IMaterial.hpp"
#include "../../includes/Interface/IPrimitive.hpp"
#include "../primitives/PrimitiveGroup.hpp"
#include "../primitives/Triangle.hpp"

class Mesh : public IPrimitive {
   public:
    Mesh(std::shared_ptr<IMaterial> material);

    void addTriangle(const Math::Point3D &v0, const Math::Point3D &v1,
        const Math::Point3D &v2);
    hitData hits(const Math::Ray &ray) const override;
    std::shared_ptr<IMaterial> getMaterial() const override;
    PrimitiveGroup getTriangles() const;

   private:
    PrimitiveGroup _triangles;
    std::shared_ptr<IMaterial> _material;
};

#endif  // MESH_HPP
