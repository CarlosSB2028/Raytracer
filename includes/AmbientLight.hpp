/*
** EPITECH PROJECT, 2025
** RayTracerProject
** File description:
** AmbientLight
*/

#ifndef AMBIENTLIGHT_HPP_
#define AMBIENTLIGHT_HPP_

#include "ILight.hpp"

class AmbientLight : public ILight {
    public:
        AmbientLight();
        ~AmbientLight() = default;
        void setIntensity(float intensity);
        float getIntensity() const;
        void setColor(float r, float g, float b);
        Color getColor(void) const;
        Lighting applyLight(const Math::Point3D& point, Lighting color, std::vector<IPrimitive*> primitives) const override;
        std::unique_ptr<ILight> clone() const override;
    private:
        Lighting _lighting;
};

#endif /* !AMBIENTLIGHT_HPP_ */
