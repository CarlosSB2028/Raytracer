/*
** EPITECH PROJECT, 2025
** MandelBulb.hpp
** File description:
** _
*/

#ifndef MANDELBULB_HPP
#define MANDELBULB_HPP

#include "./Fractal.hpp"

class Mandelbulb : public Fractal {
   public:
    Mandelbulb(std::shared_ptr<IMaterial> material, double power = 8.0);

    double distance(const Math::Point3D &point) const override;

   private:
    double _power;
    double _bailout;
};

#endif  // MANDELBULB_HPP
