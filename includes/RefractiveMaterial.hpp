/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** RefractiveMaterial
*/

#ifndef REFRACTIVEMATERIAL_HPP_
    #define REFRACTIVEMATERIAL_HPP_
    #include "IMaterial.hpp"

class RefractiveMaterial : public IMaterial {
    public:
        RefractiveMaterial(Color color = Color(255, 255, 255), 
                         float refractionIndex = 1.5f, 
                         float transparency = 0.8f);
        ~RefractiveMaterial() = default;
        
        Color getColor() const override { return _color; }
        MaterialType getType() const override { return REFRACTIVE; }
        
        float getRefractionIndex() const override { return _refractionIndex; }
        float getTransparency() const override { return _transparency; }
        
        Color computeRefraction(
            const Math::Ray& ray,
            const Math::Vector3D& normal,
            const Math::Point3D& hitPoint,
            const std::vector<std::shared_ptr<IPrimitive>>& primitives,
            const std::vector<std::unique_ptr<ILight>>& lights,
            int depth) const override;
            
    private:
        Color _color;
        float _refractionIndex;  // Air = 1.0, Water = 1.33, Glass = 1.5, Diamond = 2.4
        float _transparency;     // 0.0 to 1.0
};

#endif /* !REFRACTIVEMATERIAL_HPP_ */
