/*
** EPITECH PROJECT, 2025
** RayTracerProject
** File description:
** PointLight
*/

#include "./PointLight.hpp"
#include <iostream>

static Lighting enhanceColor(const Lighting &light, const Lighting &baseColor) {
    Color result;
    result.r = std::min(
        255.0f, light.color.r + baseColor.color.r * baseColor.intensity);
    result.g = std::min(
        255.0f, light.color.g + baseColor.color.g * baseColor.intensity);
    result.b = std::min(
        255.0f, light.color.b + baseColor.color.b * baseColor.intensity);
    Lighting baseColorEnhanced;
    baseColorEnhanced.color = result;
    baseColorEnhanced.intensity = light.intensity;
    return baseColorEnhanced;
}

PointLight::PointLight() {
    _intensity = 0.0f;
    _color = Color(255, 255, 255);
    _position = Math::Point3D(0.0f, 0.0f, 0.0f);
    _reach = 500.0f;
    _diffuseCoeff = 0.0f;
    _specularCoeff = 0.0f;
    _shininess = 0.0f;
}

void PointLight::setDiffuseCoeff(float coeff) {
    _diffuseCoeff = coeff;
}

float PointLight::getDiffuseCoeff(void) const {
    return _diffuseCoeff;
}

void PointLight::setSpecularCoeff(float coeff) {
    _specularCoeff = coeff;
}

float PointLight::getSpecularCoeff(void) const {
    return _specularCoeff;
}

void PointLight::setShininess(float shininess) {
    _shininess = shininess;
}

float PointLight::getShininess(void) const {
    return _shininess;
}

void PointLight::setIntensity(float intensity) {
    _intensity = intensity;
}

float PointLight::getIntensity() const {
    return _intensity;
}

void PointLight::setColor(float r, float g, float b) {
    _color = Color(r, g, b);
}

Color PointLight::getColor(void) const {
    return _color;
}

void PointLight::setPosition(float x, float y, float z) {
    _position = Math::Point3D(x, y, z);
}

Math::Point3D PointLight::getPosition(void) const {
    return _position;
}

void PointLight::setReach(float reach) {
    _reach = reach;
}

float PointLight::getReach(void) const {
    return _reach;
}

Lighting PointLight::applyPhongLighting(const Math::Point3D &point,
    const Math::Vector3D &normal, const Math::Point3D &viewPos,
    Lighting &baseColor,
    const std::vector<std::shared_ptr<IPrimitive>> &primitives) const {
    if (point == _position) {
        return baseColor;  // No light if the point is the same as the light
                           // position
    }
    Math::Vector3D lightDir = Math::Vector3D(
        _position.x - point.x, _position.y - point.y, _position.z - point.z)
                                  .normalized();
    const double bias = 0.001;  // Small offset to prevent self-intersection
    Math::Vector3D viewDir = (viewPos - point).normalized();
    double cosTheta = normal.dot(lightDir);
    Math::Vector3D reflectDir =
        (normal * (2.0f * cosTheta) - lightDir).normalized();

    Math::Point3D shadowRayOrigin = point + lightDir * bias;
    Math::Ray shadowRay(shadowRayOrigin, lightDir);
    hitData closestHit;
    closestHit.distance = -1;

    for (const auto &primitive : primitives) {
        closestHit = primitive->hits(shadowRay);
        if (closestHit.distance > 0.00001f) {
            return baseColor;  // Return the original color if the light is
                               // blocked
        }
    }

    double diffFactor = std::max(0.0, normal.dot(lightDir));
    Color diffuse = {static_cast<int>(_color.r * diffFactor * _intensity *
                                      baseColor.color.r / 255),
        static_cast<int>(
            _color.g * diffFactor * _intensity * baseColor.color.g / 255),
        static_cast<int>(
            _color.b * diffFactor * _intensity * baseColor.color.b / 255)};
    double specularStrength = _specularCoeff;
    double shininess = _shininess;
    double specFactor =
        std::pow(std::max(0.0, viewDir.dot(reflectDir)), shininess);
    Color specular = {
        static_cast<int>(_color.r * specFactor * specularStrength * _intensity),
        static_cast<int>(_color.g * specFactor * specularStrength * _intensity),
        static_cast<int>(
            _color.b * specFactor * specularStrength * _intensity)};

    float intensityAfterTravel = _intensity;
    float distance = std::sqrt(std::pow(_position.x - point.x, 2) +
                               std::pow(_position.y - point.y, 2) +
                               std::pow(_position.z - point.z, 2));
    intensityAfterTravel =
        std::min(intensityAfterTravel * (1.0f - distance / _reach), _intensity);
    if (intensityAfterTravel < 0.0f)
        intensityAfterTravel = 0.0f;

    Lighting result;
    result.intensity =
        std::max(baseColor.intensity, intensityAfterTravel) +
        std::min(baseColor.intensity / 2, intensityAfterTravel / 2);
    if (result.intensity > 1.0f)
        result.intensity = 1.0f;
    result.color.r = std::min(255, diffuse.r + specular.r);
    result.color.g = std::min(255, diffuse.g + specular.g);
    result.color.b = std::min(255, diffuse.b + specular.b);
    if (result.color.r > 0 && result.color.g > 0 && result.color.b > 0) {
        return enhanceColor(result, baseColor);
    } else {
        result.color.r =
            std::min(std::max(baseColor.color.r, _color.r) +
                         std::min(baseColor.color.r * baseColor.intensity,
                             _color.r * intensityAfterTravel),
                255.0f);
        result.color.g =
            std::min(std::max(baseColor.color.g, _color.g) +
                         std::min(baseColor.color.g * baseColor.intensity,
                             _color.g * intensityAfterTravel),
                255.0f);
        result.color.b =
            std::min(std::max(baseColor.color.b, _color.b) +
                         std::min(baseColor.color.b * baseColor.intensity,
                             _color.b * intensityAfterTravel),
                255.0f);
    }
    return result;
}

