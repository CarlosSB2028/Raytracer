/*
** EPITECH PROJECT, 2025
** RayTracerProject
** File description:
** DirectionalLight
*/

#include "../includes/DirectionalLight.hpp"
#include <iostream>
#include <cassert>

static Lighting enhanceColor(const Lighting& light, const Lighting& baseColor)
{
    Color result;
    result.r = std::min(255.0f, light.color.r + baseColor.color.r * baseColor.intensity);
    result.g = std::min(255.0f, light.color.g + baseColor.color.g * baseColor.intensity);
    result.b = std::min(255.0f, light.color.b + baseColor.color.b * baseColor.intensity);
    // result.r = std::max(result.r * 1.0f, baseColor.color.r * baseColor.intensity);
    // result.g = std::max(result.g * 1.0f, baseColor.color.g * baseColor.intensity);
    // result.b = std::max(result.b * 1.0f, baseColor.color.b * baseColor.intensity);
    Lighting baseColorEnhanced;
    baseColorEnhanced.color = result;
    baseColorEnhanced.intensity = light.intensity;
    return baseColorEnhanced;
}

DirectionalLight::DirectionalLight()
{
    _intensity = 0.0f;
    _color = Color(255, 255, 255);
    _direction = Math::Vector3D(0.0f, -1.0f, 0.0f);
    _diffuseCoeff = 0.9f;
    _specularCoeff = 0.9f;
    _shininess = 220.0f;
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

void DirectionalLight::setDiffuseCoeff(float coeff)
{
    _diffuseCoeff = coeff;
}

float DirectionalLight::getDiffuseCoeff() const
{
    return _diffuseCoeff;
}

void DirectionalLight::setSpecularCoeff(float coeff)
{
    _specularCoeff = coeff;
}

float DirectionalLight::getSpecularCoeff() const
{
    return _specularCoeff;
}

void DirectionalLight::setShininess(float shininess)
{
    _shininess = shininess;
}

float DirectionalLight::getShininess() const
{
    return _shininess;
}

Lighting DirectionalLight::applyLight(const Math::Point3D& point, const Math::Vector3D& normal, const Math::Point3D& viewPos,
    Lighting baseColor, const std::vector<std::shared_ptr<IPrimitive>>& primitives) const
{
    // --- 1. Normalize vectors ---
    Math::Vector3D lightDir = _direction.normalized();
    lightDir = -lightDir;
    double bias = 0.00001;
    Math::Vector3D viewDir = (viewPos - point).normalized();
    double cosTheta = normal.dot(lightDir);
    Math::Vector3D reflectDir = (normal * (2.0f * cosTheta) - lightDir).normalized();

    // --- 2. Check shadows (optional) ---
    Math::Point3D shadowRayOrigin = point + lightDir * bias;
    Math::Ray shadowRay(shadowRayOrigin, lightDir);
    hitData closestHit;
    closestHit.distance = -1;
    for (const auto& primitive : primitives) {
        closestHit = primitive->hits(shadowRay);
        if (closestHit.distance > 0.00001f) {
            return baseColor;
        }
    }
    // --- 3. Diffuse component ---
    double diffFactor = std::max(0.0, normal.dot(lightDir));
    Color diffuse = {
        (_color.r * diffFactor * _intensity * baseColor.color.r / 255),
        (_color.g * diffFactor * _intensity * baseColor.color.g / 255),
        (_color.b * diffFactor * _intensity * baseColor.color.b / 255)
    };

    // --- 4. Specular component (Phong) ---
    double specularStrength = _specularCoeff;
    double shininess = _shininess;
    double specFactor = std::pow(std::max(0.0, viewDir.dot(reflectDir)), shininess);
    Color specular = {
        static_cast<uint8_t>(_color.r * specFactor * specularStrength * _intensity),
        static_cast<uint8_t>(_color.g * specFactor * specularStrength * _intensity),
        static_cast<uint8_t>(_color.b * specFactor * specularStrength * _intensity)
    };

    // --- 5. Combine results ---
    Lighting result;
    result.intensity = std::max(baseColor.intensity, _intensity) + std::min(baseColor.intensity / 2, _intensity / 2);
    if (result.intensity > 1.0f)
        result.intensity = 1.0f;
    result.color.r = std::min(255, diffuse.r + specular.r);
    result.color.g = std::min(255, diffuse.g + specular.g);
    result.color.b = std::min(255, diffuse.b + specular.b);
    if (result.color.r == 255) {
        std::cout << "color: " << result.color.r << " " << result.color.g << " " << result.color.b << std::endl;
        std::cout << "point: " << point.x << " " << point.y << " " << point.z << std::endl;
    }
    if (result.color.r > 0 && result.color.g > 0 && result.color.b > 0) {
        return enhanceColor(result, baseColor);
    } else {
        result.color.r = std::min(std::max(baseColor.color.r, _color.r) + std::min(baseColor.color.r * baseColor.intensity, _color.r * _intensity), 255.0f);
        result.color.g = std::min(std::max(baseColor.color.g, _color.g) + std::min(baseColor.color.g * baseColor.intensity, _color.g * _intensity), 255.0f);
        result.color.b = std::min(std::max(baseColor.color.b, _color.b) + std::min(baseColor.color.b * baseColor.intensity, _color.b * _intensity), 255.0f);
    }
    return result;
}

std::unique_ptr<ILight> DirectionalLight::clone() const {
    auto copy = std::make_unique<DirectionalLight>();
    copy->setIntensity(_intensity);
    copy->setColor(_color.r, _color.g, _color.b);
    copy->setDirection(_direction.x, _direction.y, _direction.z);
    copy->setDiffuseCoeff(_diffuseCoeff);
    copy->setSpecularCoeff(_specularCoeff);
    copy->setShininess(_shininess);
    return copy;
}