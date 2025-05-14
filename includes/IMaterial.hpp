/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** IMaterial
*/

#ifndef IMATERIAL_HPP_
    #define IMATERIAL_HPP_
    #include "Color.hpp"
    #include "Math.hpp"
    #include <memory>
    #include <vector>
    #include <algorithm> // For std::clamp

// Forward declarations to avoid circular includes
class IPrimitive;
class ILight;

class IMaterial {
    public:
        virtual ~IMaterial() = default;

        enum MaterialType {
            FLAT_COLOR,
            MIRROR,
            REFRACTIVE,
            TRANSPARENT, // Added new material type
            TEXTURE_FILE,
            PERLIN_NOISE,
            CHESSBOARD
        };

        // Basic color getter (may be position-independent for solid colors)
        virtual Color getColor() const = 0;
        
        // Get color at a specific point (for textures)
        virtual Color getColorAt([[maybe_unused]] const Math::Point3D& point) const {
            return getColor(); // Default implementation returns solid color
        }
        
        // Get material type
        virtual MaterialType getType() const = 0;
        
        // Reflection properties
        virtual float getReflectivity() const {
            return 0.0f; // Default: no reflection
        }
        
        // Refraction properties
        virtual float getRefractionIndex() const {
            return 1.0f; // Default: air
        }
        
        virtual float getTransparency() const {
            return 0.0f; // Default: opaque
        }
        
        // Calculate reflection color - only implemented by reflective materials
        virtual Color computeReflection(
            [[maybe_unused]] const Math::Ray& ray,
            [[maybe_unused]] const Math::Vector3D& normal,
            [[maybe_unused]] const Math::Point3D& hitPoint,
            [[maybe_unused]] const std::vector<std::shared_ptr<IPrimitive>>& primitives,
            [[maybe_unused]] const std::vector<std::unique_ptr<ILight>>& lights,
            [[maybe_unused]] int depth) const {
            return Color(0, 0, 0); // Default: no reflection
        }
        
        // Calculate refraction color - only implemented by refractive materials
        virtual Color computeRefraction(
            [[maybe_unused]] const Math::Ray& ray,
            [[maybe_unused]] const Math::Vector3D& normal,
            [[maybe_unused]] const Math::Point3D& hitPoint,
            [[maybe_unused]] const std::vector<std::shared_ptr<IPrimitive>>& primitives,
            [[maybe_unused]] const std::vector<std::unique_ptr<ILight>>& lights,
            [[maybe_unused]] int depth) const {
            return Color(0, 0, 0); // Default: no refraction
        }
        
    protected:
        // Helper method for texture mapping (can be overridden by subclasses)
        virtual Math::Point2D getTextureCoordinates(const Math::Point3D& point) const {
            // Simple planar projection
            return Math::Point2D(
                point.x - floor(point.x),
                point.z - floor(point.z)
            );
        }
};

#endif /* !IMATERIAL_HPP_ */
