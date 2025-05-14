/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** MirrorMaterial
*/

#ifndef MIRRORMATERIAL_HPP_
    #define MIRRORMATERIAL_HPP_
    #include "IMaterial.hpp"

class MirrorMaterial : public IMaterial {
    public:
        MirrorMaterial(float reflectivity = 0.8f);
        ~MirrorMaterial() = default;
        
        Color getColor() const override;
        MaterialType getType() const override { return MIRROR; }
        
        float getReflectivity() const override { return _reflectivity; }
        
        Color computeReflection(
            const Math::Ray& ray,
            const Math::Vector3D& normal,
            const Math::Point3D& hitPoint,
            const std::vector<std::shared_ptr<IPrimitive>>& primitives,
            const std::vector<std::unique_ptr<ILight>>& lights,
            int depth) const override;
            
    private:
        float _reflectivity;
};

#endif /* !MIRRORMATERIAL_HPP_ */
