/*
** EPITECH PROJECT, 2025
** RayTracerProject
** File description:
** Parser
*/

#include "../includes/Parser.hpp"
#include "../includes/FlatColorMaterial.hpp"
#include "../includes/MirrorMaterial.hpp"
#include <iostream>

Parser::Parser(const std::string& filepath) : _filepath(filepath) {}

void Parser::parse() {
    try {
        _cfg.readFile(_filepath.c_str());

        // --- Camera ---
        std::cerr << "Parsing Camera" << std::endl;
        const libconfig::Setting& cam = _cfg.lookup("camera");
        const libconfig::Setting& res = cam["resolution"];
        _camera.setResolution(res["width"], res["height"]);
        const libconfig::Setting& pos = cam["position"];
        int x = pos["x"];
        int y = pos["y"];
        int z = pos["z"];
        _camera.setPosition({ x, y, z });
        const libconfig::Setting& rot = cam["rotation"];
        x = rot["x"];
        y = rot["y"];
        z = rot["z"];
        _camera.setRotation({ x, y, z });
        int fov = cam["fieldOfView"];
        _camera.setFov(fov);

        // --- Spheres ---
        try {
            std::cerr << "Parsing Spheres" << std::endl;
            const libconfig::Setting& sphList = _cfg.lookup("primitives.spheres");
            for (int i = 0; i < sphList.getLength(); i++) {
                const libconfig::Setting& s = sphList[i];
                x = s["x"];
                y = s["y"];
                z = s["z"];
                Math::Vector3D pos = { x, y, z };
                int r = s["r"];

                // Gestion du matériau
                std::shared_ptr<IMaterial> material;
                
                if (s.exists("material")) {
                    // Matériau spécial
                    std::string type = s["material"];
                    if (type == "mirror") {
                        material = std::make_shared<MirrorMaterial>();
                    }
                    // Ajouter d'autres types ici si nécessaire
                } else {
                    // Couleur simple par défaut
                    const libconfig::Setting& col = s["color"];
                    Color c = { col["r"], col["g"], col["b"] };
                    material = std::make_shared<FlatColorMaterial>(c);
                }

                Sphere sphere(pos, r, material);
                _spheres.push_back(sphere);
            }
        } catch (const libconfig::SettingNotFoundException& e) {
            std::cerr << "No spheres found in the configuration file." << std::endl;
        }

        // --- Planes ---
        try {
            std::cerr << "Parsing Planes" << std::endl;
            const libconfig::Setting& planeList = _cfg.lookup("primitives.planes");
            for (int i = 0; i < planeList.getLength(); ++i) {
                const libconfig::Setting& p = planeList[i];
                const libconfig::Setting& o = p["origin"];
                x = o["x"];
                y = o["y"];
                z = o["z"];
                Math::Point3D origin = { x, y, z };
                const libconfig::Setting& n = p["normal"];
                x = n["x"];
                y = n["y"];
                z = n["z"];
                Math::Vector3D normal = { x, y, z };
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
                _planes.push_back(plane);
            }
        } catch (const libconfig::SettingNotFoundException& e) {
            std::cerr << "No planes found in the configuration file." << std::endl;
        }

        // --- Cylinders ---
        try {
            std::cerr << "Parsing Cylinders" << std::endl;
            const libconfig::Setting& cylinderList = _cfg.lookup("primitives.cylinders");
            for (int i = 0; i < cylinderList.getLength(); ++i) {
                const libconfig::Setting& c = cylinderList[i];
                const libconfig::Setting& base = c["base"];
                x = base["x"];
                y = base["y"];
                z = base["z"];
                Math::Point3D baseCenter = { x, y, z };
                const libconfig::Setting& axis = c["axis"];
                x = axis["x"];
                y = axis["y"];
                z = axis["z"];
                Math::Vector3D axisVec = { x, y, z };
                int radius = c["radius"];
                int height = c["height"];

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

                Cylinder cylinder(baseCenter, axisVec, radius, height, material);
                _cylinders.push_back(cylinder);
            }
        } catch (const libconfig::SettingNotFoundException& e) {
            std::cerr << "No cylinders found in the configuration file." << std::endl;
        }

        // --- Lights ---
        try {
            std::cerr << "Parsing Lights" << std::endl;
            const libconfig::Setting& light = _cfg.lookup("lights");
            const libconfig::Setting& ambient = light["ambient"];
            const libconfig::Setting& col = ambient["color"];
            Color c = { col["r"], col["g"], col["b"] };
            float intensity = ambient["intensity"];
            auto ambientLight = std::make_unique<AmbientLight>();
            ambientLight->setColor(c.r, c.g, c.b);
            ambientLight->setIntensity(intensity);
            _lights.push_back(std::move(ambientLight));

            // Directional Light
            const libconfig::Setting& directionalList = light["directional"];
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
        } catch (const libconfig::SettingNotFoundException& e) {
            std::cerr << "No lights found in the configuration file." << std::endl;
        }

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
const std::vector<Sphere>& Parser::getSpheres() const { return _spheres; }
const std::vector<Plane>& Parser::getPlanes() const { return _planes; }
const std::vector<Cylinder>& Parser::getCylinders() const { return _cylinders; }
const std::vector<std::unique_ptr<ILight>>& Parser::getLights() const {
    return _lights;
}