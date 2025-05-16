/*
** EPITECH PROJECT, 2025
** MeshPlugin.cpp
** File description:
** _
*/

#include "../primitives/Cone.hpp"
#include "../base/FlatColorMaterial.hpp"
#include "../materials/MirrorMaterial.hpp"
#include "../materials/ChessboardMaterial.hpp"
#include "../materials/TransparentMaterial.hpp"
#include "../materials/RefractiveMaterial.hpp"
#include "../materials/PerlinNoiseMaterial.hpp"
#include "../materials/TextureMaterial.hpp"
#include "../factories/PrimitiveFactory.hpp"
#include <iostream>
#include "../Exceptions/RayTracerException.hpp"
#include "../base/FlatColorMaterial.hpp"
#include "../factories/PrimitiveFactory.hpp"
#include "../loaders/OBJloader.hpp"
#include "../materials/MirrorMaterial.hpp"
#include "../primitives/Mesh.hpp"

std::shared_ptr<IPrimitive> createMesh(const libconfig::Setting &setting) {
    try {
        std::string objPath;
        if (setting.exists("file")) {
            objPath = setting["file"].c_str();
        } else {
            throw SettingNotFoundException((setting.getPath() + ".file"));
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
            material =
                std::make_shared<FlatColorMaterial>(Color(255, 255, 255));
        }

        Math::Point3D position(0, 0, 0);
        double scale = 1.0;

        auto readCoord = [](const libconfig::Setting &setting,
                             const std::string &key,
                             double defaultVal) -> double {
            if (!setting.exists(key)) {
                return defaultVal;
            }

            const auto &value = setting[key];
            if (value.getType() == libconfig::Setting::TypeInt) {
                return static_cast<double>(static_cast<int>(value));
            } else if (value.getType() == libconfig::Setting::TypeFloat) {
                return static_cast<double>(value);
            } else {
                throw SettingTypeException(
                    "Invalid type for coordinate " + key);
            }
        };

        if (setting.exists("position")) {
            const libconfig::Setting &pos = setting["position"];
            position = Math::Point3D(readCoord(pos, "x", 0.0),
                readCoord(pos, "y", 0.0), readCoord(pos, "z", 0.0));
        }

        if (setting.exists("scale")) {
            const auto &scaleVal = setting["scale"];
            if (scaleVal.getType() == libconfig::Setting::TypeInt) {
                scale = static_cast<double>(static_cast<int>(scaleVal));
            } else if (scaleVal.getType() == libconfig::Setting::TypeFloat) {
                scale = static_cast<double>(scaleVal);
            }
        }

        std::cout << "Loading OBJ file: " << objPath << std::endl;
        return ObjLoader::loadObjFile(objPath, material);

        // TODO: Add transformation handling once implemented
        // would transform the mesh based on position and scale

    } catch (const libconfig::SettingNotFoundException &e) {
        std::cerr << "Missing setting in mesh config: " << e.getPath()
                  << std::endl;
        throw SettingNotFoundException(e);
    } catch (const libconfig::SettingTypeException &e) {
        std::cerr << "Type error in mesh config: " << e.getPath() << std::endl;
        throw SettingTypeException(e);
    } catch (const FileException &e) {
        std::cerr << "Error loading OBJ file: " << e.getMessage() << std::endl;
        throw;
    }
}

extern "C" void registerPlugin() {
    PrimitiveFactory::getInstance().registerType("mesh", createMesh);
}

extern "C" const char *getPluginInfo() {
    return "Mesh Primitive Plugin v1.0";
}
