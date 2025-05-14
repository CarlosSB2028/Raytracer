/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Sphere
*/

#include "./Sphere.hpp"
#include <iostream>

Sphere::Sphere(const Math::Vector3D &position, int radius,
    std::shared_ptr<IMaterial> material)
    : _center(position), _radius(radius), _material(material) {
}

hitData Sphere::hits(const Math::Ray &ray) const {
    Math::Vector3D occ = Math::Vector3D(ray.getOrigin().x - _center.x,
        ray.getOrigin().y - _center.y, ray.getOrigin().z - _center.z);
    Math::Vector3D oc = Math::Vector3D(occ.x, occ.y, occ.z);
    double a = ray.getDirection().dot(ray.getDirection());
    double b = 2.0 * oc.dot(ray.getDirection());
    double c = oc.dot(oc) - _radius * _radius;
    double discriminant = b * b - 4 * a * c;
    hitData data;
    data.distance = -1;

    if (discriminant < 0)
        return data;
    else {
        double sqrtDiscriminant = sqrt(discriminant);
        double t1 = (-b - sqrtDiscriminant) / (2.0 * a);
        double t2 = (-b + sqrtDiscriminant) / (2.0 * a);

        // Return the smallest positive solution > 0.1
        if (t1 > 0.00001) {
            data.distance = t1;
        } else if (t2 > 0.00001) {
            data.distance = t2;
        }

        if (data.distance > 0) {
            data.intersection = Math::Point3D(
                ray.getOrigin().x + data.distance * ray.getDirection().x,
                ray.getOrigin().y + data.distance * ray.getDirection().y,
                ray.getOrigin().z + data.distance * ray.getDirection().z);

            // Calculate the normal vector at the point of impact
            Math::Vector3D normal =
                Math::Vector3D(data.intersection.x - _center.x,
                    data.intersection.y - _center.y,
                    data.intersection.z - _center.z)
                    .normalized();
            data.normal = normal;
        }
        return data;
    }
}

std::shared_ptr<IMaterial> Sphere::getMaterial() const {
    return _material;
}

Math::Vector3D Sphere::getPosition() const {
    return _center;
}

double Sphere::getRadius() const {
    return _radius;
}
