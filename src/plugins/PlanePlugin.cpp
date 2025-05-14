/*
** EPITECH PROJECT, 2025
** PlanePlugin.cpp
** File description:
** _
*/

#include <iostream>
#include <libconfig.h++>
#include "../../includes/FlatColorMaterial.hpp"
#include "../../includes/MirrorMaterial.hpp"
#include "../../includes/Plane.hpp"
#include "../Exceptions/RayTracerException.hpp"
#include "../plugin/PrimitiveFactory.hpp"

std::shared_ptr<IPrimitive> createPlane(const libconfig::Setting &setting) {
    try {
        Math::Point3D origin;
        Math::Vector3D normal;

        if (setting.exists("origin")) {
            const libconfig::Setting &o = setting["origin"];
            int x = o["x"];
            int y = o["y"];
            int z = o["z"];
            origin = Math::Point3D(x, y, z);
        } else {
            if (setting.exists("axis") && setting.exists("position")) {
                std::string axis = setting["axis"].c_str();
                int position = setting["position"];

                origin = Math::Point3D(0, 0, 0);
                normal = Math::Vector3D(0, 0, 0);

                if (axis == "X" || axis == "x") {
                    origin.x = position;
                    normal.x = 1;
                } else if (axis == "Y" || axis == "y") {
                    origin.y = position;
                    normal.y = 1;
                } else if (axis == "Z" || axis == "z") {
                    origin.z = position;
                    normal.z = 1;
                } else {
                    throw SettingNotFoundException(
                        "Invalid axis in plane config: " + axis);
                }
            } else {
                throw SettingNotFoundException((setting.getPath() + ".origin"));
            }
        }

        if (normal.x == 0 && normal.y == 0 && normal.z == 0) {
            if (setting.exists("normal")) {
                const libconfig::Setting &n = setting["normal"];
                int x = n["x"];
                int y = n["y"];
                int z = n["z"];
                normal = Math::Vector3D(x, y, z);
            } else {
                throw SettingNotFoundException((setting.getPath() + ".normal"));
            }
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

        return std::make_shared<Plane>(origin, normal, material);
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
    PrimitiveFactory::getInstance().registerType("plane", createPlane);
}

extern "C" const char *getPluginInfo() {
    return "Plane Primitive Plugin v1.0";
}
