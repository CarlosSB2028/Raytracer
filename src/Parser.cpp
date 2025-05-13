/*
** EPITECH PROJECT, 2025
** RayTracerProject
** File description:
** Parser
*/

#include "../includes/Parser.hpp"
#include "../includes/FlatColorMaterial.hpp"
#include "../includes/MirrorMaterial.hpp"
#include "../includes/PointLight.hpp"
#include <iostream>

Parser::Parser(const std::string& filepath) : _filepath(filepath) {}

void Parser::parseCamera(const libconfig::Setting& cam) {
    if (!cam.exists("position") || !cam.exists("rotation") || !cam.exists("fieldOfView")) {
        std::cerr << "Invalid camera configuration" << std::endl;
        return; // Skip this camera
    }

    std::cerr << "Parsing Camera" << std::endl;
    const libconfig::Setting& res = cam["resolution"];
    _camera.setResolution(res["width"], res["height"]);
    const libconfig::Setting& pos = cam["position"];
    int x = pos["x"];
    int y = pos["y"];
    int z = pos["z"];
    _camera.setPosition({ static_cast<float>(x), static_cast<float>(y), static_cast<float>(z) });
    const libconfig::Setting& rot = cam["rotation"];
    x = rot["x"];
    y = rot["y"];
    z = rot["z"];
    _camera.setRotation({ static_cast<float>(x), static_cast<float>(y), static_cast<float>(z) });
    int fov = cam["fieldOfView"];
    _camera.setFov(fov);
}

void Parser::parsePrimitives(const libconfig::Setting& primitives) {
    if (!primitives.exists("spheres") && !primitives.exists("planes") && !primitives.exists("cylinders") && !primitives.exists("limitedCylinders")) {
        std::cerr << "No primitives found in the configuration file." << std::endl;
        return; // Skip this primitives
    }
    if (primitives.exists("spheres")) {
        parseSpheres(primitives.lookup("spheres"));
    }
    if (primitives.exists("planes")) {
        parsePlanes(primitives.lookup("planes"));
    }
    if (primitives.exists("cylinders")) {
        parseCylinders(primitives.lookup("cylinders"));
    }
    if (primitives.exists("limitedCylinders")) {
        parseLimitedCylinders(primitives.lookup("limitedCylinders"));
    }
}

void Parser::parseSpheres(const libconfig::Setting& sphList) {
    std::cerr << "Parsing Spheres" << std::endl;
    try {
        for (int i = 0; i < sphList.getLength(); i++) {
            const libconfig::Setting& s = sphList[i];
            int x = s["x"];
            int y = s["y"];
            int z = s["z"];
            Math::Vector3D pos = { static_cast<float>(x), static_cast<float>(y), static_cast<float>(z) };
            int r = s["r"];

            std::shared_ptr<IMaterial> material;

            if (s.exists("material")) {
                // Matériau spécial
                std::string type = s["material"];
                if (type == "mirror") {
                    material = std::make_shared<MirrorMaterial>();
                }
            } else {
                // Couleur simple par défaut
                const libconfig::Setting& col = s["color"];
                Color c = { col["r"], col["g"], col["b"] };
                material = std::make_shared<FlatColorMaterial>(c);
            }

            Sphere sphere(pos, r, material);
            _primitives.push_back(std::make_shared<Sphere>(sphere));
        }
    } catch (const libconfig::SettingNotFoundException& e) {
        std::cerr << "No spheres found in the configuration file." << std::endl;
    }
}

