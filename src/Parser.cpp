/*
** EPITECH PROJECT, 2025
** Parser.cpp missing functions
** File description:
** Implementation of missing Parser methods
*/

#include "../includes/Parser.hpp"
#include "../includes/AmbientLight.hpp"
#include "../includes/FlatColorMaterial.hpp"
#include "../includes/MirrorMaterial.hpp"
#include "../includes/PointLight.hpp"
#include "./plugin/LightFactory.hpp"
#include "./plugin/PluginManager.hpp"
#include "./plugin/PrimitiveFactory.hpp"
#include <iostream>

Parser::Parser(const std::string &filepath) : _filepath(filepath) {
  if (!std::filesystem::exists("./plugins")) {
    std::filesystem::create_directory("./plugins");
  }
}

void Parser::parse() {
  try {
    _cfg.readFile(_filepath.c_str());
    parseCamera(_cfg.lookup("camera"));
    parsePrimitives(_cfg.lookup("primitives"));
    parseLights(_cfg.lookup("lights"));
  } catch (const libconfig::ParseException &e) {
    std::cerr << "Parse error at " << e.getFile() << ":" << e.getLine() << " - "
              << e.getError() << std::endl;
    throw;
  } catch (const libconfig::SettingNotFoundException &e) {
    std::cerr << "Missing setting: " << e.getPath() << std::endl;
    throw;
  }
}

void Parser::parseCamera(const libconfig::Setting &cam) {
  if (!cam.exists("position") || !cam.exists("rotation") ||
      !cam.exists("fieldOfView")) {
    std::cerr << "Invalid camera configuration" << std::endl;
    return;
  }

  std::cerr << "Parsing Camera" << std::endl;
  const libconfig::Setting &res = cam["resolution"];
  _camera.setResolution(res["width"], res["height"]);
  const libconfig::Setting &pos = cam["position"];
  int x = pos["x"];
  int y = pos["y"];
  int z = pos["z"];
  _camera.setPosition(
      {static_cast<float>(x), static_cast<float>(y), static_cast<float>(z)});
  const libconfig::Setting &rot = cam["rotation"];
  x = rot["x"];
  y = rot["y"];
  z = rot["z"];
  _camera.setRotation(
      {static_cast<float>(x), static_cast<float>(y), static_cast<float>(z)});
  int fov = cam["fieldOfView"];
  _camera.setFov(fov);
}

void Parser::parsePrimitives(const libconfig::Setting &primitives) {
  auto &primitiveFactory = PrimitiveFactory::getInstance();
  std::vector<std::string> registeredTypes =
      primitiveFactory.getRegisteredTypes();

  if (registeredTypes.empty()) {
    std::cerr << "No primitive plugins registered, using legacy parsing methods"
              << std::endl;

    if (primitives.exists("spheres")) {
      parseSpheres(primitives["spheres"]);
    }
    if (primitives.exists("planes")) {
      parsePlanes(primitives["planes"]);
    }
    if (primitives.exists("cylinders")) {
      parseCylinders(primitives["cylinders"]);
    }
  } else {
    for (const auto &primitiveType : registeredTypes) {
      std::string listName = primitiveType + "s";
      if (primitives.exists(listName)) {
        const libconfig::Setting &typeList = primitives[listName];
        for (int i = 0; i < typeList.getLength(); i++) {
          auto primitive =
              primitiveFactory.createPrimitive(primitiveType, typeList[i]);
          if (primitive) {
            _primitives.push_back(primitive);
          }
        }
      }
    }
  }

  if (_primitives.empty()) {
    std::cerr
        << "Warning: No primitive objects found in the configuration file."
        << std::endl;
  } else {
    std::cerr << "Parsed " << _primitives.size() << " primitives successfully"
              << std::endl;
  }
}

