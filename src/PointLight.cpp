/*
** EPITECH PROJECT, 2025
** RayTracerProject
** File description:
** PointLight
*/

#include "../includes/PointLight.hpp"
#include <iostream>

PointLight::PointLight()
{
    _intensity = 0.0f;
    _color = Color(255, 255, 255);
    _position = Math::Point3D(0.0f, 0.0f, 0.0f);
    _reach = 1.0f;
}

void PointLight::setIntensity(float intensity)
{
    _intensity = intensity;
}

float PointLight::getIntensity() const
{
    return _intensity;
}

void PointLight::setColor(float r, float g, float b)
{
    _color = Color(r, g, b);
}

Color PointLight::getColor(void) const
{
    return _color;
}

void PointLight::setPosition(float x, float y, float z)
{
    _position = Math::Point3D(x, y, z);
}

Math::Point3D PointLight::getPosition(void) const
{
    return _position;
}

void PointLight::setReach(float reach)
{
    _reach = reach;
}

float PointLight::getReach(void) const
{
    return _reach;
}

Lighting PointLight::applyLight(const Math::Point3D& point, Lighting color, std::vector<IPrimitive*> primitives) const
{
    if (point == _position) {
        return color; // No light if the point is the same as the light position
    }
    Math::Vector3D lightDir = Math::Vector3D(_position.x - point.x, _position.y - point.y, _position.z - point.z).normalized();
    const double bias = 0.001; // Small offset to prevent self-intersection
    Math::Point3D shadowRayOrigin = point + lightDir * bias;
    Math::Ray shadowRay(shadowRayOrigin, lightDir);

    hitData closestHit;
    for (const auto& primitive : primitives) {
        closestHit = primitive->hits(shadowRay);
        if (closestHit.distance > 0.1) {
            return color; // Return the original color if the light is blocked
        }
    }
    float distance = std::sqrt(std::pow(_position.x - point.x, 2) +
                               std::pow(_position.y - point.y, 2) +
                               std::pow(_position.z - point.z, 2));
    color.intensity = color.intensity * std::min(_reach / distance, 1.0f);
    if (color.intensity < 0) color.intensity = 0;

    Lighting result;
    result.color.r = std::min(std::max(color.color.r, _color.r) + std::min(color.color.r * color.intensity, _color.r * _intensity), 255.0f);
    result.color.g = std::min(std::max(color.color.g, _color.g) + std::min(color.color.g * color.intensity, _color.g * _intensity), 255.0f);
    result.color.b = std::min(std::max(color.color.b, _color.b) + std::min(color.color.b * color.intensity, _color.b * _intensity), 255.0f);
    result.intensity = std::max(color.intensity, _intensity) + std::min(color.intensity / 2, _intensity / 2);
    if (result.intensity > 1.0f)
        result.intensity = 1.0f;

    return result;
}

std::unique_ptr<ILight> PointLight::clone() const {
    auto copy = std::make_unique<PointLight>();
    copy->setIntensity(_intensity);
    copy->setColor(_color.r, _color.g, _color.b);
    copy->setPosition(_position.x, _position.y, _position.z);
    return copy;
}