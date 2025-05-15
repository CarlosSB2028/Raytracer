/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Improved LimitedCylinder implementation
*/

#include "./LimitedCylinder.hpp"
#include <cmath>
#include <limits>

LimitedCylinder::LimitedCylinder(const Math::Point3D &base,
    const Math::Vector3D &axis, double radius, double height,
    std::shared_ptr<IMaterial> material)
    : m_base(base),
      m_axis(axis.normalized()),
      m_radius(radius),
      m_height(height),
      m_material(material) {
}

hitData LimitedCylinder::hits(const Math::Ray &ray) const noexcept {
    hitData result;
    result.distance = -1.0;
    double min_distance = std::numeric_limits<double>::max();

    const Math::Vector3D oc = ray.getOrigin() - m_base;
    const double doc = oc.dot(m_axis);
    const double ddir = ray.getDirection().dot(m_axis);

    // Check limitedCylinder caps
    if (std::abs(ddir) > 1e-6) {
        // Bottom cap
        double t_bottom = -doc / ddir;
        if (t_bottom > 0) {
            Math::Point3D p = ray.at(t_bottom);
            if ((p - m_base).length_squared() <= m_radius * m_radius) {
                min_distance = t_bottom;
                result.distance = t_bottom;
                result.intersection = p;
                result.normal = Math::Vector3D(-m_axis.x, -m_axis.y, -m_axis.z);
            }
        }

        // Top cap
        double t_top = (m_height - doc) / ddir;
        if (t_top > 0 && t_top < min_distance) {
            Math::Point3D p = ray.at(t_top);
            Math::Point3D top_center = m_base + m_axis * m_height;
            if ((p - top_center).length_squared() <= m_radius * m_radius) {
                min_distance = t_top;
                result.distance = t_top;
                result.intersection = p;
                result.normal = m_axis;
            }
        }
    }

    // Check cylindrical surface
    Math::Vector3D ray_dir_cross_axis = ray.getDirection().cross(m_axis);
    Math::Vector3D oc_cross_axis = oc.cross(m_axis);

    double a = ray_dir_cross_axis.dot(ray_dir_cross_axis);
    double b = 2.0 * ray_dir_cross_axis.dot(oc_cross_axis);
    double c = oc_cross_axis.dot(oc_cross_axis) - m_radius * m_radius;

    double discriminant = b * b - 4 * a * c;
    if (discriminant >= 0) {
        double sqrt_disc = std::sqrt(discriminant);
        double t1 = (-b - sqrt_disc) / (2.0 * a);
        double t2 = (-b + sqrt_disc) / (2.0 * a);

        auto check_height = [&](double t) {
            if (t <= 0)
                return false;
            Math::Point3D p = ray.at(t);
            double h = (p - m_base).dot(m_axis);
            return (h >= 0 && h <= m_height);
        };

        if (check_height(t1) && t1 < min_distance) {
            min_distance = t1;
            result.distance = t1;
            result.intersection = ray.at(t1);
            result.normal =
                (result.intersection - m_base -
                    m_axis * (m_axis.dot(result.intersection - m_base)))
                    .normalized();
        } else if (check_height(t2) && t2 < min_distance) {
            min_distance = t2;
            result.distance = t2;
            result.intersection = ray.at(t2);
            result.normal =
                (result.intersection - m_base -
                    m_axis * (m_axis.dot(result.intersection - m_base)))
                    .normalized();
        }
    }

    return result;
}

std::shared_ptr<IMaterial> LimitedCylinder::getMaterial() const noexcept {
    return m_material;
}
