/*
** EPITECH PROJECT, 2025
** RayTracerProject
** File description:
** AmbientLight
*/

#include "./AmbientLight.hpp"
#include <iostream>
#include <memory>

AmbientLight::AmbientLight() {
    _lighting = Lighting();
    _lighting.intensity = 0.0f;
    _lighting.color = Color(255, 255, 255);
}

Lighting AmbientLight::applyLight(const Math::Point3D &point,
    const Math::Vector3D &normal, const Math::Point3D &viewPos, Lighting color,
    const std::vector<std::shared_ptr<IPrimitive>> &primitives) const {
    (void)primitives;
    (void)point;
    (void)normal;
    (void)viewPos;
    Lighting result;

    result.color.r = std::min(std::max(color.color.r, _lighting.color.r) +
                                  std::min(color.color.r * color.intensity,
                                      _lighting.color.r * _lighting.intensity),
        255.0f);
    result.color.g = std::min(std::max(color.color.g, _lighting.color.g) +
                                  std::min(color.color.g * color.intensity,
                                      _lighting.color.g * _lighting.intensity),
        255.0f);
    result.color.b = std::min(std::max(color.color.b, _lighting.color.b) +
                                  std::min(color.color.b * color.intensity,
                                      _lighting.color.b * _lighting.intensity),
        255.0f);
    result.intensity = std::max(color.intensity, _lighting.intensity) +
                       std::min(color.intensity / 2, _lighting.intensity / 2);
    if (result.intensity > 1.0f)
        result.intensity = 1.0f;
    return result;
}

void AmbientLight::setIntensity(float intensity) {
    _lighting.intensity = intensity;
}

float AmbientLight::getIntensity() const {
    return _lighting.intensity;
}

void AmbientLight::setColor(float r, float g, float b) {
    _lighting.color = Color(r, g, b);
}

Color AmbientLight::getColor(void) const {
    return _lighting.color;
}

std::unique_ptr<ILight> AmbientLight::clone() const {
    auto copy = std::make_unique<AmbientLight>();
    copy->setIntensity(_lighting.intensity);
    copy->setColor(_lighting.color.r, _lighting.color.g, _lighting.color.b);
    return copy;
}
