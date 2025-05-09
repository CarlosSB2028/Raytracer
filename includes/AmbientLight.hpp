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
        Color applyLight(const Math::Point3D& point, Color color = Color(255, 255, 255)) const override;
        std::unique_ptr<ILight> clone() const override;
    private:
        float _intensity;
        Color _color;
};

#endif /* !AMBIENTLIGHT_HPP_ */
