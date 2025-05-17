/*
** EPITECH PROJECT, 2025
** AmbientLightPlugin.cpp
** File description:
** _
*/

#include <iostream>
#include "../Exceptions/RayTracerException.hpp"
#include "../factories/LightFactory.hpp"
#include "../lights/AmbientLight.hpp"

std::unique_ptr<ILight> createAmbientLight(const libconfig::Setting &setting) {
    try {
        auto light = std::make_unique<AmbientLight>();

        if (setting.exists("intensity")) {
            double intensity = static_cast<double>(setting["intensity"]);
            light->setIntensity(static_cast<float>(intensity));
        } else {
            std::cerr << "No intensity found, setting to 0.0" << std::endl;
            light->setIntensity(0.0f);
        }

        if (setting.exists("color")) {
            const libconfig::Setting &col = setting["color"];
            int r, g, b;
            if (col.lookupValue("r", r) && col.lookupValue("g", g) &&
                col.lookupValue("b", b)) {
                light->setColor(static_cast<float>(r), static_cast<float>(g),
                    static_cast<float>(b));
            } else {
                std::cerr << "Error: Could not read color values" << std::endl;
                light->setColor(255.0f, 255.0f, 255.0f);
            }
        } else {
            light->setColor(255.0f, 255.0f, 255.0f);
        }

        return light;
    } catch (const libconfig::SettingNotFoundException &e) {
        std::cerr << "Missing setting in sphere config: " << e.getPath()
                  << std::endl;
        throw SettingNotFoundException(e);
    } catch (const libconfig::SettingTypeException &e) {
        std::cerr << "Type error in sphere config: " << e.getPath()
                  << std::endl;
        throw SettingTypeException(e);
    }
}

extern "C" void registerPlugin() {
    LightFactory::getInstance().registerType("ambient", createAmbientLight);
}

extern "C" const char *getPluginInfo() {
    return "Ambient Light Plugin v1.0";
}
