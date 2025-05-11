/*
** EPITECH PROJECT, 2025
** RayTracerProject
** File description:
** DirectionalLight
*/

#include "../includes/DirectionalLight.hpp"
#include <iostream>

DirectionalLight::DirectionalLight()
{
    _intensity = 0.0f;
    _color = Color(255, 255, 255);
    _direction = Math::Vector3D(0.0f, -1.0f, 0.0f);
}

void DirectionalLight::setIntensity(float intensity)
{
    _intensity = intensity;
}

float DirectionalLight::getIntensity() const
{
    return _intensity;
}

void DirectionalLight::setColor(float r, float g, float b)
{
    _color = Color(r, g, b);
}

Color DirectionalLight::getColor() const
{
    return _color;
}

void DirectionalLight::setDirection(float x, float y, float z)
{
    _direction = Math::Vector3D(x, y, z);
}

Math::Vector3D DirectionalLight::getDirection() const
{
    return _direction;
}

Lighting DirectionalLight::applyLight(const Math::Point3D& point, Lighting color, std::vector<IPrimitive*> primitives) const
{
    Math::Vector3D lightDir = Math::Vector3D(-_direction.x, -_direction.y, -_direction.z).normalized();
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
    Lighting result;

    result.color.r = std::min(std::max(color.color.r, _color.r) + std::min(color.color.r * color.intensity, _color.r * _intensity), 255.0f);
    result.color.g = std::min(std::max(color.color.g, _color.g) + std::min(color.color.g * color.intensity, _color.g * _intensity), 255.0f);
    result.color.b = std::min(std::max(color.color.b, _color.b) + std::min(color.color.b * color.intensity, _color.b * _intensity), 255.0f);
    result.intensity = std::max(color.intensity, _intensity);
    return result;
}

std::unique_ptr<ILight> DirectionalLight::clone() const {
    auto copy = std::make_unique<DirectionalLight>();
    copy->setIntensity(_intensity);
    copy->setColor(_color.r, _color.g, _color.b);
    copy->setDirection(_direction.x, _direction.y, _direction.z);
    return copy;
}