void Parser::parsePlanes(const libconfig::Setting& planeList) {
    std::cerr << "Parsing Planes" << std::endl;
    try {
        for (int i = 0; i < planeList.getLength(); ++i) {
            const libconfig::Setting& p = planeList[i];
            const libconfig::Setting& o = p["origin"];
            int x = o["x"];
            int y = o["y"];
            int z = o["z"];
            Math::Point3D origin = { static_cast<float>(x), static_cast<float>(y), static_cast<float>(z) };
            const libconfig::Setting& n = p["normal"];
            x = n["x"];
            y = n["y"];
            z = n["z"];
            Math::Vector3D normal = { static_cast<float>(x), static_cast<float>(y), static_cast<float>(z) };
            normal.normalized();

            // Gestion du matériau
            std::shared_ptr<IMaterial> material;

            if (p.exists("material")) {
                // Matériau spécial
                std::string type = p["material"];
                if (type == "mirror") {
                    material = std::make_shared<MirrorMaterial>();
                }
            } else {
                // Couleur simple
                const libconfig::Setting& col = p["color"];
                Color c = { col["r"], col["g"], col["b"] };
                material = std::make_shared<FlatColorMaterial>(c);
            }

            Plane plane(origin, normal, material);
            _primitives.push_back(std::make_shared<Plane>(plane));
        }
    } catch (const libconfig::SettingNotFoundException& e) {
        std::cerr << "No planes found in the configuration file." << std::endl;
    }
}

void Parser::parseCylinders(const libconfig::Setting& cylList) {
    std::cerr << "Parsing Cylinders" << std::endl;
    try {
        for (int i = 0; i < cylList.getLength(); ++i) {
            const libconfig::Setting& c = cylList[i];
            const libconfig::Setting& o = c["base"];
            int x = o["x"];
            int y = o["y"];
            int z = o["z"];
            Math::Point3D base = { static_cast<float>(x), static_cast<float>(y), static_cast<float>(z) };
            const libconfig::Setting& n = c["axis"];
            x = n["x"];
            y = n["y"];
            z = n["z"];
            Math::Vector3D axis = { static_cast<float>(x), static_cast<float>(y), static_cast<float>(z) };
            int rInt = c["radius"];
            double r = static_cast<double>(rInt);

            // Gestion du matériau
            std::shared_ptr<IMaterial> material;

            if (c.exists("material")) {
                // Matériau spécial
                std::string type = c["material"];
                if (type == "mirror") {
                    material = std::make_shared<MirrorMaterial>();
                }
            } else {
                // Couleur simple
                const libconfig::Setting& col = c["color"];
                Color color = { col["r"], col["g"], col["b"] };
                material = std::make_shared<FlatColorMaterial>(color);
            }

            Cylinder cylinder(base, axis, r, material);
            _primitives.push_back(std::make_shared<Cylinder>(cylinder));
        }
    } catch (const libconfig::SettingNotFoundException& e) {
        std::cerr << "No cylinders found in the configuration file." << std::endl;
    }
}

void Parser::parseLimitedCylinders(const libconfig::Setting& cylList) {
    std::cerr << "Parsing Limited Cylinders" << std::endl;
    try {
        for (int i = 0; i < cylList.getLength(); ++i) {
            const libconfig::Setting& c = cylList[i];
            const libconfig::Setting& o = c["base"];
            int x = o["x"];
            int y = o["y"];
            int z = o["z"];
            Math::Point3D base = { static_cast<float>(x), static_cast<float>(y), static_cast<float>(z) };
            const libconfig::Setting& n = c["axis"];
            x = n["x"];
            y = n["y"];
            z = n["z"];
            Math::Vector3D axis = { static_cast<float>(x), static_cast<float>(y), static_cast<float>(z) };
            int rInt = c["radius"];
            double r = static_cast<double>(rInt);
            int hInt = c["height"];
            double h = static_cast<double>(hInt);

            // Gestion du matériau
            std::shared_ptr<IMaterial> material;

            if (c.exists("material")) {
                // Matériau spécial
                std::string type = c["material"];
                if (type == "mirror") {
                    material = std::make_shared<MirrorMaterial>();
                }
            } else {
                // Couleur simple
                const libconfig::Setting& col = c["color"];
                Color color = { col["r"], col["g"], col["b"] };
                material = std::make_shared<FlatColorMaterial>(color);
            }

            LimitedCylinder limitedCylinder(base, axis, r, h, material);
            _primitives.push_back(std::make_shared<LimitedCylinder>(limitedCylinder));
        }
    } catch (const libconfig::SettingNotFoundException& e) {
        std::cerr << "No limited cylinders found in the configuration file." << std::endl;
    }
}

