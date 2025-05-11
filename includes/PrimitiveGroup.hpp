/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** PrimitiveGroup
*/

#ifndef PrimitiveGroup_HPP_
    #define PrimitiveGroup_HPP_
    #include "IPrimitive.hpp"
    #include <vector>
    #include <memory>

class PrimitiveGroup : public IPrimitive {
    public:
        hitData hits(const Math::Ray& ray) const override;
        std::shared_ptr<IMaterial> getMaterial() const override;
        void add(std::shared_ptr<IPrimitive> primitive);
        const std::vector<std::shared_ptr<IPrimitive>>& getPrimitives() const;

    private:
        std::vector<std::shared_ptr<IPrimitive>> _primitives;
};

#endif /* !PrimitiveGroup_HPP_ */
