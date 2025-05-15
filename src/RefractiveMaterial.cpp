/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** RefractiveMaterial
*/

#include "../includes/RefractiveMaterial.hpp"
#include "../includes/IPrimitive.hpp"
#include "../includes/ILight.hpp"
#include <algorithm>
#include <cmath>

RefractiveMaterial::RefractiveMaterial(Color color, float refractionIndex, float transparency)
    : _color(color), _refractionIndex(refractionIndex), _transparency(std::clamp(transparency, 0.0f, 1.0f))
{
}

Color RefractiveMaterial::computeRefraction(
    const Math::Ray& ray,
    const Math::Vector3D& normal,
    const Math::Point3D& hitPoint,
    const std::vector<std::shared_ptr<IPrimitive>>& primitives,
    const std::vector<std::unique_ptr<ILight>>& lights,
    int depth) const
{
    if (depth <= 0) return Color(0, 0, 0);

    // Calculate whether we're entering or exiting the material
    float cosI = normal.dot(ray.getDirection());
    bool entering = cosI < 0;
    
    // Adjust normal and refractive indices based on whether entering or exiting
    Math::Vector3D adjustedNormal = entering ? normal : -normal;
    cosI = std::abs(cosI);
    
    float n1 = entering ? 1.0f : _refractionIndex;  // From air to material or vice versa
    float n2 = entering ? _refractionIndex : 1.0f;  // From material to air or vice versa
    
    float eta = n1 / n2;
    float k = 1.0f - eta * eta * (1.0f - cosI * cosI);
    
    Math::Ray continuedRay;
    
    if (k < 0) {
        // Total internal reflection (TIR) - calculate reflection instead
        Math::Vector3D reflectionDir = ray.getDirection() - adjustedNormal * 2 * ray.getDirection().dot(adjustedNormal);
        reflectionDir = reflectionDir.normalized();
        // Create reflection ray with small offset to avoid self-intersection
        continuedRay = Math::Ray(hitPoint + (adjustedNormal * 0.001), reflectionDir);
    } else {
        // Calculate refraction using Snell's law
        float cosT = std::sqrt(k);
        Math::Vector3D refractionDir = (ray.getDirection() * eta) + (adjustedNormal * (eta * cosI - cosT));
        refractionDir = refractionDir.normalized();
        // Create refraction ray with small offset to avoid self-intersection
        // Fixed: Use the + operator between Point3D and Vector3D
        continuedRay = Math::Ray(hitPoint + (-adjustedNormal * 0.001), refractionDir);
    }
    
    // Find the next intersection
    double closestDistance = -1;
    Math::Point3D intersectionPoint;
    Math::Vector3D intersectionNormal;
    std::shared_ptr<IMaterial> material = nullptr;
    
    for (const auto& prim : primitives) {
        hitData hitResult = prim->hits(continuedRay);
        if (hitResult.distance > 0.001 && (closestDistance < 0 || hitResult.distance < closestDistance)) {
            closestDistance = hitResult.distance;
            intersectionPoint = hitResult.intersection;
            intersectionNormal = hitResult.normal;
            material = prim->getMaterial();
        }
    }
    
    if (closestDistance > 0 && material) {
        Color baseColor = material->getColorAt(intersectionPoint);
        Lighting lighting;
        lighting.color = Color(255, 255, 255);
        lighting.intensity = 0.0f;
        
        for (const auto& light : lights) {
            lighting = light->applyLight(
                intersectionPoint,
                intersectionNormal,
                continuedRay.getOrigin(),
                lighting,
                primitives
            );
        }
        
        Color backgroundColor = lighting.color * lighting.intensity * baseColor;
        
        // Handle recursive material interactions
        if ((material->getType() == TRANSPARENT || material->getType() == REFRACTIVE) && depth > 1) {
            Color nextColor = material->computeRefraction(
                continuedRay, intersectionNormal, intersectionPoint,
                primitives, lights, depth - 1);
                
            backgroundColor = backgroundColor * (1.0f - material->getTransparency()) +
                            nextColor * material->getTransparency();
        } else if (material->getType() == MIRROR && depth > 1) {
            Color reflectionColor = material->computeReflection(
                continuedRay, intersectionNormal, intersectionPoint,
                primitives, lights, depth - 1);
                
            backgroundColor = backgroundColor * (1.0f - material->getReflectivity()) +
                            reflectionColor * material->getReflectivity();
        }
        
        // Apply the material's color as a filter
        return Color(
            static_cast<int>(_color.r * backgroundColor.r / 255.0f),
            static_cast<int>(_color.g * backgroundColor.g / 255.0f),
            static_cast<int>(_color.b * backgroundColor.b / 255.0f)
        );
    }
    
    return _color;
}


