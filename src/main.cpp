/*
** EPITECH PROJECT, 2025
** main.cpp
** File description:
** _
*/

#include <SFML/Graphics.hpp>
#include <filesystem>
#include <iostream>
#include "../includes/Camera.hpp"
#include "../includes/Parser.hpp"
#include "../includes/Scene.hpp"
#include "../includes/SceneBuilder.hpp"
#include "./Exceptions/RayTracerException.hpp"
#include "./plugin/LightFactory.hpp"
#include "./plugin/PluginManager.hpp"
#include "./plugin/PrimitiveFactory.hpp"

void displayHelp() {
    std::cout << "USAGE: ./raytracer <config_file> [options]" << std::endl;
    std::cout << "SCENE_FILE: scene configuration" << std::endl;
    std::cout << "Options:" << std::endl;
    std::cout << "  -sfml        Display the rendered image with SFML"
              << std::endl;
    std::cout << "  -o <file>    Specify output PPM file (default: output.ppm)"
              << std::endl;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        displayHelp();
        return 84;
    }

    if (std::string(argv[1]) == "-help" || std::string(argv[1]) == "--help") {
        displayHelp();
        return 0;
    }

    if (!std::filesystem::exists(argv[1])) {
        std::cerr << "Error: Config file '" << argv[1] << "' does not exist"
                  << std::endl;
        return 84;
    }

    bool sfml = false;
    std::string outputFile = "output.ppm";

    for (int i = 2; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "-sfml") {
            sfml = true;
        } else if (arg == "-o" && i + 1 < argc) {
            outputFile = argv[++i];
        } else {
            std::cerr << "Unknown argument: " << arg << std::endl;
            displayHelp();
            return 84;
        }
    }

    try {
        if (!std::filesystem::exists("./plugins")) {
            std::filesystem::create_directory("./plugins");
        }

        PluginManager::getInstance().loadPlugins("./plugins");

        auto &lightFactory = LightFactory::getInstance();
        auto lightTypes = lightFactory.getRegisteredTypes();
        std::cout << "Available light types: ";
        for (const auto &type : lightTypes) {
            std::cout << type << " ";
        }
        std::cout << std::endl;

        auto &primitiveFactory = PrimitiveFactory::getInstance();
        auto primitiveTypes = primitiveFactory.getRegisteredTypes();
        std::cout << "Available primitive types: ";
        for (const auto &type : primitiveTypes) {
            std::cout << type << " ";
        }
        std::cout << std::endl;

        Parser parser(argv[1]);
        parser.parse();
        std::cout << "Parsing completed successfully!" << std::endl;

        SceneBuilder sceneBuilder;
        sceneBuilder.buildFromParser(parser);
        std::unique_ptr<Scene> scene = sceneBuilder.build();

        scene->render(sfml, outputFile);

        return 0;
    } catch (const RayTracerException &e) {
        std::cerr << "Error: " << e.getFormattedMessage() << std::endl;
        return 84;
    } catch (const std::exception &e) {
        std::cerr << "Unhandled error: " << e.what() << std::endl;
        return 84;
    }
}
