/*
** EPITECH PROJECT, 2025
** RayTracerProject
** File description:
** PointLight
*/

#ifndef POINTLIGHT_HPP_
#define POINTLIGHT_HPP_

#include "../../includes/Interface/ILight.hpp"

class PointLight : public ILight {
   public:
    PointLight();
    ~PointLight() = default;

    // Setters and Getters
    void setIntensity(float intensity);
    float getIntensity() const;
    void setColor(float r, float g, float b);
    Color getColor(void) const;
    void setPosition(float x, float y, float z);
    Math::Point3D getPosition(void) const;
    void setReach(float reach);
    float getReach(void) const;
    void setDiffuseCoeff(float coeff);
    float getDiffuseCoeff(void) const;
    void setSpecularCoeff(float coeff);
    float getSpecularCoeff(void) const;
    void setShininess(float shininess);
    float getShininess(void) const;

    Lighting applyLight(const Math::Point3D &point,
        const Math::Vector3D &normal, const Math::Point3D &viewPos,
        Lighting color,
        const std::vector<std::shared_ptr<IPrimitive>> &primitives)
        const override;
    std::unique_ptr<ILight> clone() const override;

   private:
    Lighting applyPhongLighting(const Math::Point3D &point,
        const Math::Vector3D &normal, const Math::Point3D &viewPos,
        Lighting &color,
        const std::vector<std::shared_ptr<IPrimitive>> &primitives) const;

    float _intensity;
    Color _color;
    Math::Point3D _position;
    double _diffuseCoeff;
    double _specularCoeff;
    double _shininess;
    float _reach;  // reach of the light before it goes completely dark (still
                   // almost dark at _reach - 1)
};

#endif /* !POINTLIGHT_HPP_ */
