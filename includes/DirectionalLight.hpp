/*
** EPITECH PROJECT, 2025
** RayTracerProject
** File description:
** DirectionalLight
*/

#ifndef DIRECTIONALLIGHT_HPP_
#define DIRECTIONALLIGHT_HPP_

#include "ILight.hpp"

class DirectionalLight : public ILight {
public:
    DirectionalLight();
    ~DirectionalLight() = default;
    void setIntensity(float intensity);
    float getIntensity() const;
    void setColor(float r, float g, float b);
    Color getColor(void) const;
    void setDirection(float x, float y, float z);
    Math::Vector3D getDirection(void) const;
    Lighting applyLight(const Math::Point3D& point, Lighting color, const std::vector<std::shared_ptr<IPrimitive>> &primitives) const override;
    std::unique_ptr<ILight> clone() const override;

private:
    float _intensity;
    Color _color;
    Math::Vector3D _direction;
};

#endif /* !DIRECTIONALLIGHT_HPP_ */
