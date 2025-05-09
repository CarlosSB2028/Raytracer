/*
** EPITECH PROJECT, 2025
** RayTracerProject
** File description:
** Scene implementation
*/

#include "../includes/Scene.hpp"
#include <iostream>
#include <thread>

Scene::Scene()
{
}

Scene::~Scene()
{
}

void Scene::setCamera(const Camera& camera)
{
    _camera = camera;
}

void Scene::addSphere(const Sphere& sphere)
{
    _spheres.push_back(sphere);
}

void Scene::addPlane(const Plane& plane)
{
    _planes.push_back(plane);
}

void Scene::addLight(std::unique_ptr<ILight> light)
{
    _lights.push_back(std::move(light));
}

const Camera& Scene::getCamera() const
{
    return _camera;
}

const std::vector<Sphere>& Scene::getSpheres() const
{
    return _spheres;
}

const std::vector<Plane>& Scene::getPlanes() const
{
    return _planes;
}

const std::vector<std::unique_ptr<ILight>>& Scene::getLights() const
{
    return _lights;
}

void Scene::render(bool sfml)
{
    auto [width, height] = _camera.getResolution();

    if (sfml) {
        std::thread sfmlThread([&]() {
            displaySFML(width, height);
        });
        sfmlThread.join();
    }
}

void Scene::displaySFML(int width, int height)
{
    std::cout << "SFML mode activated" << std::endl;

    sf::RenderWindow window(sf::VideoMode(width, height), "Ray Tracer");
    sf::Image image;
    image.create(width, height, sf::Color::Black);

    double u, v = 0;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            u = static_cast<double>(x) / (width - 1);
            v = static_cast<double>(y) / (height - 1);
            Math::Ray r = _camera.ray(u, v);
            Color closestColor(0, 0, 0);
            double closestDistance = -1;
            double newDistance = -1;
            Math::Point3D intersectionPoint;
            bool enlightened = false;

            for (auto &sphere : _spheres) {
                hitData hitResult = sphere.hits(r);
                newDistance = hitResult.distance;
                if (newDistance != -1 && (closestDistance == -1 || newDistance < closestDistance)) {
                    closestDistance = newDistance;
                    closestColor = sphere.getColor();
                    intersectionPoint = hitResult.intersection;
                }
            }

            for (auto &plane : _planes) {
                hitData hitResult = plane.hits(r);
                newDistance = hitResult.distance;
                if (newDistance != -1 && (closestDistance == -1 || newDistance < closestDistance)) {
                    closestDistance = newDistance;
                    closestColor = plane.getColor();
                    intersectionPoint = hitResult.intersection;
                }
            }
            if (closestDistance != -1) {
                enlightened = false;
                for (auto &light : _lights) {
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
