/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** ConePlugin
*/

#include <iostream>
#include "../../includes/Cone.hpp"
#include "../../includes/FlatColorMaterial.hpp"
#include "../../includes/MirrorMaterial.hpp"
#include "../Exceptions/RayTracerException.hpp"
#include "../plugin/PrimitiveFactory.hpp"

std::shared_ptr<IPrimitive> createCone(const libconfig::Setting &setting) {
    try {
        Math::Point3D apex;
        Math::Vector3D axis;
        double angle;
        double height;

        if (setting.exists("apex")) {
            const libconfig::Setting &a = setting["apex"];
            int x = a["x"];
            int y = a["y"];
            int z = a["z"];
            apex = Math::Point3D(x, y, z);
        } else {
            throw SettingNotFoundException((setting.getPath() + ".apex"));
        }

        if (setting.exists("axis")) {
            const libconfig::Setting &a = setting["axis"];
            int x = a["x"];
            int y = a["y"];
            int z = a["z"];
            axis = Math::Vector3D(x, y, z);
        } else {
            throw SettingNotFoundException((setting.getPath() + ".axis"));
        }

        if (setting.exists("angle")) {
            angle = (double)((int)setting["angle"]);
        } else {
            throw SettingNotFoundException((setting.getPath() + ".angle"));
        }

        if (setting.exists("height")) {
            height = (double)((int)setting["height"]);
        } else {
            height = std::numeric_limits<double>::infinity();
        }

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

        return std::make_shared<Cone>(apex, axis, angle, material, height);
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
    PrimitiveFactory::getInstance().registerType("cone", createCone);
}

extern "C" const char *getPluginInfo() {
    return "Cone Primitive Plugin v1.0";
}
