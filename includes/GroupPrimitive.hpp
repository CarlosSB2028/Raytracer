/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** GroupPrimitive
*/

#ifndef GROUPPRIMITIVE_HPP_
    #define GROUPPRIMITIVE_HPP_
    #include "IPrimitive.hpp"
    #include <memory>

class GroupPrimitive : public IPrimitive {
    public:
        GroupPrimitive() = default;
        GroupPrimitive(const GroupPrimitive&) = default;
        GroupPrimitive& operator=(const GroupPrimitive&) = default;
        ~GroupPrimitive() noexcept override = default;

        hitData hits(const Math::Ray &ray) const override;
        Color getColor() const override;

        void addPrimitive(std::unique_ptr<IPrimitive> primitive);
    protected:
    private:
    std::vector<std::unique_ptr<IPrimitive>> _primitives;
};

#endif /* !GROUPPRIMITIVE_HPP_ */
