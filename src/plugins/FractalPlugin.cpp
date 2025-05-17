/*
** EPITECH PROJECT, 2025
** FractalPlugin.cpp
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
#include "../materials/MirrorMaterial.hpp"
#include "../primitives/MandelBulb.hpp"

std::shared_ptr<IPrimitive> createFractal(const libconfig::Setting &setting) {
    try {
        std::string type;
        if (setting.exists("type")) {
            type = setting["type"].c_str();
        } else {
            throw SettingNotFoundException((setting.getPath() + ".type"));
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

        if (type == "mandelbulb") {
            double power = 8.0;
            if (setting.exists("power")) {
                power = (double)((double)setting["power"]);
            }
            return std::make_shared<Mandelbulb>(material, power);
        } else {
            throw SettingNotFoundException("Unknown fractal type: " + type);
        }
    } catch (const libconfig::SettingNotFoundException &e) {
        std::cerr << "Missing setting in fractal config: " << e.getPath()
                  << std::endl;
        throw SettingNotFoundException(e);
    } catch (const libconfig::SettingTypeException &e) {
        std::cerr << "Type error in fractal config: " << e.getPath()
                  << std::endl;
        throw SettingTypeException(e);
    }
}

extern "C" void registerPlugin() {
    PrimitiveFactory::getInstance().registerType("fractal", createFractal);
}

extern "C" const char *getPluginInfo() {
    return "Fractal Primitive Plugin v1.0";
}
