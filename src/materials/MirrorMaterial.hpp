/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** MirrorMaterial
*/

#ifndef MIRRORMATERIAL_HPP_
#define MIRRORMATERIAL_HPP_
#include "../../includes/Interface/IMaterial.hpp"

class MirrorMaterial : public IMaterial {
   public:
    Color getColor() const override;

   protected:
   private:
};

#endif /* !MIRRORMATERIAL_HPP_ */

