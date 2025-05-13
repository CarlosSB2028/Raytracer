/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Cone Implementation
*/

#include "../includes/Cone.hpp"
#include <cmath>
#include <limits>

Cone::Cone(const Math::Point3D& apex, 
           const Math::Vector3D& axis,
           double angle,
           std::shared_ptr<IMaterial> material, 
           double height)
    : m_apex(apex),
      m_axis(axis.normalized()),
      m_angle(angle),
      m_height(height),
      m_material(material) {
    m_angle_cos_sq = std::cos(angle) * std::cos(angle);
}

hitData Cone::hits(const Math::Ray& ray) const noexcept {
    hitData result;
    result.distance = -1.0;

    const Math::Vector3D oc = ray.getOrigin() - m_apex;
    const double cos_sq = m_angle_cos_sq;

    const Math::Vector3D ray_dir = ray.getDirection();

    double a = ray_dir.dot(m_axis) * ray_dir.dot(m_axis) - cos_sq;
    double b = 2.0 * (ray_dir.dot(m_axis) * oc.dot(m_axis) - ray_dir.dot(oc) * cos_sq);
    double c = oc.dot(m_axis) * oc.dot(m_axis) - oc.dot(oc) * cos_sq;

    double discriminant = b * b - 4 * a * c;
    if (discriminant < 0) return result;

    double sqrt_disc = std::sqrt(discriminant);
    double t1 = (-b - sqrt_disc) / (2.0 * a);
    double t2 = (-b + sqrt_disc) / (2.0 * a);

    // Choisir la première intersection positive
    double t = (t1 > 0) ? t1 : (t2 > 0 ? t2 : -1);

    if (t > 0) {
        Math::Point3D intersection = ray.at(t);
        Math::Vector3D from_apex = intersection - m_apex;

        // Vérifier que l'intersection est dans la bonne direction et dans la hauteur
        double height_projection = from_apex.dot(m_axis);
        if (height_projection < 0 && -height_projection <= m_height) {
            result.distance = t;
            result.intersection = intersection;
            Math::Vector3D normal = (from_apex - m_axis * from_apex.dot(m_axis)).normalized();
            result.normal = normal;
        }
    }

    return result;
}

std::shared_ptr<IMaterial> Cone::getMaterial() const noexcept {
    return m_material;
}