void Parser::parseLights(const libconfig::Setting &light) {
  auto &lightFactory = LightFactory::getInstance();
  std::vector<std::string> registeredTypes = lightFactory.getRegisteredTypes();

  if (registeredTypes.empty()) {
    std::cerr << "No light plugins registered, using legacy parsing methods"
              << std::endl;
    if (light.exists("ambient")) {
      parseAmbientLight(light["ambient"]);
    }
    if (light.exists("directional")) {
      parseDirectionalLights(light["directional"]);
    }
    if (light.exists("point")) {
      parsePointLights(light["point"]);
    }
  } else {
    if (light.exists("ambient") && lightFactory.isTypeRegistered("ambient")) {
      auto ambientLight = lightFactory.createLight("ambient", light["ambient"]);
      if (ambientLight) {
        _lights.push_back(std::move(ambientLight));
      }
    }

    if (light.exists("directional") &&
        lightFactory.isTypeRegistered("directional")) {
      const libconfig::Setting &dirList = light["directional"];
      for (int i = 0; i < dirList.getLength(); i++) {
        auto dirLight = lightFactory.createLight("directional", dirList[i]);
        if (dirLight) {
          _lights.push_back(std::move(dirLight));
        }
      }
    }

    if (light.exists("point") && lightFactory.isTypeRegistered("point")) {
      const libconfig::Setting &pointList = light["point"];
      for (int i = 0; i < pointList.getLength(); i++) {
        auto pointLight = lightFactory.createLight("point", pointList[i]);
        if (pointLight) {
          _lights.push_back(std::move(pointLight));
        }
      }
    }
  }

  if (_lights.empty()) {
    std::cerr << "Warning: No lights found in the configuration file."
              << std::endl;
  } else {
    std::cerr << "Parsed " << _lights.size() << " lights successfully"
              << std::endl;
  }
}

void Parser::parseAmbientLight(const libconfig::Setting &ambient) {
  std::cerr << "Parsing Ambient Light" << std::endl;
  const libconfig::Setting &col = ambient["color"];
  Color c = {col["r"], col["g"], col["b"]};
  float intensity = ambient["intensity"];
  auto ambientLight = std::make_unique<AmbientLight>();
  ambientLight->setColor(c.r, c.g, c.b);
  ambientLight->setIntensity(intensity);
  _lights.push_back(std::move(ambientLight));
}

void Parser::parseSpheres(const libconfig::Setting &sphList) {
  std::cerr << "Parsing Spheres (legacy method)" << std::endl;
  try {
    for (int i = 0; i < sphList.getLength(); i++) {
      const libconfig::Setting &s = sphList[i];
      int x = s["x"];
      int y = s["y"];
      int z = s["z"];
      Math::Vector3D pos = {static_cast<float>(x), static_cast<float>(y),
                            static_cast<float>(z)};
      int r = s["r"];

      std::shared_ptr<IMaterial> material;

      if (s.exists("material")) {
        std::string type = s["material"];
        if (type == "mirror") {
          material = std::make_shared<MirrorMaterial>();
        }
      } else {
        const libconfig::Setting &col = s["color"];
        Color c = {col["r"], col["g"], col["b"]};
        material = std::make_shared<FlatColorMaterial>(c);
      }

      Sphere sphere(pos, r, material);
      _primitives.push_back(std::make_shared<Sphere>(sphere));
    }
  } catch (const libconfig::SettingNotFoundException &e) {
    std::cerr << "No spheres found in the configuration file." << std::endl;
  }
}

void Parser::parsePlanes(const libconfig::Setting &planeList) {
  std::cerr << "Parsing Planes (legacy method)" << std::endl;
  try {
    for (int i = 0; i < planeList.getLength(); ++i) {
      const libconfig::Setting &p = planeList[i];
      const libconfig::Setting &o = p["origin"];
      int x = o["x"];
      int y = o["y"];
      int z = o["z"];
      Math::Point3D origin = {static_cast<float>(x), static_cast<float>(y),
                              static_cast<float>(z)};
      const libconfig::Setting &n = p["normal"];
      x = n["x"];
      y = n["y"];
      z = n["z"];
      Math::Vector3D normal = {static_cast<float>(x), static_cast<float>(y),
                               static_cast<float>(z)};
      normal.normalized();

      std::shared_ptr<IMaterial> material;

      if (p.exists("material")) {
        std::string type = p["material"];
        if (type == "mirror") {
          material = std::make_shared<MirrorMaterial>();
        }
      } else {
        const libconfig::Setting &col = p["color"];
        Color c = {col["r"], col["g"], col["b"]};
        material = std::make_shared<FlatColorMaterial>(c);
      }

      Plane plane(origin, normal, material);
      _primitives.push_back(std::make_shared<Plane>(plane));
    }
  } catch (const libconfig::SettingNotFoundException &e) {
    std::cerr << "No planes found in the configuration file." << std::endl;
  }
}

