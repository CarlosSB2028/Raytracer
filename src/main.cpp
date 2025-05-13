/*
** EPITECH PROJECT, 2025
** main.cpp
** File description:
** _
*/

#include "../includes/Camera.hpp"
#include "../includes/Parser.hpp"
#include "../includes/Scene.hpp"
#include "../includes/SceneBuilder.hpp"
#include "./plugin/LightFactory.hpp"
#include "./plugin/PluginManager.hpp"
#include "./plugin/PrimitiveFactory.hpp"
#include <SFML/Graphics.hpp>
#include <filesystem>
#include <iostream>

int main(int argc, char **argv) {
  if (argc < 2) {
    std::cerr << "Usage: ./raytracer <config_file> [-sfml]" << std::endl;
    return 84;
  }

  if (!std::filesystem::exists(argv[1])) {
    std::cerr << "Error: Config file '" << argv[1] << "' does not exist"
              << std::endl;
    return 84;
  }

  bool sfml = argc > 2 && std::string(argv[2]) == "-sfml";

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

    scene->render(sfml);

    return 0;
  } catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << std::endl;
    return 84;
  }
}
