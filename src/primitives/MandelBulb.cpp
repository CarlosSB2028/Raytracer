/*
** EPITECH PROJECT, 2025
** MandelBulb.cpp
** File description:
** _
*/

#include "./MandelBulb.hpp"
#include <cmath>

Mandelbulb::Mandelbulb(std::shared_ptr<IMaterial> material, double power)
    : Fractal(material), _power(power), _bailout(2.0) {
    _maxIterations = 10;
}

double Mandelbulb::distance(const Math::Point3D &point) const {
    Math::Point3D z = point;
    double dr = 1.0;
    double r = 0.0;

    for (int i = 0; i < _maxIterations; i++) {
        r = z.distance_to(Math::Point3D(0, 0, 0));

        if (r > _bailout)
            break;

        // Convert to polar coordinates
        double theta = acos(z.z / r);
        double phi = atan2(z.y, z.x);

        // Scale and rotate the point
        double zr = pow(r, _power);
        theta = theta * _power;
        phi = phi * _power;

        // Convert back to Cartesian coordinates
        z.x = zr * sin(theta) * cos(phi) + point.x;
        z.y = zr * sin(theta) * sin(phi) + point.y;
        z.z = zr * cos(theta) + point.z;

        // For estimating distance
        dr = dr * _power * pow(r, _power - 1);
    }

    // Distance estimator
    return 0.5 * log(r) * r / dr;
}
