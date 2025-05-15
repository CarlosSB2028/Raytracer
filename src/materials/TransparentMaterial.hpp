/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** TransparentMaterial
*/

#ifndef TRANSPARENTMATERIAL_HPP_
    #define TRANSPARENTMATERIAL_HPP_
    #include "../../includes/Interface/IMaterial.hpp"
    #include <algorithm>

class TransparentMaterial : public IMaterial {
    public:
        TransparentMaterial(Color color = Color(255, 255, 255), float transparency = 0.8f);
        ~TransparentMaterial() = default;

        Color getColor() const override;
        MaterialType getType() const override { return TRANSPARENT; }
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
        float _transparency;
};

#endif /* !TRANSPARENTMATERIAL_HPP_ */
