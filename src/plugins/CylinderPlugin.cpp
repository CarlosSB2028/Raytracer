/*
** EPITECH PROJECT, 2025
** CylinderPlugin.cpp
** File description:
** _
*/

#include <iostream>
#include "../../includes/Cylinder.hpp"
#include "../../includes/FlatColorMaterial.hpp"
#include "../../includes/LimitedCylinder.hpp"
#include "../../includes/MirrorMaterial.hpp"
#include "../Exceptions/RayTracerException.hpp"
#include "../plugin/PrimitiveFactory.hpp"

std::shared_ptr<IPrimitive> createCylinder(const libconfig::Setting &setting) {
    try {
        Math::Point3D base;
        Math::Vector3D axis;
        double radius;
        double height;
        bool isLimited = false;

        if (setting.exists("base")) {
            const libconfig::Setting &b = setting["base"];
            int x = b["x"];
            int y = b["y"];
            int z = b["z"];
            base = Math::Point3D(x, y, z);
        } else {
            throw SettingNotFoundException((setting.getPath() + ".base"));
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

        if (setting.exists("radius")) {
            radius = (double)((int)setting["radius"]);
        } else {
            throw SettingNotFoundException((setting.getPath() + ".radius"));
        }

        if (setting.exists("height")) {
            isLimited = true;
            height = (double)((int)setting["height"]);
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

        if (isLimited) {
            return std::make_shared<LimitedCylinder>(
                base, axis, radius, height, material);
        } else {
            return std::make_shared<Cylinder>(base, axis, radius, material);
        }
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
    PrimitiveFactory::getInstance().registerType("cylinder", createCylinder);
}

extern "C" const char *getPluginInfo() {
    return "Cylinder Primitive Plugin v1.0";
}
