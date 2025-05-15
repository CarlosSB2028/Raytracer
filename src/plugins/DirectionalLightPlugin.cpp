/*
** EPITECH PROJECT, 2025
** DirectionalLightPlugin.cpp
** File description:
** _
*/

#include <iostream>
#include "../Exceptions/RayTracerException.hpp"
#include "../factories/LightFactory.hpp"
#include "../lights/DirectionalLight.hpp"

std::unique_ptr<ILight> createDirectionalLight(
    const libconfig::Setting &setting) {
    try {
        auto light = std::make_unique<DirectionalLight>();

        if (setting.exists("intensity")) {
            double intensity = setting["intensity"];
            light->setIntensity(static_cast<float>(intensity));
        } else {
            light->setIntensity(0.8f);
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

        if (setting.exists("direction")) {
            const libconfig::Setting &dir = setting["direction"];
            int x, y, z;
            if (dir.lookupValue("x", x) && dir.lookupValue("y", y) &&
                dir.lookupValue("z", z)) {
                light->setDirection(static_cast<float>(x),
                    static_cast<float>(y), static_cast<float>(z));
            } else {
                std::cerr << "Error: Could not read direction values"
                          << std::endl;
                light->setDirection(0.0f, -1.0f, 0.0f);
            }
        } else {
            light->setDirection(0.0f, -1.0f, 0.0f);
        }

        if (setting.exists("diffuseCoeff")) {
            float diffuseCoeff = setting["diffuseCoeff"];
            light->setDiffuseCoeff(diffuseCoeff);
        } else {
            light->setDiffuseCoeff(0.0f);
        }
        if (setting.exists("specularCoeff")) {
            float specularCoeff = setting["specularCoeff"];
            light->setSpecularCoeff(specularCoeff);
        } else {
            light->setSpecularCoeff(0.0f);
        }
        if (setting.exists("shininess")) {
            int shininess = setting["shininess"];
            light->setShininess(static_cast<float>(shininess));
        } else {
            light->setShininess(0.0f);
        }

        return light;

    } catch (const libconfig::SettingNotFoundException &e) {
        std::cerr << "Missing setting in sphere config: " << e.getPath()
                  << std::endl;
        throw SettingNotFoundException(e);
    } catch (const libconfig::SettingTypeException &e) {
        std::cerr << "Type error in sphere config: " << e.getPath()
                  << std::endl;
        auto defaultLight = std::make_unique<DirectionalLight>();
        defaultLight->setIntensity(0.8f);
        defaultLight->setColor(255.0f, 255.0f, 255.0f);
        defaultLight->setDirection(-1.0f, -1.0f, -1.0f);
        throw SettingTypeException(e);
    }
}

extern "C" void registerPlugin() {
    LightFactory::getInstance().registerType(
        "directional", createDirectionalLight);
}

extern "C" const char *getPluginInfo() {
    return "Directional Light Plugin v1.0";
}
