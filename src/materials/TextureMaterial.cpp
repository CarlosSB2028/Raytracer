/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** TextureMaterial
*/

#include "./TextureMaterial.hpp"
#include <iostream>
#include <cmath>

TextureMaterial::TextureMaterial(const std::string& filepath)
    : _loaded(false)
{
    if (_texture.loadFromFile(filepath)) {
        _loaded = true;
        std::cout << "Texture loaded successfully: " << filepath << std::endl;
    } else {
        std::cerr << "Failed to load texture from file: " << filepath << std::endl;
    }
}

Color TextureMaterial::getColorAt(const Math::Point3D& point) const
{
    if (_loaded == false) {
        return Color(61, 74, 31);
    }
    Math::Vector3D dir(point.x, point.y, point.z);
    double length = dir.length();
    if (length < std::numeric_limits<double>::epsilon()) {
        return Color(255, 255, 255);
    }
    dir = dir / length;
    float u = 0.5f + (atan2(dir.z, dir.x) / (2.0f * M_PI));
    float v = 0.5f - (asin(dir.y) / M_PI);
    sf::Vector2u textureSize = _texture.getSize();
    unsigned int x = static_cast<unsigned int>(u * textureSize.x) % textureSize.x;
    unsigned int y = static_cast<unsigned int>(v * textureSize.y) % textureSize.y;
    sf::Color pixel = _texture.getPixel(x, y);
    return Color(pixel.r, pixel.g, pixel.b);
}
