/*
** EPITECH PROJECT, 2025
** RayTracerProject
** File description:
** AmbientLight
*/

#ifndef AMBIENTLIGHT_HPP_
#define AMBIENTLIGHT_HPP_

#include "../../includes/Interface/ILight.hpp"

class AmbientLight : public ILight {
   public:
    AmbientLight();
    ~AmbientLight() = default;
    void setIntensity(float intensity);
    float getIntensity() const;
    void setColor(float r, float g, float b);
    Color getColor(void) const;
    Lighting applyLight(const Math::Point3D &point,
        const Math::Vector3D &normal, const Math::Point3D &viewPos,
        Lighting color,
        const std::vector<std::shared_ptr<IPrimitive>> &primitives)
        const override;
    std::unique_ptr<ILight> clone() const override;

   private:
    Lighting _lighting;
};

#endif /* !AMBIENTLIGHT_HPP_ */
