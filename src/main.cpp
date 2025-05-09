/*
** EPITECH PROJECT, 2025
** main.cpp
** File description:
** _
*/

#include <iostream>
#include "../includes/Parser.hpp"
#include "../includes/SceneBuilder.hpp"
#include "../includes/Camera.hpp"
#include "../includes/Sphere.hpp"
#include "../includes/Plane.hpp"
#include "../includes/Scene.hpp"
#include <SFML/Graphics.hpp>
#include <thread>

int main(int, char **av)
{
    if (av[1] == nullptr) {
        std::cerr << "Usage: ./raytracer <config_file> [-sfml]" << std::endl;
        return 84;
    }
    Parser parser(av[1]);
    bool sfml = av[2] && std::string(av[2]) == "-sfml";
    parser.parse();
    std::cout << "Parsing completed successfully!" << std::endl;
    SceneBuilder sceneBuilder;
    sceneBuilder.buildFromParser(parser);
    std::unique_ptr<Scene> scene = sceneBuilder.build();
    scene->render(sfml);
}
