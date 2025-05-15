/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** PerlinNoiseMaterial
*/

#ifndef PERLINOISEMATERIAL_HPP_
    #define PERLINOISEMATERIAL_HPP_
    #include "../../includes/Interface/IMaterial.hpp"
    #include <array>
    #include <random>

class PerlinNoiseMaterial : public IMaterial {
    public:
        PerlinNoiseMaterial(Color color1 = Color(255, 255, 255),
                         Color color2 = Color(0, 0, 0),
                         float scale = 1.0f,
                         float turbulence = 1.0f);
        ~PerlinNoiseMaterial() = default;

        Color getColor() const override;
        Color getColorAt(const Math::Point3D& point) const override;
        MaterialType getType() const override { return PERLIN_NOISE; }

    private:
        float fade(float t) const;
        float lerp(float t, float a, float b) const;
        float grad(int hash, float x, float y, float z) const;
        float noise(float x, float y, float z) const;
        float turbulence(float x, float y, float z, float size) const;
        Color _color1;
        Color _color2;
        float _scale;
        float _turbulenceStrength;
        std::array<int, 512> _permutation;
        void initPermutationTable();
};

#endif /* !PERLINOISEMATERIAL_HPP_ */
