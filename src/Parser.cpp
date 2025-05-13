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
    if (!primitives.exists("spheres") && !primitives.exists("planes")) {
        std::cerr << "No primitives found in the configuration file." << std::endl;
        return; // Skip this primitives
    }
    if (primitives.exists("spheres")) {
        parseSpheres(primitives.lookup("spheres"));
    }
    if (primitives.exists("planes")) {
        parsePlanes(primitives.lookup("planes"));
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
    std::cerr << "Parsing Directional Lights" << std::endl;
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
        float diffuse = directional["diffuseCoeff"];
        float specular = directional["specularCoeff"];
        int shininess = directional["shininess"];
        auto directionalLight = std::make_unique<DirectionalLight>();
        directionalLight->setColor(c2.r, c2.g, c2.b);
        directionalLight->setIntensity(intensity);
        directionalLight->setDirection(x, y, z);
        directionalLight->setDiffuseCoeff(diffuse);
        directionalLight->setSpecularCoeff(specular);
        directionalLight->setShininess(shininess);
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
        float diffuse = point["diffuseCoeff"];
        float specular = point["specularCoeff"];
        int shininess = point["shininess"];
        auto pointLight = std::make_unique<PointLight>();
        pointLight->setColor(c2.r, c2.g, c2.b);
        pointLight->setIntensity(intensity);
        pointLight->setPosition(x, y, z);
        pointLight->setReach(reach);
        pointLight->setDiffuseCoeff(diffuse);
        pointLight->setSpecularCoeff(specular);
        pointLight->setShininess(shininess);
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