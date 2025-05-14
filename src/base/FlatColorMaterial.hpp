/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** FlatColorMaterial
*/

#pragma once
#include "../../includes/Interface/IMaterial.hpp"

class FlatColorMaterial : public IMaterial {
   public:
    FlatColorMaterial(Color c);

    Color getColor() const override;

   private:
    Color _color;
};
