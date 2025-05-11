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

void Scene::addCylinder(const Cylinder& cylinder)
{
    _cylinders.push_back(cylinder);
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

const std::vector<Cylinder>& Scene::getCylinders() const
{
    return _cylinders;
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
    std::vector<IPrimitive*> iprimitives;
    double u, v = 0;

    for (auto &sphere : _spheres)
        iprimitives.push_back(&sphere);
    for (auto &plane : _planes)
        iprimitives.push_back(&plane);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            u = static_cast<double>(x) / (width - 1);
            v = static_cast<double>(y) / (height - 1);
            Math::Ray r = _camera.ray(u, v);

            Lighting closestColor;
            closestColor.color = Color(255, 255, 255);
            closestColor.intensity = 0.0f;

            double closestDistance = -1;
            double newDistance = -1;
            Math::Point3D intersectionPoint;
            bool enlightened = false;
            Color sphereColor;

            for (auto &sphere : _spheres) {
                hitData hitResult = sphere.hits(r);
                newDistance = hitResult.distance;
                if (newDistance != -1 && (closestDistance == -1 || newDistance < closestDistance)) {
                    closestDistance = newDistance;
                    intersectionPoint = hitResult.intersection;
                    sphereColor = sphere.getMaterial()->getColor();
                }
            }

            for (auto &plane : _planes) {
                hitData hitResult = plane.hits(r);
                newDistance = hitResult.distance;
                if (newDistance != -1 && (closestDistance == -1 || newDistance < closestDistance)) {
                    closestDistance = newDistance;
                    sphereColor = plane.getMaterial()->getColor();
                    intersectionPoint = hitResult.intersection;
                }
            }

            for (auto &cylinder : _cylinders) {
                hitData hitResult = cylinder.hits(r);
                newDistance = hitResult.distance;
                if (newDistance != -1 && (closestDistance == -1 || newDistance < closestDistance)) {
                    closestDistance = newDistance;
                    sphereColor = cylinder.getMaterial()->getColor();
                    intersectionPoint = hitResult.intersection;
                }
            }
            // Apply light to the closest object
            if (closestDistance != -1) {
                enlightened = false;
                for (auto &light : _lights) {
                    closestColor = light->applyLight(intersectionPoint, closestColor, iprimitives);
                    enlightened = true;
                }
            }
            if (!enlightened)
                closestColor.color = Color(0, 0, 0);
            else {
                closestColor.color = closestColor.color * closestColor.intensity;
                closestColor.color = closestColor.color * sphereColor;
            }
            sf::Color sfmlColor(closestColor.color.r, closestColor.color.g, closestColor.color.b);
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
