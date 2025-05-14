/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** ChessboardMaterial
*/

#ifndef CHESSBOARDMATERIAL_HPP_
    #define CHESSBOARDMATERIAL_HPP_
    #include "IMaterial.hpp"

class ChessboardMaterial : public IMaterial {
    public:
        /**
         * @brief Construct a new Chessboard Material
         * 
         * @param color1 First color of the chessboard
         * @param color2 Second color of the chessboard
         * @param scale Scale factor for the chessboard (larger = smaller squares)
         */
        ChessboardMaterial(Color color1 = Color(255, 255, 255), 
                         Color color2 = Color(0, 0, 0), 
                         float scale = 1.0f);
        ~ChessboardMaterial() = default;
        
        /**
         * @brief Get the base color (will return color1)
         */
        Color getColor() const override;
        
        /**
         * @brief Get the color at a specific point using chessboard pattern
         */
        Color getColorAt(const Math::Point3D& point) const override;
        
        /**
         * @brief Get the material type
         */
        MaterialType getType() const override { return CHESSBOARD; }
        
    private:
        Color _color1;    // First color (typically white)
        Color _color2;    // Second color (typically black)
        float _scale;     // Scale factor for the chessboard pattern
};

#endif /* !CHESSBOARDMATERIAL_HPP_ */
