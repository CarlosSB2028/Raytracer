/*
** EPITECH PROJECT, 2025
** RayTracerProject
** File description:
** DirectionalLight
*/

#ifndef DIRECTIONALLIGHT_HPP_
#define DIRECTIONALLIGHT_HPP_

#include "../../includes/Interface/ILight.hpp"

class DirectionalLight : public ILight {
   public:
    DirectionalLight();
    ~DirectionalLight() = default;

    // Setters and Getters
    void setIntensity(float intensity);
    float getIntensity() const;
    void setColor(float r, float g, float b);
    Color getColor(void) const;
    void setDirection(float x, float y, float z);
    Math::Vector3D getDirection(void) const;
    void setDiffuseCoeff(float coeff);
    float getDiffuseCoeff(void) const;
    void setSpecularCoeff(float coeff);
    float getSpecularCoeff(void) const;
    void setShininess(float shininess);
    float getShininess(void) const;

    // ILight interface
    Lighting applyLight(const Math::Point3D &point,
        const Math::Vector3D &normal, const Math::Point3D &viewPos,
        Lighting color,
        const std::vector<std::shared_ptr<IPrimitive>> &primitives)
        const override;
    std::unique_ptr<ILight> clone() const override;

   private:
    Lighting applyPhongLighting(const Math::Point3D &point,
        const Math::Vector3D &normal, const Math::Point3D &viewPos,
        Lighting &baseColor,
        const std::vector<std::shared_ptr<IPrimitive>> &primitives) const;

    float _intensity;
    Color _color;
    Math::Vector3D _direction;
    float _diffuseCoeff;
    float _specularCoeff;
    float _shininess;
};

#endif /* !DIRECTIONALLIGHT_HPP_ */
