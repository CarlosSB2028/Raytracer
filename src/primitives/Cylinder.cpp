/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Cylinder Implementation
*/

#include "./Cylinder.hpp"
#include <cmath>
#include <limits>

Cylinder::Cylinder(const Math::Point3D &base, const Math::Vector3D &axis,
    double radius, std::shared_ptr<IMaterial> material, double height)
    : m_base(base),
      m_axis(axis.normalized()),
      m_radius(radius),
      m_radius_sq(radius * radius),
      m_height(height),
      m_material(material) {}

hitData Cylinder::hits(const Math::Ray &ray) const noexcept {
    hitData result;
    result.distance = -1.0;

    const Math::Vector3D oc = ray.getOrigin() - m_base;

    // Calcul des coefficients pour l'équation quadratique
    Math::Vector3D ray_dir_cross_axis = ray.getDirection().cross(m_axis);
    Math::Vector3D oc_cross_axis = oc.cross(m_axis);

    double a = ray_dir_cross_axis.dot(ray_dir_cross_axis);
    double b = 2.0 * ray_dir_cross_axis.dot(oc_cross_axis);
    double c = oc_cross_axis.dot(oc_cross_axis) - m_radius_sq;

    double discriminant = b * b - 4 * a * c;

    if (discriminant < 0)
        return result;

    double sqrt_disc = std::sqrt(discriminant);
    double inv_denom = 1.0 / (2.0 * a);
    double t1 = (-b - sqrt_disc) * inv_denom;
    double t2 = (-b + sqrt_disc) * inv_denom;

    // Fonction pour vérifier la hauteur
    auto check_height = [&](double t) -> bool {
        if (t <= 0) return false;
        Math::Point3D p = ray.at(t);
        double height_projection = (p - m_base).dot(m_axis);
        return (std::isinf(m_height) || (height_projection >= 0 && height_projection <= m_height));
    };

    // Vérifier les deux intersections
    bool valid1 = check_height(t1);
    bool valid2 = check_height(t2);

    if (valid1 && valid2)
        result.distance = std::min(t1, t2);
    else if (valid1)
        result.distance = t1;
    else if (valid2)
        result.distance = t2;

    if (result.distance > 0) {
        result.intersection = ray.at(result.distance);
        Math::Vector3D point_to_axis = result.intersection - m_base;
        double projection = point_to_axis.dot(m_axis);
        Math::Point3D point_on_axis = m_base + (m_axis * projection);
        result.normal = (result.intersection - Math::Point3D(point_on_axis)).normalized();
    }

    // Gérer les caps si le cylindre est limité
    if (!std::isinf(m_height)) {
        Math::Point3D top_center = m_base + m_axis * m_height;
        double denom = ray.getDirection().dot(m_axis);

        if (std::abs(denom) > 1e-6) {
            // Cap inférieur
            double t_bottom = ((m_base - ray.getOrigin()).dot(m_axis)) / denom;
            if (t_bottom > 0) {
                Math::Point3D p = ray.at(t_bottom);
                if ((p - m_base).length_squared() <= m_radius_sq) {
                    if (result.distance < 0 || t_bottom < result.distance) {
                        result.distance = t_bottom;
                        result.intersection = p;
                        result.normal = -m_axis;
                    }
                }
            }

            // Cap supérieur
            double t_top = ((top_center - ray.getOrigin()).dot(m_axis)) / denom;
            if (t_top > 0) {
                Math::Point3D p = ray.at(t_top);
                if ((p - top_center).length_squared() <= m_radius_sq) {
                    if (result.distance < 0 || t_top < result.distance) {
                        result.distance = t_top;
                        result.intersection = p;
                        result.normal = m_axis;
                    }
                }
            }
        }
    }

    return result;
}

std::shared_ptr<IMaterial> Cylinder::getMaterial() const noexcept {
    return m_material;
}
