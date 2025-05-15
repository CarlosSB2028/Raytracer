/*
** EPITECH PROJECT, 2025
** PlanePlugin.cpp
** File description:
** Plane
*/

#include "../primitives/Plane.hpp"
#include "../base/FlatColorMaterial.hpp"
#include "../materials/MirrorMaterial.hpp"
#include "../materials/ChessboardMaterial.hpp"
#include "../materials/TransparentMaterial.hpp"
#include "../materials/RefractiveMaterial.hpp"
#include "../materials/PerlinNoiseMaterial.hpp"
#include "../factories/PrimitiveFactory.hpp"
#include "../Exceptions/RayTracerException.hpp"
#include "../math/Matrix4x4.hpp"
#include <iostream>

std::shared_ptr<IPrimitive> createPlane(const libconfig::Setting &setting) {
    try {
        Math::Point3D origin;
        Math::Vector3D normal;

        
        // Origin
        if (setting.exists("origin")) {
            const libconfig::Setting &o = setting["origin"];
            int x = o["x"];
            int y = o["y"];
            int z = o["z"];
            origin = Math::Point3D(x, y, z);
        } else {
            throw SettingNotFoundException((setting.getPath() + ".origin"));
        }

        // Normal
        if (setting.exists("normal")) {
            const libconfig::Setting &n = setting["normal"];
            int x = n["x"];
            int y = n["y"];
            int z = n["z"];
            normal = Math::Vector3D(x, y, z);
        } else {
            throw SettingNotFoundException((setting.getPath() + ".normal"));
        }

        // Material (Optional, defaults to white if not specified)
         std::shared_ptr<IMaterial> material;

        if (setting.exists("material")) {
            std::string matType = setting["material"].c_str();

            if (matType == "mirror") {
                material = std::make_shared<MirrorMaterial>();
            }
            else if (matType == "chessboard") {
                const libconfig::Setting &col1 = setting["color1"];
                Color color1(col1["r"], col1["g"], col1["b"]);

                const libconfig::Setting &col2 = setting["color2"];
                Color color2(col2["r"], col2["g"], col2["b"]);

                material = std::make_shared<ChessboardMaterial>(color1, color2);
            }
            else if (matType == "transparent") {
                const libconfig::Setting &col = setting["color"];
                Color color(col["r"], col["g"], col["b"]);
                float refractionIndex = setting["refractionIndex"];
                material = std::make_shared<TransparentMaterial>(color, refractionIndex);
            }
            else if (matType == "refractive") {
                const libconfig::Setting &col = setting["color"];
                Color color(col["r"], col["g"], col["b"]);
                float refractionIndex = setting["refractionIndex"];
                material = std::make_shared<RefractiveMaterial>(color, refractionIndex);
            }
            else if (matType == "perlin") {
                const libconfig::Setting &col1 = setting["color1"];
                Color color1(col1["r"], col1["g"], col1["b"]);

                const libconfig::Setting &col2 = setting["color2"];
                Color color2(col2["r"], col2["g"], col2["b"]);

                float scale = setting["scale"];
                float turbulence = setting["turbulence"];

                material = std::make_shared<PerlinNoiseMaterial>(color1, color2, scale, turbulence);
            }
            else {
                std::cerr << "Unknown material type: " << matType << std::endl;
                material = std::make_shared<FlatColorMaterial>(Color(255, 255, 255));
            }
        }
        else if (setting.exists("color")) {
            const libconfig::Setting &col = setting["color"];
            material = std::make_shared<FlatColorMaterial>(Color(col["r"], col["g"], col["b"]));
        }
        else {
            material = std::make_shared<FlatColorMaterial>(Color(255, 255, 255));
        }

        // Transformations (Optional)
        Math::Matrix4x4 transform = Math::Matrix4x4::Identity();
        if (setting.exists("transform")) {
            const libconfig::Setting &t = setting["transform"];
        
            // Utilisation d'une fonction lambda pour simplifier
            // Utilisation d'une fonction lambda pour simplifier
            auto getValue = [&](const libconfig::Setting &parent, const std::string &key, double defaultValue) -> double {
                if (parent.exists(key)) {
                    try {
                        if (parent[key].getType() == libconfig::Setting::TypeInt) {
                            return static_cast<double>(static_cast<int>(parent[key]));
                        } else if (parent[key].getType() == libconfig::Setting::TypeFloat) {
                            return static_cast<double>(parent[key]);
                        }
                    } catch (const libconfig::SettingTypeException &) {
                        std::cerr << "Type error in transform setting: " << parent.getPath() << "." << key << std::endl;
                    }
                }
                return defaultValue;
            };
        
            double sx = t.exists("scale") ? getValue(t["scale"], "x", 1.0) : 1.0;
            double sy = t.exists("scale") ? getValue(t["scale"], "y", 1.0) : 1.0;
            double sz = t.exists("scale") ? getValue(t["scale"], "z", 1.0) : 1.0;
        
            double rx = t.exists("rotation") ? getValue(t["rotation"], "x", 0.0) : 0.0;
            double ry = t.exists("rotation") ? getValue(t["rotation"], "y", 0.0) : 0.0;
            double rz = t.exists("rotation") ? getValue(t["rotation"], "z", 0.0) : 0.0;
        
            double tx = t.exists("translation") ? getValue(t["translation"], "x", 0.0) : 0.0;
            double ty = t.exists("translation") ? getValue(t["translation"], "y", 0.0) : 0.0;
            double tz = t.exists("translation") ? getValue(t["translation"], "z", 0.0) : 0.0;
        
            double xy = t.exists("shear") ? getValue(t["shear"], "xy", 0.0) : 0.0;
            double xz = t.exists("shear") ? getValue(t["shear"], "xz", 0.0) : 0.0;
            double yx = t.exists("shear") ? getValue(t["shear"], "yx", 0.0) : 0.0;
            double yz = t.exists("shear") ? getValue(t["shear"], "yz", 0.0) : 0.0;
            double zx = t.exists("shear") ? getValue(t["shear"], "zx", 0.0) : 0.0;
            double zy = t.exists("shear") ? getValue(t["shear"], "zy", 0.0) : 0.0;
        
            transform = Math::Matrix4x4::applyTransformations(
                sx, sy, sz, rx, ry, rz, tx, ty, tz, xy, xz, yx, yz, zx, zy
            );
        
            // Application de la transformation à l'apex et à l'axe
            origin = transform.transformPoint(origin);
            normal = transform.transformVector(normal).normalized();
        }
        return std::make_shared<Plane>(origin, normal, material);

    } catch (const libconfig::SettingNotFoundException &e) {
        std::cerr << "Missing setting in plane config: " << e.getPath() << std::endl;
        throw SettingNotFoundException(e);
    } catch (const libconfig::SettingTypeException &e) {
        std::cerr << "Type error in plane config: " << e.getPath() << std::endl;
        throw SettingTypeException(e);
    }
}

// Plugin registration
extern "C" void registerPlugin() {
    PrimitiveFactory::getInstance().registerType("plane", createPlane);
}

extern "C" const char *getPluginInfo() {
    return "Plane Primitive Plugin v1.0";
}
