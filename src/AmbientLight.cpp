/*
** EPITECH PROJECT, 2025
** RayTracerProject
** File description:
** AmbientLight
*/

#include "../includes/AmbientLight.hpp"

AmbientLight::AmbientLight()
{
    _intensity = 0.0f;
    _color = Color(255, 255, 255);
}

//maybe try _color * _intensity and then color * result?
Color AmbientLight::applyLight(const Math::Point3D& point, Color color) const
{
    // printf("AmbientLight::applyLight\n");
    // printf("Point: (%f, %f, %f)\n", point.x, point.y, point.z);
    // printf("Color: (%d, %d, %d)\n", color.r, color.g, color.b);
    // printf("Intensity: %f\n", _intensity);

    (void)point; // Unused parameter, the light is ambient
    Color result = color * _color;
    result = result * _intensity;
    // printf("Result: (%d, %d, %d)\n", result.r, result.g, result.b);
    return result;
}

void AmbientLight::setIntensity(float intensity)
{
    _intensity = intensity;
}

float AmbientLight::getIntensity() const
{
    return _intensity;
}

void AmbientLight::setColor(float r, float g, float b)
{
    _color = Color(r, g, b);
}

Color AmbientLight::getColor(void) const
{
    return _color;
}
