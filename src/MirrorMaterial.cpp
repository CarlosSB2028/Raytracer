/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** MirrorMaterial
*/

#include "../includes/MirrorMaterial.hpp"
#include "../includes/IPrimitive.hpp"
#include "../includes/ILight.hpp"

MirrorMaterial::MirrorMaterial(float reflectivity) : _reflectivity(reflectivity)
{
}

Color MirrorMaterial::getColor() const
{
    return Color(200, 200, 200);
}

Color MirrorMaterial::computeReflection(
    const Math::Ray& ray,
    const Math::Vector3D& normal,
    const Math::Point3D& hitPoint,
    const std::vector<std::shared_ptr<IPrimitive>>& primitives,
    const std::vector<std::unique_ptr<ILight>>& lights,
    int depth) const 
{
    if (depth <= 0) return Color(0, 0, 0);

    // Calculate reflection direction: R = I - 2(N·I)N
    Math::Vector3D reflectionDir = ray.getDirection() - normal * 2 * ray.getDirection().dot(normal);
    reflectionDir = reflectionDir.normalized();
    
    // Create reflected ray (with small offset to avoid self-intersection)
    Math::Ray reflectedRay(hitPoint + normal * 0.001, reflectionDir);
    
    // Find closest intersection
    double closestDistance = -1;
    std::shared_ptr<IMaterial> material = nullptr;
    Math::Point3D intersectionPoint;
    Math::Vector3D intersectionNormal;
    
    for (const auto& prim : primitives) {
        hitData hitResult = prim->hits(reflectedRay);
        if (hitResult.distance > 0.001 && (closestDistance < 0 || hitResult.distance < closestDistance)) {
            closestDistance = hitResult.distance;
            intersectionPoint = hitResult.intersection;
            intersectionNormal = hitResult.normal;
            material = prim->getMaterial();
        }
    }
    
    // If we hit something
    if (closestDistance > 0 && material) {
        // Get base color from hit point
        Color baseColor = material->getColorAt(intersectionPoint);
        
        // Apply lighting to the reflection point
        Lighting lighting;
        lighting.color = Color(255, 255, 255);
        lighting.intensity = 0.0f;
        
        // Use reflectedRay.getOrigin() as the viewPos for lighting calculation
        for (const auto& light : lights) {
            lighting = light->applyLight(
                intersectionPoint,     // point
                intersectionNormal,    // normal
                reflectedRay.getOrigin(), // viewPos
                lighting,              // current lighting
                primitives             // scene primitives
            );
        }
        
        Color reflectedColor = lighting.color * lighting.intensity * baseColor;
        
        // Handle recursive reflections
        if (material->getType() == MIRROR && depth > 1) {
            reflectedColor = reflectedColor + 
                material->computeReflection(reflectedRay, intersectionNormal, 
                                         intersectionPoint, primitives, lights, depth - 1);
        }
        
        // Apply reflectivity factor
        return reflectedColor * _reflectivity;
    }
    
    // No hit - return black
    return Color(0, 0, 0);
}