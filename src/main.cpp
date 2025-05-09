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

static void displaySFML(int width, int height, Parser &parser)
{
    std::cout << "SFML mode activated" << std::endl;
    Camera cam = parser.getCamera();
    std::vector<Sphere> spheres = parser.getSpheres();
    std::vector<Plane> planes = parser.getPlanes();
    const std::vector<std::unique_ptr<ILight>>& lights = parser.getLights();

    sf::RenderWindow window(sf::VideoMode(width, height), "Ray Tracer");
    sf::Image image;
    image.create(width, height, sf::Color::Black);

    double u, v = 0;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            u = static_cast<double>(x) / (width - 1);
            v = static_cast<double>(y) / (height - 1);
            Math::Ray r = cam.ray(u, v);
            Color closestColor(0, 0, 0);
            double closestDistance = -1;
            double newDistance = -1;
            Math::Point3D intersectionPoint;
            bool enlightened = false;

            for (auto &sphere : spheres) {
                hitData hitResult = sphere.hits(r);
                newDistance = hitResult.distance;
                if (newDistance != -1 && (closestDistance == -1 || newDistance < closestDistance)) {
                    closestDistance = newDistance;
                    closestColor = sphere.getColor();
                    intersectionPoint = hitResult.intersection;
                }
            }

            for (auto &plane : planes) {
                hitData hitResult = plane.hits(r);
                newDistance = hitResult.distance;
                if (newDistance != -1 && (closestDistance == -1 || newDistance < closestDistance)) {
                    closestDistance = newDistance;
                    closestColor = plane.getColor();
                    intersectionPoint = hitResult.intersection;
                }
            }
            // future function to apply lights at once
            if (closestDistance != -1) {
                enlightened = false;
                for (auto &light : lights) {
                    closestColor = light->applyLight(intersectionPoint, closestColor);
                    enlightened = true;
                }
            }
            if (!enlightened)
                closestColor = Color(0, 0, 0);
            sf::Color sfmlColor(closestColor.r, closestColor.g, closestColor.b);
            image.setPixel(x, y, sfmlColor);
        }
    }
    sf::Texture texture;
    texture.loadFromImage(image);
    sf::Sprite sprite(texture);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed || (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape))
                window.close();
        }
        window.clear();
        window.draw(sprite);
        window.display();
    }
}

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
    // scene->render(sfml);
    Camera cam = parser.getCamera();
    auto [width, height] = cam.getResolution();

    if (sfml) {
        std::thread sfmlThread([&]() {
            displaySFML(width, height, parser);
        });
        sfmlThread.join();
    }
    return 0;
}
