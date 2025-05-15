/*
** EPITECH PROJECT, 2025
** PrimitiveFactory.hpp
** File description:
** _
*/

#ifndef PRIMITIVE_FACTORY_HPP
#define PRIMITIVE_FACTORY_HPP

#include <functional>
#include <libconfig.h++>
#include <map>
#include <memory>
#include <string>
#include "../../includes/Interface/IPrimitive.hpp"

class PrimitiveFactory {
   public:
    using CreateFunc =
        std::function<std::shared_ptr<IPrimitive>(const libconfig::Setting &)>;

    static PrimitiveFactory &getInstance();

    void registerType(const std::string &type, CreateFunc createFunc);

    std::shared_ptr<IPrimitive> createPrimitive(
        const std::string &type, const libconfig::Setting &setting) const;

    bool isTypeRegistered(const std::string &type) const;

    std::vector<std::string> getRegisteredTypes() const;

   private:
    PrimitiveFactory() = default;
    PrimitiveFactory(const PrimitiveFactory &) = delete;
    PrimitiveFactory &operator=(const PrimitiveFactory &) = delete;

    std::map<std::string, CreateFunc> _factories;
};

#endif  // PRIMITIVE_FACTORY_HPP
