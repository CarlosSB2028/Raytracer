/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** IMaterial
*/

#ifndef IMATERIAL_HPP_
    #define IMATERIAL_HPP_
    #include "Color.hpp"

class IMaterial {
    public:
        virtual ~IMaterial() = default;

        virtual Color getColor() const = 0;
    protected:
    private:
};

#endif /* !IMATERIAL_HPP_ */
