/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** IMaterial
*/
 
#ifndef IMATERIAL_HPP_
    #define IMATERIAL_HPP_
    #include "../Color.hpp"
    #include "../../src/math/Math.hpp"
    #include <memory>
    #include <vector>
    #include <algorithm>
 
class IPrimitive;
class ILight;
 
class IMaterial {
    public:
        virtual ~IMaterial() = default;
 
        enum MaterialType {
            FLAT_COLOR,
            MIRROR,
            REFRACTIVE,
            TRANSPARENT,
            TEXTURE_FILE,
            PERLIN_NOISE,
            CHESSBOARD
        };
 
        virtual Color getColor() const = 0;
        virtual Color getColorAt([[maybe_unused]] const Math::Point3D& point) const {
            return getColor();
        }
        virtual MaterialType getType() const = 0;
        virtual float getReflectivity() const {
            return 0.0f;
        }
        virtual float getRefractionIndex() const {
            return 1.0f;
        }
        virtual float getTransparency() const {
            return 0.0f;
        }
        virtual Color computeReflection(
            [[maybe_unused]] const Math::Ray& ray,
            [[maybe_unused]] const Math::Vector3D& normal,
            [[maybe_unused]] const Math::Point3D& hitPoint,
            [[maybe_unused]] const std::vector<std::shared_ptr<IPrimitive>>& primitives,
            [[maybe_unused]] const std::vector<std::unique_ptr<ILight>>& lights,
            [[maybe_unused]] int depth) const {
            return Color(0, 0, 0); // Default: no reflection
        }
        virtual Color computeRefraction(
            [[maybe_unused]] const Math::Ray& ray,
            [[maybe_unused]] const Math::Vector3D& normal,
            [[maybe_unused]] const Math::Point3D& hitPoint,
            [[maybe_unused]] const std::vector<std::shared_ptr<IPrimitive>>& primitives,
            [[maybe_unused]] const std::vector<std::unique_ptr<ILight>>& lights,
            [[maybe_unused]] int depth) const {
            return Color(0, 0, 0);
        }
    protected:
        virtual Math::Point2D getTextureCoordinates(const Math::Point3D& point) const {
            return Math::Point2D(
                point.x - floor(point.x),
                point.z - floor(point.z)
            );
        }
};
 
#endif /* !IMATERIAL_HPP_ */