Lighting PointLight::applyLight(const Math::Point3D &point,
    const Math::Vector3D &normal, const Math::Point3D &viewPos, Lighting color,
    const std::vector<std::shared_ptr<IPrimitive>> &primitives) const {
    if (_intensity <= 0.0f) {
        return color;  // No light if intensity is zero
    }
    if (point == _position) {
        return color;  // No light if the point is the same as the light
                       // position
    }
    if (_shininess != 0.0f && _specularCoeff != 0.0f && _diffuseCoeff != 0.0f) {
        return applyPhongLighting(point, normal, viewPos, color, primitives);
    }
    Math::Vector3D lightDir = Math::Vector3D(
        _position.x - point.x, _position.y - point.y, _position.z - point.z)
                                  .normalized();
    const double bias = 0.001;  // Small offset to prevent self-intersection
    Math::Point3D shadowRayOrigin = point + lightDir * bias;
    Math::Ray shadowRay(shadowRayOrigin, lightDir);

    for (const auto &primitive : primitives) {
        hitData closestHit = primitive->hits(shadowRay);
        if (closestHit.distance > 0.1) {
            return color;  // Return the original color if the light is blocked
        }
    }

    float intensityAfterTravel = _intensity;
    float distance = std::sqrt(std::pow(_position.x - point.x, 2) +
                               std::pow(_position.y - point.y, 2) +
                               std::pow(_position.z - point.z, 2));
    intensityAfterTravel =
        std::min(intensityAfterTravel * (1.0f - distance / _reach), _intensity);
    if (intensityAfterTravel < 0.0f)
        intensityAfterTravel = 0.0f;

    Lighting result;
    result.color.r = std::min(std::max(color.color.r, _color.r) +
                                  std::min(color.color.r * color.color.r * 1.0f,
                                      _color.r * intensityAfterTravel),
        255.0f);
    result.color.g = std::min(std::max(color.color.g, _color.g) +
                                  std::min(color.color.g * color.color.g * 1.0f,
                                      _color.g * intensityAfterTravel),
        255.0f);
    result.color.b = std::min(std::max(color.color.b, _color.b) +
                                  std::min(color.color.b * color.color.b * 1.0f,
                                      _color.b * intensityAfterTravel),
        255.0f);
    result.intensity = std::max(color.intensity, intensityAfterTravel) +
                       std::min(color.intensity / 2, intensityAfterTravel / 2);
    if (result.intensity > 1.0f)
        result.intensity = 1.0f;

    return result;
}

std::unique_ptr<ILight> PointLight::clone() const {
    auto copy = std::make_unique<PointLight>();
    copy->setIntensity(_intensity);
    copy->setColor(_color.r, _color.g, _color.b);
    copy->setPosition(_position.x, _position.y, _position.z);
    copy->setReach(_reach);
    copy->setDiffuseCoeff(_diffuseCoeff);
    copy->setSpecularCoeff(_specularCoeff);
    copy->setShininess(_shininess);
    return copy;
}
