/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Color
*/

#ifndef COLOR_HPP_
#define COLOR_HPP_
#include <SFML/Graphics.hpp>

class Color {
   public:
    int r, g, b;

    Color(int red = 0, int green = 0, int blue = 0)
        : r(red), g(green), b(blue) {
    }

    Color operator=(const sf::Color &other) {
        r = other.r;
        g = other.g;
        b = other.b;
        return *this;
    }
    // Overload the + operator for color addition
    Color operator+(const Color &other) const {
        return Color(r + other.r, g + other.g, b + other.b);
    }

    // Overload the * operator for color multiplication
    Color operator*(float scalar) const {  // scalar between 0 and 1
        return Color(static_cast<int>(r * scalar), static_cast<int>(g * scalar),
            static_cast<int>(b * scalar));
    }

    Color operator*=(Color other) {
        r = static_cast<int>(r * other.r / 255);
        g = static_cast<int>(g * other.g / 255);
        b = static_cast<int>(b * other.b / 255);
        return *this;
    }

    Color operator*(const Color &other) const {
        return Color(static_cast<int>(r * other.r / 255),
            static_cast<int>(g * other.g / 255),
            static_cast<int>(b * other.b / 255));
    }
};

#endif /* !COLOR_HPP_ */
