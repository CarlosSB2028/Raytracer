/*
** EPITECH PROJECT, 2025
** RayTracerProject
** File description:
** AmbientLight
*/

#include "../includes/AmbientLight.hpp"
#include <memory>

AmbientLight::AmbientLight()
{
    _intensity = 0.0f;
    _color = Color(255, 255, 255);
}

Color AmbientLight::applyLight(const Math::Point3D& point, Color color) const
{
    (void)point; // Unused parameter, the light is ambient
    Color result;
    result.r = static_cast<int>(color.r * _intensity * _color.r / 255);
    result.g = static_cast<int>(color.g * _intensity * _color.g / 255);
    result.b = static_cast<int>(color.b * _intensity * _color.b / 255);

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

std::unique_ptr<ILight> AmbientLight::clone() const {
    auto copy = std::make_unique<AmbientLight>();
    copy->setIntensity(_intensity);
    copy->setColor(_color.r, _color.g, _color.b);
    return copy;
}
