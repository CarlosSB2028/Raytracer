/*
** EPITECH PROJECT, 2025
** LightFactory.hpp
** File description:
** _
*/

#ifndef LIGHT_FACTORY_HPP
#define LIGHT_FACTORY_HPP

#include <functional>
#include <libconfig.h++>
#include <map>
#include <memory>
#include <string>
#include "../../includes/Interface/ILight.hpp"

class LightFactory {
   public:
    using CreateFunc =
        std::function<std::unique_ptr<ILight>(const libconfig::Setting &)>;

    static LightFactory &getInstance();

    void registerType(const std::string &type, CreateFunc createFunc);

    std::unique_ptr<ILight> createLight(
        const std::string &type, const libconfig::Setting &setting) const;

    bool isTypeRegistered(const std::string &type) const;

    std::vector<std::string> getRegisteredTypes() const;

   private:
    LightFactory() = default;
    LightFactory(const LightFactory &) = delete;
    LightFactory &operator=(const LightFactory &) = delete;

    std::map<std::string, CreateFunc> _factories;
};

#endif  // LIGHT_FACTORY_HPP
