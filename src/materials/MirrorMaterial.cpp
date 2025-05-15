/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** MirrorMaterial
*/

#include "./MirrorMaterial.hpp"
#include "../../includes/Interface/IPrimitive.hpp"
#include "../../includes/Interface/ILight.hpp"

MirrorMaterial::MirrorMaterial(float reflectivity) : _reflectivity(reflectivity)
{
}

Color MirrorMaterial::getColor() const {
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

    Math::Vector3D reflectionDir = ray.getDirection() - normal * 2 * ray.getDirection().dot(normal);
    reflectionDir = reflectionDir.normalized();
    Math::Ray reflectedRay(hitPoint + normal * 0.001, reflectionDir);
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
    if (closestDistance > 0 && material) {
        Color reflectedColor;
        if (material->getType() == TRANSPARENT || material->getType() == REFRACTIVE) {
            reflectedColor = material->computeRefraction(
                reflectedRay, intersectionNormal, intersectionPoint,
                primitives, lights, depth - 1);
        } else if (material->getType() == MIRROR) {
            Color baseColor = material->getColorAt(intersectionPoint);
            Lighting lighting;
            lighting.color = Color(255, 255, 255);
            lighting.intensity = 0.0f;
            for (const auto& light : lights) {
                lighting = light->applyLight(
                    intersectionPoint,
                    intersectionNormal,
                    reflectedRay.getOrigin(),
                    lighting,
                    primitives
                );
            }
            Color directColor = lighting.color * lighting.intensity * baseColor;
            Color recReflection = material->computeReflection(
                reflectedRay, intersectionNormal, intersectionPoint,
                primitives, lights, depth - 1);
            reflectedColor = directColor * (1.0f - material->getReflectivity()) +
                           recReflection * material->getReflectivity();
        } else {
            Color baseColor = material->getColorAt(intersectionPoint);
            Lighting lighting;
            lighting.color = Color(255, 255, 255);
            lighting.intensity = 0.0f;
            for (const auto& light : lights) {
                lighting = light->applyLight(
                    intersectionPoint,
                    intersectionNormal,
                    reflectedRay.getOrigin(),
                    lighting,
                    primitives
                );
            }
            reflectedColor = lighting.color * lighting.intensity * baseColor;
        }
        return reflectedColor * _reflectivity;
    }
    return Color(0, 0, 0);
}
