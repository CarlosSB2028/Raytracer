/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** ConePlugin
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
#include "../primitives/Cone.hpp"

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
            angle = static_cast<double>((int)setting["angle"]);
        } else {
            throw SettingNotFoundException((setting.getPath() + ".angle"));
        }

        if (setting.exists("height")) {
            height = static_cast<double>((int)setting["height"]);
        } else {
            height = 0.0;
        }

        // Gestion du matériau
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
        // Gestion des transformations (Correctement sécurisée)
        Math::Matrix4x4 transform = Math::Matrix4x4::Identity();
        if (setting.exists("transform")) {
            const libconfig::Setting &t = setting["transform"];
            
            // Utilisation d'une fonction lambda pour simplifier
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
        
            // Matrices pour rotation/scale/shear autour de l'apex
            Math::Matrix4x4 to_origin = Math::Matrix4x4::Translation(-apex.x, -apex.y, -apex.z);
            Math::Matrix4x4 transform_matrix = Math::Matrix4x4::applyTransformations(
                sx, sy, sz, rx, ry, rz, 0, 0, 0, xy, xz, yx, yz, zx, zy
            );
            Math::Matrix4x4 back = Math::Matrix4x4::Translation(apex.x, apex.y, apex.z);

            Math::Matrix4x4 local_transform = back * transform_matrix * to_origin;

            apex = local_transform.transformPoint(apex);
            axis = local_transform.transformVector(axis).normalized();

            // Apply translation directly
            Math::Matrix4x4 translation = Math::Matrix4x4::Translation(tx, ty, tz);
            apex = translation.transformPoint(apex);

            // Adjusting the cone angle if scale is non-uniform (affects cone spread)
            angle = atan(tan(angle * M_PI / 180.0) * sx) * 180.0 / M_PI;
        }

        return std::make_shared<Cone>(apex, axis, angle, material, height);
    } catch (const libconfig::SettingNotFoundException &e) {
        std::cerr << "Missing setting in cone config: " << e.getPath()
                  << std::endl;
        throw SettingNotFoundException(e);
    } catch (const libconfig::SettingTypeException &e) {
        std::cerr << "Type error in cone config: " << e.getPath() << std::endl;
        throw SettingTypeException(e);
    }
}

extern "C" void registerPlugin() {
    PrimitiveFactory::getInstance().registerType("cone", createCone);
}

extern "C" const char *getPluginInfo() {
    return "Cone Primitive Plugin v1.0";
}
