/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** PerlinNoiseMaterial
*/

#include "../includes/PerlinNoiseMaterial.hpp"
#include <cmath>
#include <algorithm>

PerlinNoiseMaterial::PerlinNoiseMaterial(Color color1, Color color2, float scale, float turbulence)
    : _color1(color1), _color2(color2), _scale(scale), _turbulenceStrength(turbulence)
{
    initPermutationTable();
}

Color PerlinNoiseMaterial::getColor() const
{
    return _color1;
}

Color PerlinNoiseMaterial::getColorAt(const Math::Point3D& point) const
{
    float noiseValue = turbulence(
        point.x * _scale,
        point.y * _scale,
        point.z * _scale,
        _turbulenceStrength
    );

    noiseValue = (noiseValue + 1.0f) * 0.5f;
    Color result;
    result.r = static_cast<int>(_color1.r * (1.0f - noiseValue) + _color2.r * noiseValue);
    result.g = static_cast<int>(_color1.g * (1.0f - noiseValue) + _color2.g * noiseValue);
    result.b = static_cast<int>(_color1.b * (1.0f - noiseValue) + _color2.b * noiseValue);

    return result;
}

float PerlinNoiseMaterial::fade(float t) const
{
    return t * t * t * (t * (t * 6 - 15) + 10);
}

float PerlinNoiseMaterial::lerp(float t, float a, float b) const
{
    return a + t * (b - a);
}

float PerlinNoiseMaterial::grad(int hash, float x, float y, float z) const
{
    int h = hash & 15;
    float u = h < 8 ? x : y;
    float v = h < 4 ? y : h == 12 || h == 14 ? x : z;
    return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v);
}

float PerlinNoiseMaterial::noise(float x, float y, float z) const
{
    int X = static_cast<int>(std::floor(x)) & 255;
    int Y = static_cast<int>(std::floor(y)) & 255;
    int Z = static_cast<int>(std::floor(z)) & 255;

    x -= std::floor(x);
    y -= std::floor(y);
    z -= std::floor(z);

    float u = fade(x);
    float v = fade(y);
    float w = fade(z);

    int A = _permutation[X] + Y;
    int AA = _permutation[A] + Z;
    int AB = _permutation[A + 1] + Z;
    int B = _permutation[X + 1] + Y;
    int BA = _permutation[B] + Z;
    int BB = _permutation[B + 1] + Z;

    return lerp(w, lerp(v, lerp(u, grad(_permutation[AA], x, y, z),
                                   grad(_permutation[BA], x - 1, y, z)),
                           lerp(u, grad(_permutation[AB], x, y - 1, z),
                                   grad(_permutation[BB], x - 1, y - 1, z))),
                   lerp(v, lerp(u, grad(_permutation[AA + 1], x, y, z - 1),
                                   grad(_permutation[BA + 1], x - 1, y, z - 1)),
                           lerp(u, grad(_permutation[AB + 1], x, y - 1, z - 1),
                                   grad(_permutation[BB + 1], x - 1, y - 1, z - 1))));
}

float PerlinNoiseMaterial::turbulence(float x, float y, float z, float size) const
{
    float value = 0.0f;
    float initialSize = size;

    while (size >= 1) {
        value += noise(x / size, y / size, z / size) * size;
        size /= 2.0;
    }

    return value / initialSize;
}

void PerlinNoiseMaterial::initPermutationTable()
{
    std::array<int, 256> p;
    for (int i = 0; i < 256; i++) {
        p[i] = i;
    }
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(p.begin(), p.end(), g);
    for(int i = 0; i < 256; i++) {
        _permutation[i] = p[i];
        _permutation[i + 256] = p[i];
    }
}
