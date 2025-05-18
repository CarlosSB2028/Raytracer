/*
** EPITECH PROJECT, 2025
** CylinderPlugin.cpp
** File description:
** Plugin for creating Cylinder primitive
*/

#include <iostream>
#include "../Exceptions/RayTracerException.hpp"
#include "../base/FlatColorMaterial.hpp"
#include "../factories/PrimitiveFactory.hpp"
#include "../materials/ChessboardMaterial.hpp"
#include "../materials/MirrorMaterial.hpp"
#include "../materials/PerlinNoiseMaterial.hpp"
#include "../materials/RefractiveMaterial.hpp"
#include "../materials/TextureMaterial.hpp"
#include "../materials/TransparentMaterial.hpp"
#include "../math/Matrix4x4.hpp"
#include "../primitives/Cylinder.hpp"

std::shared_ptr<IPrimitive> createCylinder(const libconfig::Setting &setting) {
    try {
        Math::Point3D base;
        Math::Vector3D axis;
        double radius;
        double height;

        // Base
        if (setting.exists("base")) {
            const libconfig::Setting &b = setting["base"];
            int x = b["x"];
            int y = b["y"];
            int z = b["z"];
            base = Math::Point3D(x, y, z);
        } else {
            throw SettingNotFoundException((setting.getPath() + ".base"));
        }

        // Axis
        if (setting.exists("axis")) {
            const libconfig::Setting &a = setting["axis"];
            int x = a["x"];
            int y = a["y"];
            int z = a["z"];
            axis = Math::Vector3D(x, y, z);
        } else {
            throw SettingNotFoundException((setting.getPath() + ".axis"));
        }

        // Radius
        if (setting.exists("radius")) {
            radius = static_cast<double>((int)setting.lookup("radius"));
        } else {
            throw SettingNotFoundException((setting.getPath() + ".radius"));
        }

        // Height (Optional)
        if (setting.exists("height")) {
            height = static_cast<double>((int)setting["height"]);
        } else {
            height = std::numeric_limits<double>::infinity();
        }

        // Material (Optional, defaults to white if not specified)
        std::shared_ptr<IMaterial> material;

        if (setting.exists("material")) {
            std::string matType = setting["material"].c_str();

            if (matType == "mirror") {
                material = std::make_shared<MirrorMaterial>();
            } else if (matType == "chessboard") {
                const libconfig::Setting &col1 = setting["color1"];
                Color color1(col1["r"], col1["g"], col1["b"]);

                const libconfig::Setting &col2 = setting["color2"];
                Color color2(col2["r"], col2["g"], col2["b"]);

                material = std::make_shared<ChessboardMaterial>(color1, color2);
            } else if (matType == "transparent") {
                const libconfig::Setting &col = setting["color"];
                Color color(col["r"], col["g"], col["b"]);
                float refractionIndex = setting["refractionIndex"];
                material = std::make_shared<TransparentMaterial>(
                    color, refractionIndex);
            } else if (matType == "refractive") {
                const libconfig::Setting &col = setting["color"];
                Color color(col["r"], col["g"], col["b"]);
                float refractionIndex = setting["refractionIndex"];
                material = std::make_shared<RefractiveMaterial>(
                    color, refractionIndex);
            } else if (matType == "perlin") {
                const libconfig::Setting &col1 = setting["color1"];
                Color color1(col1["r"], col1["g"], col1["b"]);

                const libconfig::Setting &col2 = setting["color2"];
                Color color2(col2["r"], col2["g"], col2["b"]);

                float scale = setting["scale"];
                float turbulence = setting["turbulence"];

                material = std::make_shared<PerlinNoiseMaterial>(
                    color1, color2, scale, turbulence);
            } else if (matType == "texture") {
                const libconfig::Setting &texturePath = setting["texturePath"];
                std::string path = texturePath.c_str();
                material = std::make_shared<TextureMaterial>(path);
            } else {
                std::cerr << "Unknown material type: " << matType << std::endl;
                material =
                    std::make_shared<FlatColorMaterial>(Color(255, 255, 255));
            }
        } else if (setting.exists("color")) {
            const libconfig::Setting &col = setting["color"];
            material = std::make_shared<FlatColorMaterial>(
                Color(col["r"], col["g"], col["b"]));
        } else {
            material =
                std::make_shared<FlatColorMaterial>(Color(255, 255, 255));
        }

        // Transformations (Optional)
        Math::Matrix4x4 transform = Math::Matrix4x4::Identity();
        if (setting.exists("transform")) {
            const libconfig::Setting &t = setting["transform"];

            auto getValue = [&](const libconfig::Setting &parent,
                                const std::string &key,
                                double defaultValue) -> double {
                if (parent.exists(key)) {
                    try {
                        if (parent[key].getType() ==
                            libconfig::Setting::TypeInt) {
                            return static_cast<double>(
                                static_cast<int>(parent[key]));
                        } else if (parent[key].getType() ==
                                   libconfig::Setting::TypeFloat) {
                            return static_cast<double>(parent[key]);
                        }
                    } catch (const libconfig::SettingTypeException &) {
                        std::cerr << "Type error in transform setting: "
                                  << parent.getPath() << "." << key
                                  << std::endl;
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
        
            // Appliquer directement la transformation sur la base et l'axe
            // Matrices pour rotation/scale/shear autour de la base
            Math::Matrix4x4 to_origin = Math::Matrix4x4::Translation(-base.x, -base.y, -base.z);
            Math::Matrix4x4 rotation_scale_shear = Math::Matrix4x4::applyTransformations(
                sx, sy, sz, rx, ry, rz, 0, 0, 0, xy, xz, yx, yz, zx, zy
            );
            Math::Matrix4x4 back = Math::Matrix4x4::Translation(base.x, base.y, base.z);

            // Compose la transformation sans translation globale
            Math::Matrix4x4 local_transform = back * rotation_scale_shear * to_origin;

            // Applique la transformation locale (sans translation) à la base et à l'axe
            base = local_transform.transformPoint(base);
            axis = local_transform.transformVector(axis).normalized();

            // Applique la translation globale à la base (après rotation/scale/shear)
            Math::Matrix4x4 translation = Math::Matrix4x4::Translation(tx, ty, tz);
            base = translation.transformPoint(base);

            // Ajuste le radius avec la scale uniquement (souvent scale x est celle qu’on prend)
            radius *= sx;
        }

        return std::make_shared<Cylinder>(base, axis, radius, material, height);

    } catch (const libconfig::SettingNotFoundException &e) {
        std::cerr << "Missing setting in cylinder config: " << e.getPath()
                  << std::endl;
        throw SettingNotFoundException(e);
    } catch (const libconfig::SettingTypeException &e) {
        std::cerr << "Type error in cylinder config: " << e.getPath()
                  << std::endl;
        throw SettingTypeException(e);
    }
}

// Plugin registration
extern "C" void registerPlugin() {
    PrimitiveFactory::getInstance().registerType("cylinder", createCylinder);
}

extern "C" const char *getPluginInfo() {
    return "Cylinder Primitive Plugin v1.0";
}
