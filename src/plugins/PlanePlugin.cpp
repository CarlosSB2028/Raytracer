/*
** EPITECH PROJECT, 2025
** PlanePlugin.cpp
** File description:
** _
*/

#include "../../includes/FlatColorMaterial.hpp"
#include "../../includes/MirrorMaterial.hpp"
#include "../../includes/ChessboardMaterial.hpp"
#include "../../includes/TransparentMaterial.hpp"
#include "../../includes/Plane.hpp"
#include "../../includes/RefractiveMaterial.hpp"
#include "../../includes/PerlinNoiseMaterial.hpp"
#include "../plugin/PrimitiveFactory.hpp"
#include <iostream>
#include <libconfig.h++>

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
          throw std::runtime_error("Invalid axis in plane config: " + axis);
        }
      } else {
        throw libconfig::SettingNotFoundException(
            (setting.getPath() + ".origin").c_str());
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
        throw libconfig::SettingNotFoundException(
            (setting.getPath() + ".normal").c_str());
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

        material =
            std::make_shared<PerlinNoiseMaterial>(color1, color2, scale, turbulence);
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

    return std::make_shared<Plane>(origin, normal, material);
  } catch (const libconfig::SettingNotFoundException &e) {
    std::cerr << "Missing setting in plane config: " << e.getPath()
              << std::endl;
    throw;
  } catch (const libconfig::SettingTypeException &e) {
    std::cerr << "Type error in plane config: " << e.getPath() << std::endl;
    throw;
  } catch (const std::exception &e) {
    std::cerr << "Error creating plane: " << e.what() << std::endl;
    throw;
  }
}

extern "C" void registerPlugin() {
  PrimitiveFactory::getInstance().registerType("plane", createPlane);
}

extern "C" const char *getPluginInfo() { return "Plane Primitive Plugin v1.0"; }