void Parser::parseCylinders(const libconfig::Setting &cylList) {
  std::cerr << "Parsing Cylinders (legacy method)" << std::endl;
  try {
    for (int i = 0; i < cylList.getLength(); ++i) {
      const libconfig::Setting &c = cylList[i];
      const libconfig::Setting &o = c["base"];
      int x = o["x"];
      int y = o["y"];
      int z = o["z"];
      Math::Point3D base = {static_cast<float>(x), static_cast<float>(y),
                            static_cast<float>(z)};
      const libconfig::Setting &n = c["axis"];
      x = n["x"];
      y = n["y"];
      z = n["z"];
      Math::Vector3D axis = {static_cast<float>(x), static_cast<float>(y),
                             static_cast<float>(z)};
      int rInt = c["radius"];
      double r = static_cast<double>(rInt);
      int hInt = c["height"];
      double h = static_cast<double>(hInt);

      std::shared_ptr<IMaterial> material;

      if (c.exists("material")) {
        std::string type = c["material"];
        if (type == "mirror") {
          material = std::make_shared<MirrorMaterial>();
        }
      } else {
        const libconfig::Setting &col = c["color"];
        Color color = {col["r"], col["g"], col["b"]};
        material = std::make_shared<FlatColorMaterial>(color);
      }

      LimitedCylinder cylinder(base, axis, r, h, material);
      _primitives.push_back(std::make_shared<LimitedCylinder>(cylinder));
    }
  } catch (const libconfig::SettingNotFoundException &e) {
    std::cerr << "No cylinders found in the configuration file." << std::endl;
  }
}

void Parser::parseDirectionalLights(const libconfig::Setting &directionalList) {
  std::cerr << "Parsing Directional Lights" << std::endl;
  for (int i = 0; i < directionalList.getLength(); i++) {
    const libconfig::Setting &directional = directionalList[i];
    if (!directional.exists("color") || !directional.exists("direction") ||
        !directional.exists("intensity")) {
      std::cerr << "Invalid directional light configuration" << std::endl;
      continue;
    }
    const libconfig::Setting &dirCol = directional["color"];
    Color c2 = {dirCol["r"], dirCol["g"], dirCol["b"]};
    float intensity = directional["intensity"];
    const libconfig::Setting &dir = directional["direction"];
    int x = dir["x"];
    int y = dir["y"];
    int z = dir["z"];
    auto directionalLight = std::make_unique<DirectionalLight>();
    directionalLight->setColor(c2.r, c2.g, c2.b);
    directionalLight->setIntensity(intensity);
    directionalLight->setDirection(x, y, z);

    if (directional.exists("diffuseCoeff")) {
      float diffuse = directional["diffuseCoeff"];
      directionalLight->setDiffuseCoeff(diffuse);
    }

    if (directional.exists("specularCoeff")) {
      float specular = directional["specularCoeff"];
      directionalLight->setSpecularCoeff(specular);
    }

    if (directional.exists("shininess")) {
      int shininess = directional["shininess"];
      directionalLight->setShininess(shininess);
    }

    _lights.push_back(std::move(directionalLight));
  }
}

void Parser::parsePointLights(const libconfig::Setting &pointList) {
  std::cerr << "Parsing Point Lights" << std::endl;
  for (int i = 0; i < pointList.getLength(); i++) {
    const libconfig::Setting &point = pointList[i];
    if (!point.exists("color") || !point.exists("position") ||
        !point.exists("intensity")) {
      std::cerr << "Invalid point light configuration" << std::endl;
      continue;
    }
    const libconfig::Setting &dirCol = point["color"];
    Color c2 = {dirCol["r"], dirCol["g"], dirCol["b"]};
    float intensity = point["intensity"];
    int reach = point["reach"];
    const libconfig::Setting &pos = point["position"];
    int x = pos["x"];
    int y = pos["y"];
    int z = pos["z"];
    auto pointLight = std::make_unique<PointLight>();
    pointLight->setColor(c2.r, c2.g, c2.b);
    pointLight->setIntensity(intensity);
    pointLight->setPosition(x, y, z);
    pointLight->setReach(reach);

    if (point.exists("diffuseCoeff")) {
      float diffuse = point["diffuseCoeff"];
      pointLight->setDiffuseCoeff(diffuse);
    }

    if (point.exists("specularCoeff")) {
      float specular = point["specularCoeff"];
      pointLight->setSpecularCoeff(specular);
    }

    if (point.exists("shininess")) {
      int shininess = point["shininess"];
      pointLight->setShininess(shininess);
    }

    _lights.push_back(std::move(pointLight));
  }
}

const Camera &Parser::getCamera() const { return _camera; }

const std::vector<std::shared_ptr<IPrimitive>> &Parser::getPrimitives() const {
  return _primitives;
}

const std::vector<std::unique_ptr<ILight>> &Parser::getLights() const {
  return _lights;
}
