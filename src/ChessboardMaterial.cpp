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
    return _color1; // Return the first color as base color
}

Color ChessboardMaterial::getColorAt(const Math::Point3D& point) const
{
    // Apply scaling to the point
    double x = point.x * _scale;
    double z = point.z * _scale;
    
    // Get integer positions (floor of coordinates)
    int ix = static_cast<int>(std::floor(x));
    int iz = static_cast<int>(std::floor(z));
    
    // Chessboard pattern logic: check if sum of x and z is even or odd
    // Alternative: (ix & 1) != (iz & 1) for bit-level check
    bool isWhiteSquare = (ix + iz) % 2 == 0;
    
    // Return appropriate color based on the pattern
    return isWhiteSquare ? _color1 : _color2;
}
