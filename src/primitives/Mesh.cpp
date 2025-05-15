/*
** EPITECH PROJECT, 2025
** Mesh.cpp
** File description:
** _
*/

#include "./Mesh.hpp"

Mesh::Mesh(std::shared_ptr<IMaterial> material) : _material(material) {
}

void Mesh::addTriangle(
    const Math::Point3D &v0, const Math::Point3D &v1, const Math::Point3D &v2) {
    auto triangle = std::make_shared<Triangle>(v0, v1, v2, _material);
    _triangles.add(triangle);
}

hitData Mesh::hits(const Math::Ray &ray) const {
    return _triangles.hits(ray);
}

std::shared_ptr<IMaterial> Mesh::getMaterial() const {
    return _material;
}

PrimitiveGroup Mesh::getTriangles() const {
    return _triangles;
}
