/*
** EPITECH PROJECT, 2025
** CylinderPlugin.cpp
** File description:
** Plugin for creating Cylinder primitive
*/

#include "../primitives/Cylinder.hpp"
#include "../primitives/LimitedCylinder.hpp"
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

std::shared_ptr<IPrimitive> createCylinder(const libconfig::Setting &setting) {
    try {
        Math::Point3D base;
        Math::Vector3D axis;
        double radius;
        double height;
        bool isLimited = false;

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
            radius = static_cast<double>(setting.lookup("radius"));
        } else {
            throw SettingNotFoundException((setting.getPath() + ".radius"));
        }

        // Height (Optional)
        if (setting.exists("height")) {
            height = (double)((int)setting["height"]);
            isLimited = true;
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
        
            double sx = t.exists("scale") && t["scale"].exists("x") ? static_cast<double>(t.lookup("scale.x")) : 1.0;
            double sy = t.exists("scale") && t["scale"].exists("y") ? static_cast<double>(t.lookup("scale.y")) : 1.0;
            double sz = t.exists("scale") && t["scale"].exists("z") ? static_cast<double>(t.lookup("scale.z")) : 1.0;
        
            double rx = t.exists("rotation") && t["rotation"].exists("x") ? static_cast<double>(t.lookup("rotation.x")) : 0.0;
            double ry = t.exists("rotation") && t["rotation"].exists("y") ? static_cast<double>(t.lookup("rotation.y")) : 0.0;
            double rz = t.exists("rotation") && t["rotation"].exists("z") ? static_cast<double>(t.lookup("rotation.z")) : 0.0;
        
            double tx = t.exists("translation") && t["translation"].exists("x") ? static_cast<double>(t.lookup("translation.x")) : 0.0;
            double ty = t.exists("translation") && t["translation"].exists("y") ? static_cast<double>(t.lookup("translation.y")) : 0.0;
            double tz = t.exists("translation") && t["translation"].exists("z") ? static_cast<double>(t.lookup("translation.z")) : 0.0;
        
            double xy = t.exists("shear") && t["shear"].exists("xy") ? static_cast<double>(t.lookup("shear.xy")) : 0.0;
            double xz = t.exists("shear") && t["shear"].exists("xz") ? static_cast<double>(t.lookup("shear.xz")) : 0.0;
            double yx = t.exists("shear") && t["shear"].exists("yx") ? static_cast<double>(t.lookup("shear.yx")) : 0.0;
            double yz = t.exists("shear") && t["shear"].exists("yz") ? static_cast<double>(t.lookup("shear.yz")) : 0.0;
            double zx = t.exists("shear") && t["shear"].exists("zx") ? static_cast<double>(t.lookup("shear.zx")) : 0.0;
            double zy = t.exists("shear") && t["shear"].exists("zy") ? static_cast<double>(t.lookup("shear.zy")) : 0.0;
        
            transform = Math::Matrix4x4::applyTransformations(
                sx, sy, sz, rx, ry, rz, tx, ty, tz, xy, xz, yx, yz, zx, zy
            );
        
            // Applying the transformation to base and axis
            base = transform.transformPoint(base);
            axis = transform.transformVector(axis).normalized();
        }


        // Create Cylinder (Limited or Infinite)
        if (isLimited) {
            return std::make_shared<LimitedCylinder>(base, axis, radius, height, material);
        } else {
            return std::make_shared<Cylinder>(base, axis, radius, material);
        }

    } catch (const libconfig::SettingNotFoundException &e) {
        std::cerr << "Missing setting in cylinder config: " << e.getPath() << std::endl;
        throw SettingNotFoundException(e);
    } catch (const libconfig::SettingTypeException &e) {
        std::cerr << "Type error in cylinder config: " << e.getPath() << std::endl;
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
