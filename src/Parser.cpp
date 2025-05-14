/*
** EPITECH PROJECT, 2025
** Parser.cpp missing functions
** File description:
** Implementation of missing Parser methods
*/

#include "../includes/Parser.hpp"
#include <iostream>
#include "../includes/AmbientLight.hpp"
#include "../includes/FlatColorMaterial.hpp"
#include "../includes/MirrorMaterial.hpp"
#include "../includes/PointLight.hpp"
#include "./Exceptions/RayTracerException.hpp"
#include "./plugin/LightFactory.hpp"
#include "./plugin/PluginManager.hpp"
#include "./plugin/PrimitiveFactory.hpp"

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
        std::cerr << "Parse error at " << e.getFile() << ":" << e.getLine()
                  << " - " << e.getError() << std::endl;
        throw ParseException(e);
    } catch (const libconfig::SettingNotFoundException &e) {
        std::cerr << "Missing setting: " << e.getPath() << std::endl;
        throw SettingNotFoundException(e);
    }
}

void Parser::parseCamera(const libconfig::Setting &cam) {
    try {
        if (!cam.exists("position") || !cam.exists("rotation") ||
            !cam.exists("fieldOfView")) {
            std::cerr << "Invalid camera configuration" << std::endl;
            throw ConfigException(
                "Invalid camera configuration - missing required fields");
        }

        std::cerr << "Parsing Camera" << std::endl;
        const libconfig::Setting &res = cam["resolution"];
        _camera.setResolution(res["width"], res["height"]);
        const libconfig::Setting &pos = cam["position"];
        int x = pos["x"];
        int y = pos["y"];
        int z = pos["z"];
        _camera.setPosition({static_cast<float>(x), static_cast<float>(y),
            static_cast<float>(z)});
        const libconfig::Setting &rot = cam["rotation"];
        x = rot["x"];
        y = rot["y"];
        z = rot["z"];
        _camera.setRotation({static_cast<float>(x), static_cast<float>(y),
            static_cast<float>(z)});
        int fov = cam["fieldOfView"];
        _camera.setFov(fov);
    } catch (const libconfig::SettingNotFoundException &e) {
        throw SettingNotFoundException(e);
    } catch (const libconfig::SettingTypeException &e) {
        throw SettingTypeException(e);
    }
}

void Parser::parsePrimitives(const libconfig::Setting &primitives) {
    auto &primitiveFactory = PrimitiveFactory::getInstance();
    std::vector<std::string> registeredTypes =
        primitiveFactory.getRegisteredTypes();

    if (registeredTypes.empty()) {
        std::cerr
            << "No primitive plugins registered, using legacy parsing methods"
            << std::endl;
    }

    for (const auto &primitiveType : registeredTypes) {
        std::string listName = primitiveType + "s";
        if (primitives.exists(listName)) {
            const libconfig::Setting &typeList = primitives[listName];
            for (int i = 0; i < typeList.getLength(); i++) {
                auto primitive = primitiveFactory.createPrimitive(
                    primitiveType, typeList[i]);
                if (primitive) {
                    _primitives.push_back(primitive);
                }
            }
        }
    }

    if (_primitives.empty()) {
        std::cerr
            << "Warning: No primitive objects found in the configuration file."
            << std::endl;
    } else {
        std::cerr << "Parsed " << _primitives.size()
                  << " primitives successfully" << std::endl;
    }
}

void Parser::parseLights(const libconfig::Setting &light) {
    auto &lightFactory = LightFactory::getInstance();
    std::vector<std::string> registeredTypes =
        lightFactory.getRegisteredTypes();

    if (light.exists("ambient") && lightFactory.isTypeRegistered("ambient")) {
        auto ambientLight =
            lightFactory.createLight("ambient", light["ambient"]);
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

    if (_lights.empty()) {
        std::cerr << "Warning: No lights found in the configuration file."
                  << std::endl;
    } else {
        std::cerr << "Parsed " << _lights.size() << " lights successfully"
                  << std::endl;
    }
}

const Camera &Parser::getCamera() const {
    return _camera;
}

const std::vector<std::shared_ptr<IPrimitive>> &Parser::getPrimitives() const {
    return _primitives;
}

const std::vector<std::unique_ptr<ILight>> &Parser::getLights() const {
    return _lights;
}
