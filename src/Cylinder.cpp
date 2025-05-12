/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Cylinder
*/

#include "../includes/Cylinder.hpp"
#include <cmath>

Cylinder::Cylinder(const Math::Point3D& base, 
                   const Math::Vector3D& axis,
                   double radius,
                   double height,
                   std::shared_ptr<IMaterial> material)
    : m_base(base),
      m_axis(axis.normalized()),
      m_radius(radius),
      m_radius_sq(radius * radius),
      m_height(height),
      m_material(material) {}

hitData Cylinder::hits(const Math::Ray& ray) const noexcept {
    hitData result;
    result.distance = -1.0;

    const Math::Vector3D oc = ray.getOrigin() - m_base;
    const double doc = oc.dot(m_axis);
    const double ddir = ray.getDirection().dot(m_axis);

    // Surface courbe
    const double a = ray.getDirection().dot(ray.getDirection()) - ddir * ddir;
    const double b = 2.0 * (oc.dot(ray.getDirection()) - doc * ddir);
    const double c = oc.dot(oc) - doc * doc - m_radius_sq;

    const double discriminant = b*b - 4*a*c;
    if (discriminant < 0) return result;

    const double sqrt_disc = std::sqrt(discriminant);
    const double inv_a = 0.5 / a;
    double t1 = (-b - sqrt_disc) * inv_a;
    double t2 = (-b + sqrt_disc) * inv_a;

    auto check_height = [&](double t) {
        if (t < 0) return false;
        const double h = doc + t * ddir;
        return (h >= 0 && h <= m_height);
    };

    // Bases
    if (std::abs(ddir) > m_dot_threshold) {
        // Base inférieure
        double t_base = -doc / ddir;
        if (t_base > 0) {
            Math::Point3D p = ray.getOrigin() + ray.getDirection() * t_base;
            if ((p - m_base).dot(p - m_base) - doc*doc <= m_radius_sq) {
                result.distance = t_base;
                result.intersection = p;
                result.normal = m_axis * -1.0;
                return result;
            }
        }

        // Base supérieure
        double t_top = (m_height - doc) / ddir;
        if (t_top > 0) {
            Math::Point3D p = ray.getOrigin() + ray.getDirection() * t_top;
            if ((p - (m_base + m_axis*m_height)).dot(p - (m_base + m_axis*m_height)) <= m_radius_sq) {
                result.distance = t_top;
                result.intersection = p;
                result.normal = m_axis;
                return result;
            }
        }
    }

    // Surface latérale
    double t = check_height(t1) ? t1 : (check_height(t2) ? t2 : -1);
    if (t < 0) return result;

    result.distance = t;
    result.intersection = ray.getOrigin() + ray.getDirection() * t;
    result.normal = ((result.intersection - m_base) - m_axis*(m_axis.dot(result.intersection - m_base))).normalized();

    return result;
}

std::shared_ptr<IMaterial> Cylinder::getMaterial() const noexcept {
    return m_material;
}