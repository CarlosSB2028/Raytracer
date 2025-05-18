/*
** EPITECH PROJECT, 2025
** SpherePlugin.cpp
** File description:
** _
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
#include "../primitives/Cone.hpp"
#include "../primitives/Sphere.hpp"

std::shared_ptr<IPrimitive> createSphere(const libconfig::Setting &setting) {
    try {
        int x = setting["x"];
        int y = setting["y"];
        int z = setting["z"];
        int r = setting["r"];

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

        return std::make_shared<Sphere>(Math::Vector3D(x, y, z), r, material);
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
    PrimitiveFactory::getInstance().registerType("sphere", createSphere);
}

extern "C" const char *getPluginInfo() {
    return "Sphere Primitive Plugin v1.0";
}
