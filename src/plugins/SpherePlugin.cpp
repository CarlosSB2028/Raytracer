/*
** EPITECH PROJECT, 2025
** SpherePlugin.cpp
** File description:
** _
*/

#include <iostream>
#include "../../includes/FlatColorMaterial.hpp"
#include "../../includes/MirrorMaterial.hpp"
#include "../../includes/Sphere.hpp"
#include "../Exceptions/RayTracerException.hpp"
#include "../plugin/PrimitiveFactory.hpp"

std::shared_ptr<IPrimitive> createSphere(const libconfig::Setting &setting) {
    try {
        int x = setting["x"];
        int y = setting["y"];
        int z = setting["z"];
        int r = setting["r"];

        std::shared_ptr<IMaterial> material;

        if (setting.exists("material")) {
            std::string materialType = setting["material"].c_str();
            if (materialType == "mirror") {
                material = std::make_shared<MirrorMaterial>();
            } else {
                std::cerr << "Unknown material type: " << materialType
                          << std::endl;
                material =
                    std::make_shared<FlatColorMaterial>(Color(255, 255, 255));
            }
        } else if (setting.exists("color")) {
            const libconfig::Setting &col = setting["color"];
            int r = col["r"];
            int g = col["g"];
            int b = col["b"];
            material = std::make_shared<FlatColorMaterial>(Color(r, g, b));
        } else {
            material =
                std::make_shared<FlatColorMaterial>(Color(255, 255, 255));
        }

        return std::make_shared<Sphere>(Math::Vector3D(x, y, z), r, material);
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
    PrimitiveFactory::getInstance().registerType("sphere", createSphere);
}

extern "C" const char *getPluginInfo() {
    return "Sphere Primitive Plugin v1.0";
}
