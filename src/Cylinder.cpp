/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Cylinder implementation
*/

#include "../includes/Cylinder.hpp"
#include <cmath>

Cylinder::Cylinder(const Math::Point3D &base_center, const Math::Vector3D &axis, double radius, double height, std::shared_ptr<IMaterial> material)
    : _base_center(base_center), _axis(axis.normalized()), _radius(radius), _height(height), _material(material)
{
    updateTransform();
}

// Transformations
void Cylinder::rotate(const Math::Vector3D &rotation)
{
    _axis = _transform.transformVector(_axis).normalized();
    updateTransform();
}

void Cylinder::translate(const Math::Vector3D &translation)
{
    _base_center = _base_center + translation;
    updateTransform();
}

// Mise à jour des matrices de transformation
void Cylinder::updateTransform()
{
    Math::Vector3D up(0, 1, 0); // Axe Y par défaut
    Math::Vector3D rotation_axis = up.cross(_axis).normalized();
    double angle = acos(up.dot(_axis));

    _transform = Math::Matrix4x4().fromRotationTranslation(rotation_axis * angle, _base_center);
    // Calcul de l'inverse (simplifié ici, en pratique utiliser une vraie inversion)
    _invTransform = _transform; // À remplacer par une inversion réelle si nécessaire
}

// Intersection rayon-cylindre (avec transformations)
hitData Cylinder::hits(const Math::Ray &ray) const
{
    // Transforme le rayon dans l'espace local du cylindre
    Math::Ray localRay(
        _invTransform.transformPoint(ray.getOrigin()),
        _invTransform.transformVector(ray.getDirection()).normalized());

    hitData result;
    result.distance = -1;

    // Équation du cylindre aligné avec Y dans l'espace local
    double a = localRay.getDirection().x * localRay.getDirection().x + localRay.getDirection().z * localRay.getDirection().z;
    double b = 2 * (localRay.getOrigin().x * localRay.getDirection().x + localRay.getOrigin().z * localRay.getDirection().z);
    double c = localRay.getOrigin().x * localRay.getOrigin().x + localRay.getOrigin().z * localRay.getOrigin().z - _radius * _radius;

    double discriminant = b * b - 4 * a * c;
    if (discriminant < 0)
        return result;

    double sqrt_discriminant = std::sqrt(discriminant);
    double t1 = (-b - sqrt_discriminant) / (2 * a);
    double t2 = (-b + sqrt_discriminant) / (2 * a);

    // Vérifie les hauteurs
    auto check_height = [&](double t)
    {
        if (t < 0)
            return false;
        Math::Point3D p = localRay.getOrigin() + localRay.getDirection() * t;
        return (p.y >= 0 && p.y <= _height);
    };

    double t = (check_height(t1)) ? t1 : (check_height(t2)) ? t2
                                                            : -1;
    if (t < 0)
        return result;

    // Transforme le résultat dans l'espace global
    result.distance = t;
    result.intersection = _transform.transformPoint(localRay.getOrigin() + localRay.getDirection() * t);

    // Calcule la normale (dans l'espace local puis transformée)
    Math::Point3D localHit = localRay.getOrigin() + localRay.getDirection() * t;
    Math::Vector3D localNormal(localHit.x, 0, localHit.z);
    result.normal = _transform.transformVector(localNormal).normalized();

    return result;
}

std::shared_ptr<IMaterial> Cylinder::getMaterial() const
{
    return _material;
}