void Parser::parseLights(const libconfig::Setting& light) {
    std::cerr << "Parsing Lights" << std::endl;
    parseAmbientLight(light["ambient"]);
    parseDirectionalLights(light["directional"]);
    parsePointLights(light["point"]);
}

void Parser::parseAmbientLight(const libconfig::Setting& ambient) {
    std::cerr << "Parsing Ambient Light" << std::endl;
    const libconfig::Setting& col = ambient["color"];
    Color c = { col["r"], col["g"], col["b"] };
    float intensity = ambient["intensity"];
    auto ambientLight = std::make_unique<AmbientLight>();
    ambientLight->setColor(c.r, c.g, c.b);
    ambientLight->setIntensity(intensity);
    _lights.push_back(std::move(ambientLight));
}

void Parser::parseDirectionalLights(const libconfig::Setting& directionalList) {
    for (int i = 0; i < directionalList.getLength(); i++) {
        const libconfig::Setting& directional = directionalList[i];
        if (!directional.exists("color") || !directional.exists("direction") || !directional.exists("intensity")) {
            std::cerr << "Invalid directional light configuration" << std::endl;
            continue; // Skip this light
        }
        const libconfig::Setting& dirCol = directional["color"];
        Color c2 = { dirCol["r"], dirCol["g"], dirCol["b"] };
        float intensity = directional["intensity"];
        const libconfig::Setting& dir = directional["direction"];
        int x = dir["x"];
        int y = dir["y"];
        int z = dir["z"];
        auto directionalLight = std::make_unique<DirectionalLight>();
        directionalLight->setColor(c2.r, c2.g, c2.b);
        directionalLight->setIntensity(intensity);
        directionalLight->setDirection(x, y, z);
        _lights.push_back(std::move(directionalLight));
    }
}

void Parser::parsePointLights(const libconfig::Setting& pointList) {
    std::cerr << "Parsing Point Lights" << std::endl;
    for (int i = 0; i < pointList.getLength(); i++) {
        const libconfig::Setting& point = pointList[i];
        if (!point.exists("color") || !point.exists("position") || !point.exists("intensity")) {
            std::cerr << "Invalid point light configuration" << std::endl;
            continue; // Skip this light
        }
        const libconfig::Setting& dirCol = point["color"];
        Color c2 = { dirCol["r"], dirCol["g"], dirCol["b"] };
        float intensity = point["intensity"];
        int reach = point["reach"];
        const libconfig::Setting& pos = point["position"];
        int x = pos["x"];
        int y = pos["y"];
        int z = pos["z"];
        auto pointLight = std::make_unique<PointLight>();
        pointLight->setColor(c2.r, c2.g, c2.b);
        pointLight->setIntensity(intensity);
        pointLight->setPosition(x, y, z);
        pointLight->setReach(reach);
        _lights.push_back(std::move(pointLight));
    }
}

void Parser::parse() {
    try {
        _cfg.readFile(_filepath.c_str());
        parseCamera(_cfg.lookup("camera"));
        parsePrimitives(_cfg.lookup("primitives"));
        parseLights(_cfg.lookup("lights"));
    } catch (const libconfig::ParseException& e) {
        std::cerr << "Parse error at " << e.getFile() << ":" << e.getLine()
                  << " - " << e.getError() << std::endl;
        throw;
    } catch (const libconfig::SettingNotFoundException& e) {
        std::cerr << "Missing setting: " << e.getPath() << std::endl;
        throw;
    }
}

const Camera& Parser::getCamera() const { return _camera; }
const std::vector<std::shared_ptr<IPrimitive>>& Parser::getPrimitives() const {
    return _primitives;
}
const std::vector<std::unique_ptr<ILight>>& Parser::getLights() const {
    return _lights;
}