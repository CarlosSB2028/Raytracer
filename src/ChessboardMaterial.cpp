/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** ChessboardMaterial
*/

#include "../includes/ChessboardMaterial.hpp"
#include <cmath>

ChessboardMaterial::ChessboardMaterial(Color color1, Color color2, float scale)
    : _color1(color1), _color2(color2), _scale(scale)
{
}

Color ChessboardMaterial::getColor() const
{
    return _color1;
}

Color ChessboardMaterial::getColorAt(const Math::Point3D& point) const {
    double coord1 = point.x * _scale;
    double coord2 = point.z * _scale;
    if (std::abs(point.z - std::floor(point.z)) < 0.01) {
        coord2 = point.y * _scale;
    }
    int tile1 = static_cast<int>(std::floor(coord1));
    int tile2 = static_cast<int>(std::floor(coord2));
    bool isWhiteSquare = ((tile1 + tile2) % 2) == 0;

    return isWhiteSquare ? _color1 : _color2;
}