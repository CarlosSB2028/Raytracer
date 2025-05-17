/*
** EPITECH PROJECT, 2025
** TrianglePlugin.cpp
** File description:
** Triangle primitive plugin
*/

#include <iostream>
#include "../Exceptions/RayTracerException.hpp"
#include "../base/FlatColorMaterial.hpp"
#include "../factories/PrimitiveFactory.hpp"
#include "../materials/MirrorMaterial.hpp"
#include "../materials/ChessboardMaterial.hpp"
#include "../materials/TransparentMaterial.hpp"
#include "../materials/RefractiveMaterial.hpp"
#include "../materials/PerlinNoiseMaterial.hpp"
#include "../materials/TextureMaterial.hpp"
#include "../primitives/Triangle.hpp"

std::shared_ptr<IPrimitive> createTriangle(const libconfig::Setting &setting) {
    try {
        Math::Point3D v0, v1, v2;

        auto readPoint = [](const libconfig::Setting &vertex) -> Math::Point3D {
            double x, y, z;

            if (vertex["x"].getType() == libconfig::Setting::TypeInt) {
                x = static_cast<double>(static_cast<int>(vertex["x"]));
            } else if (vertex["x"].getType() == libconfig::Setting::TypeFloat) {
                x = static_cast<double>(vertex["x"]);
            } else {
                throw SettingTypeException("Invalid type for coordinate x");
            }

            if (vertex["y"].getType() == libconfig::Setting::TypeInt) {
                y = static_cast<double>(static_cast<int>(vertex["y"]));
            } else if (vertex["y"].getType() == libconfig::Setting::TypeFloat) {
                y = static_cast<double>(vertex["y"]);
            } else {
                throw SettingTypeException("Invalid type for coordinate y");
            }

            if (vertex["z"].getType() == libconfig::Setting::TypeInt) {
                z = static_cast<double>(static_cast<int>(vertex["z"]));
            } else if (vertex["z"].getType() == libconfig::Setting::TypeFloat) {
                z = static_cast<double>(vertex["z"]);
            } else {
                throw SettingTypeException("Invalid type for coordinate z");
            }

            return Math::Point3D(x, y, z);
        };

        if (setting.exists("v0")) {
            v0 = readPoint(setting["v0"]);
        } else {
            throw SettingNotFoundException((setting.getPath() + ".v0"));
        }

        if (setting.exists("v1")) {
            v1 = readPoint(setting["v1"]);
        } else {
            throw SettingNotFoundException((setting.getPath() + ".v1"));
        }

        if (setting.exists("v2")) {
            v2 = readPoint(setting["v2"]);
        } else {
            throw SettingNotFoundException((setting.getPath() + ".v2"));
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
                material = std::make_shared<TransparentMaterial>(color, refractionIndex);
            } else if (materialType == "refractive") {
                const libconfig::Setting &col = setting["color"];
                int r = col["r"];
                int g = col["g"];
                int b = col["b"];
                Color color(r, g, b);
                float refractionIndex = setting["refractionIndex"];
                material = std::make_shared<RefractiveMaterial>(color, refractionIndex);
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

                material = std::make_shared<PerlinNoiseMaterial>(color1, color2, scale, turbulence);
            } else if (materialType == "texture") {
                const libconfig::Setting &texturePath = setting["texturePath"];
                std::string path = texturePath.c_str();
                material = std::make_shared<TextureMaterial>(path);
            } else {
                std::cerr << "Unknown material type: " << materialType << std::endl;
                material = std::make_shared<FlatColorMaterial>(Color(255, 255, 255));
            }
        } else if (setting.exists("color")) {
            const libconfig::Setting &col = setting["color"];
            int r = col["r"];
            int g = col["g"];
            int b = col["b"];
            material = std::make_shared<FlatColorMaterial>(Color(r, g, b));
        } else {
            material = std::make_shared<FlatColorMaterial>(Color(255, 255, 255));
        }

        return std::make_shared<Triangle>(v0, v1, v2, material);
    } catch (const libconfig::SettingNotFoundException &e) {
        std::cerr << "Missing setting in triangle config: " << e.getPath()
                  << std::endl;
        throw SettingNotFoundException(e);
    } catch (const libconfig::SettingTypeException &e) {
        std::cerr << "Type error in triangle config: " << e.getPath()
                  << std::endl;
        throw SettingTypeException(e);
    } catch (const std::exception &e) {
        std::cerr << "Error in triangle config: " << e.what() << std::endl;
        throw;
    }
}

extern "C" void registerPlugin() {
    PrimitiveFactory::getInstance().registerType("triangle", createTriangle);
}

extern "C" const char *getPluginInfo() {
    return "Triangle Primitive Plugin v1.0";
}
