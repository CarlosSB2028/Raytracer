/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** TextureMaterial
*/

#ifndef TEXTUREMATERIAL_HPP_
    #define TEXTUREMATERIAL_HPP_
    #include "IMaterial.hpp"
    #include <SFML/Graphics.hpp>
    #include <string>

class TextureMaterial : public IMaterial {
    public:
        TextureMaterial(const std::string& filepath);
        ~TextureMaterial() = default;
        
        Color getColor() const override { return Color(255, 255, 255); } // Default color
        Color getColorAt(const Math::Point3D& point) const override;
        MaterialType getType() const override { return TEXTURE_FILE; }
        
    private:
        sf::Image _texture;
        bool _loaded;
};

#endif /* !TEXTUREMATERIAL_HPP_ */
