/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** TransparentMaterial
*/

#ifndef TRANSPARENTMATERIAL_HPP_
    #define TRANSPARENTMATERIAL_HPP_
    #include "IMaterial.hpp"
    #include <algorithm> // Make sure std::clamp is included

class TransparentMaterial : public IMaterial {
    public:
        TransparentMaterial(Color color = Color(255, 255, 255), float transparency = 0.8f);
        ~TransparentMaterial() = default;
        
        Color getColor() const override;
        MaterialType getType() const override { return TRANSPARENT; } // Changed from REFRACTIVE to TRANSPARENT
        
        float getTransparency() const override { return _transparency; }
        
        // For transparent materials, we need to compute what's behind them
        Color computeRefraction(
            const Math::Ray& ray,
            const Math::Vector3D& normal,
            const Math::Point3D& hitPoint,
            const std::vector<std::shared_ptr<IPrimitive>>& primitives,
            const std::vector<std::unique_ptr<ILight>>& lights,
            int depth) const override;
            
    private:
        Color _color;       // Base color/tint of the material
        float _transparency; // 0.0 = opaque, 1.0 = fully transparent
};

#endif /* !TRANSPARENTMATERIAL_HPP_ */
