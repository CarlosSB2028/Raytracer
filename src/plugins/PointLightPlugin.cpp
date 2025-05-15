/*
** EPITECH PROJECT, 2025
** PointLightPlugin.cpp
** File description:
** _
*/

#include <iostream>
#include <string>
#include "../Exceptions/RayTracerException.hpp"
#include "../factories/LightFactory.hpp"
#include "../lights/PointLight.hpp"

std::unique_ptr<ILight> createPointLight(const libconfig::Setting &setting) {
    try {
        auto light = std::make_unique<PointLight>();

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

        if (setting.exists("position")) {
            const libconfig::Setting &pos = setting["position"];
            int x, y, z;
            if (pos.lookupValue("x", x) && pos.lookupValue("y", y) &&
                pos.lookupValue("z", z)) {
                light->setPosition(static_cast<float>(x), static_cast<float>(y),
                    static_cast<float>(z));
            } else {
                std::cerr << "Error: Could not read position values"
                          << std::endl;
                throw SettingTypeException("wow thats indeed a fcking error");
            }
        } else {
            throw SettingNotFoundException((setting.getPath() + ".position"));
        }

        if (setting.exists("reach")) {
            int reach = setting["reach"];
            light->setReach(static_cast<float>(reach));
        } else {
            light->setReach(500.0f);
        }
        if (setting.exists("diffuseCoeff")) {
            float diffuseCoeff = setting["diffuseCoeff"];
            light->setDiffuseCoeff(diffuseCoeff);
        } else {
            light->setDiffuseCoeff(0.0f);
        }
        if (setting.exists("specularCoeff")) {
            float specularCoeff = setting["specularCoeff"];
            light->setSpecularCoeff((specularCoeff));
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
        throw SettingTypeException(e);
    }
}

extern "C" void registerPlugin() {
    LightFactory::getInstance().registerType("point", createPointLight);
}

extern "C" const char *getPluginInfo() {
    return "Point Light Plugin v1.0";
}
