/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** ChessboardMaterial
*/

#ifndef CHESSBOARDMATERIAL_HPP_
    #define CHESSBOARDMATERIAL_HPP_
    #include "../../includes/Interface/IMaterial.hpp"
    #include "../../includes/Color.hpp"

class ChessboardMaterial : public IMaterial {
    public:
        ChessboardMaterial(Color color1 = Color(255, 255, 255),
                         Color color2 = Color(0, 0, 0),
                         float scale = 1.0f);
        ~ChessboardMaterial() = default;

        Color getColor() const override;

        Color getColorAt(const Math::Point3D& point) const override;

        MaterialType getType() const override { return CHESSBOARD; }
    private:
        Color _color1;
        Color _color2;
        float _scale;
};

#endif /* !CHESSBOARDMATERIAL_HPP_ */
