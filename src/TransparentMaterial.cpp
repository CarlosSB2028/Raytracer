/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** TransparentMaterial
*/

#include "../includes/TransparentMaterial.hpp"
#include "../includes/IPrimitive.hpp"
#include "../includes/ILight.hpp"
#include <algorithm> // For std::clamp

TransparentMaterial::TransparentMaterial(Color color, float transparency)
    : _color(color), _transparency(std::clamp(transparency, 0.0f, 1.0f))
{
}

Color TransparentMaterial::getColor() const
{
    return _color;
}

Color TransparentMaterial::computeRefraction(
    const Math::Ray& ray,
    const Math::Vector3D& normal,
    const Math::Point3D& hitPoint,
    const std::vector<std::shared_ptr<IPrimitive>>& primitives,
    const std::vector<std::unique_ptr<ILight>>& lights,
    int depth) const 
{
    if (depth <= 0) return Color(0, 0, 0);
    
    // For pure transparency, we continue the ray in the same direction
    // Just slightly offset the origin to avoid self-intersection
    Math::Ray continuedRay(hitPoint + ray.getDirection() * 0.001, ray.getDirection());
    
    // Find closest intersection with the continued ray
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
    
    // If we hit something behind the transparent object
    if (closestDistance > 0 && material) {
        // Get color from hit object
        Color baseColor = material->getColorAt(intersectionPoint);
        
        // Apply lighting to the new intersection point
        Lighting lighting;
        lighting.color = Color(255, 255, 255);
        lighting.intensity = 0.0f;
        
        for (const auto& light : lights) {
            lighting = light->applyLight(
                intersectionPoint,      // point
                intersectionNormal,     // normal
                continuedRay.getOrigin(), // viewPos
                lighting,               // color
                primitives              // primitives
            );
        }
        
        Color backgroundColor = lighting.color * lighting.intensity * baseColor;
        
        // Handle recursive transparency/reflection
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
        
        // Apply the material's tint color (modulate with base color)
        return Color(
            static_cast<int>(_color.r * backgroundColor.r / 255.0f),
            static_cast<int>(_color.g * backgroundColor.g / 255.0f),
            static_cast<int>(_color.b * backgroundColor.b / 255.0f)
        );
    }
    
    // No hit behind the transparent object - return the base color attenuated by transparency
    return _color;
}
