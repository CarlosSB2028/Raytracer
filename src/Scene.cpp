/*
** EPITECH PROJECT, 2025
** RayTracerProject
** File description:
** Scene implementation
*/

#include "../includes/Scene.hpp"
#include "../includes/AmbientLight.hpp"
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

void Scene::addPrimitive(std::shared_ptr<IPrimitive> primitive) {
    _primitives.add(primitive);
}

void Scene::addLight(std::unique_ptr<ILight> light)
{
    _lights.push_back(std::move(light));
}

const Camera& Scene::getCamera() const
{
    return _camera;
}

const PrimitiveGroup& Scene::getPrimitives() const
{
    return _primitives;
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

    // Récupère toutes les primitives du groupe
    const auto& primitives = _primitives.getPrimitives();

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            u = static_cast<double>(x) / (width - 1);
            v = static_cast<double>(y) / (height - 1);
            Math::Ray r = _camera.ray(u, v);

            Lighting closestColor;
            closestColor.color = Color(255, 255, 255);
            closestColor.intensity = 0.0f;

            bool enlightened = false;
            Color objColor;
            hitData closestPoint;
            closestPoint.distance = -1;
            closestPoint.intersection = Math::Point3D(0, 0, 0);
            closestPoint.normal = Math::Vector3D(0, 0, 0);
            Lighting ambientLight = { Color(0, 0, 0), 0.0f };

            // Teste l'intersection avec toutes les primitives
            for (const auto& prim : primitives) {
                hitData hitResult = prim->hits(r);
                if (hitResult.distance > 0 && (closestPoint.distance < 0 || hitResult.distance < closestPoint.distance)) {
                    objColor = prim->getMaterial()->getColor();
                    closestPoint = hitResult;
                }
            }

            // Applique l'éclairage si intersection trouvée
            if (closestPoint.distance > 0) {
                enlightened = false;
                for (const auto& light : _lights) {
                    if (dynamic_cast<AmbientLight*>(light.get())) {
                        ambientLight = light->applyLight(closestPoint.intersection, closestPoint.normal, _camera.getPosition(), ambientLight, primitives);
                    }
                    closestColor = light->applyLight(closestPoint.intersection, closestPoint.normal, _camera.getPosition(), closestColor, primitives);
                    enlightened = true;
                }
            }

            // Calcule la couleur finale
            if (!enlightened) {
                closestColor.color = Color(0, 0, 0);
            } else {
                ambientLight.color = ambientLight.color * ambientLight.intensity;
                ambientLight.color = ambientLight.color * objColor;
                closestColor.color = closestColor.color * closestColor.intensity;
                closestColor.color = closestColor.color * objColor;
            }

            // Dessine le pixel
            sf::Color sfmlColor(
                std::max(static_cast<sf::Uint8>(closestColor.color.r), static_cast<sf::Uint8>(ambientLight.color.r)),
                std::max(static_cast<sf::Uint8>(closestColor.color.g), static_cast<sf::Uint8>(ambientLight.color.g)),
                std::max(static_cast<sf::Uint8>(closestColor.color.b), static_cast<sf::Uint8>(ambientLight.color.b))
            );
            image.setPixel(x, y, sfmlColor);
        }
    }

    // Affiche l'image SFML
    sf::Texture texture;
    texture.loadFromImage(image);
    sf::Sprite sprite(texture);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed ||
                (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)) {
                window.close();
            }
        }
        window.clear();
        window.draw(sprite);
        window.display();
    }
}