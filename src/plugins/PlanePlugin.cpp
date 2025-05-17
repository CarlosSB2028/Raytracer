/*
** EPITECH PROJECT, 2025
** PlanePlugin.cpp
** File description:
** Plane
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
#include "../primitives/Plane.hpp"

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
            } else if (materialType == "chessboard") {
                const libconfig::Setting &col1 = setting["color1"];
                int r1 = col1["r"];
                int g1 = col1["g"];
                int b1 = col1["b"];
                Color color1(r1, g1, b1);

                const libconfig::Setting &col2 = setting["color2"];
                int r2 = col2["r"];
                int g2 = col2["g"];
                int b2 = col2["b"];
                Color color2(r2, g2, b2);

                material = std::make_shared<ChessboardMaterial>(color1, color2);
            } else if (materialType == "transparent") {
                const libconfig::Setting &col = setting["color"];
                int r = col["r"];
                int g = col["g"];
                int b = col["b"];
                Color color(r, g, b);
                float refractionIndex = setting["refractionIndex"];
                material = std::make_shared<TransparentMaterial>(
                    color, refractionIndex);
            } else if (materialType == "refractive") {
                const libconfig::Setting &col = setting["color"];
                int r = col["r"];
                int g = col["g"];
                int b = col["b"];
                Color color(r, g, b);
                float refractionIndex = setting["refractionIndex"];
                material = std::make_shared<RefractiveMaterial>(
                    color, refractionIndex);
            } else if (materialType == "perlin") {
                const libconfig::Setting &col1 = setting["color1"];
                int r1 = col1["r"];
                int g1 = col1["g"];
                int b1 = col1["b"];
                Color color1(r1, g1, b1);

                const libconfig::Setting &col2 = setting["color2"];
                int r2 = col2["r"];
                int g2 = col2["g"];
                int b2 = col2["b"];
                Color color2(r2, g2, b2);

                float scale = setting["scale"];
                float turbulence = setting["turbulence"];

                material = std::make_shared<PerlinNoiseMaterial>(
                    color1, color2, scale, turbulence);
            } else if (materialType == "texture") {
                const libconfig::Setting &texturePath = setting["texturePath"];
                std::string path = texturePath.c_str();
                material = std::make_shared<TextureMaterial>(path);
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
            throw SettingNotFoundException((setting.getPath() + ".normal"));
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

            double sx =
                t.exists("scale") ? getValue(t["scale"], "x", 1.0) : 1.0;
            double sy =
                t.exists("scale") ? getValue(t["scale"], "y", 1.0) : 1.0;
            double sz =
                t.exists("scale") ? getValue(t["scale"], "z", 1.0) : 1.0;

            double rx =
                t.exists("rotation") ? getValue(t["rotation"], "x", 0.0) : 0.0;
            double ry =
                t.exists("rotation") ? getValue(t["rotation"], "y", 0.0) : 0.0;
            double rz =
                t.exists("rotation") ? getValue(t["rotation"], "z", 0.0) : 0.0;

            double tx = t.exists("translation")
                            ? getValue(t["translation"], "x", 0.0)
                            : 0.0;
            double ty = t.exists("translation")
                            ? getValue(t["translation"], "y", 0.0)
                            : 0.0;
            double tz = t.exists("translation")
                            ? getValue(t["translation"], "z", 0.0)
                            : 0.0;

            double xy =
                t.exists("shear") ? getValue(t["shear"], "xy", 0.0) : 0.0;
            double xz =
                t.exists("shear") ? getValue(t["shear"], "xz", 0.0) : 0.0;
            double yx =
                t.exists("shear") ? getValue(t["shear"], "yx", 0.0) : 0.0;
            double yz =
                t.exists("shear") ? getValue(t["shear"], "yz", 0.0) : 0.0;
            double zx =
                t.exists("shear") ? getValue(t["shear"], "zx", 0.0) : 0.0;
            double zy =
                t.exists("shear") ? getValue(t["shear"], "zy", 0.0) : 0.0;

            transform = Math::Matrix4x4::applyTransformations(
                sx, sy, sz, rx, ry, rz, tx, ty, tz, xy, xz, yx, yz, zx, zy);

            // Application de la transformation à l'apex et à l'axe
            origin = transform.transformPoint(origin);
            normal = transform.transformVector(normal).normalized();
        }
        return std::make_shared<Plane>(origin, normal, material);

    } catch (const libconfig::SettingNotFoundException &e) {
        std::cerr << "Missing setting in plane config: " << e.getPath()
                  << std::endl;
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
