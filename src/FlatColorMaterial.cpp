/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** FlatColorMaterial
*/

#include "../includes/FlatColorMaterial.hpp"

FlatColorMaterial::FlatColorMaterial(Color c) : _color(c)
{
}

Color FlatColorMaterial::getColor() const
{
    return _color;
}
