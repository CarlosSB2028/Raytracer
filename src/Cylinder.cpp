/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Infinite Hollow Cylinder implementation
*/

#include "../includes/Cylinder.hpp"
#include <cmath>
#include <limits>

Cylinder::Cylinder(const Math::Point3D& base, 
                   const Math::Vector3D& axis,
                   double radius,
                   std::shared_ptr<IMaterial> material)
    : m_base(base),
      m_axis(axis.normalized()),
      m_radius(radius),
      m_material(material) {}

hitData Cylinder::hits(const Math::Ray& ray) const noexcept {
    hitData result;
    result.distance = -1.0;

    const Math::Vector3D oc = ray.getOrigin() - m_base;
    
    // Calcul des coefficients pour l'équation quadratique
    Math::Vector3D ray_dir_cross_axis = ray.getDirection().cross(m_axis);
    Math::Vector3D oc_cross_axis = oc.cross(m_axis);
    
    double a = ray_dir_cross_axis.dot(ray_dir_cross_axis);
    double b = 2.0 * ray_dir_cross_axis.dot(oc_cross_axis);
    double c = oc_cross_axis.dot(oc_cross_axis) - (m_radius * m_radius);

    double discriminant = b * b - 4 * a * c;
    
    if (discriminant >= 0) {
        double sqrt_disc = std::sqrt(discriminant);
        double inv_denom = 1.0 / (2.0 * a);
        double t1 = (-b - sqrt_disc) * inv_denom;
        double t2 = (-b + sqrt_disc) * inv_denom;

        // Prendre le plus petit t positif
        double t = (t1 > 0) ? t1 : ((t2 > 0) ? t2 : -1.0);

        if (t > 0 && (result.distance < 0 || t < result.distance)) {
            result.distance = t;
            result.intersection = ray.at(t);
            
            // Calcul de la normale (vecteur perpendiculaire à l'axe)
            Math::Vector3D point_to_axis = result.intersection - m_base;
            double projection = point_to_axis.dot(m_axis);
            result.normal = (point_to_axis - m_axis * projection).normalized();
        }
    }

    return result;
}

std::shared_ptr<IMaterial> Cylinder::getMaterial() const noexcept {
    return m_material;
}