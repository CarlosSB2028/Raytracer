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

Scene::Scene() {}

Scene::~Scene() {}

void Scene::setCamera(const Camera &camera) { _camera = camera; }

void Scene::addPrimitive(std::shared_ptr<IPrimitive> primitive) {
  _primitives.add(primitive);
}

void Scene::addLight(std::unique_ptr<ILight> light) {
  _lights.push_back(std::move(light));
}

const Camera &Scene::getCamera() const { return _camera; }

const PrimitiveGroup &Scene::getPrimitives() const { return _primitives; }

const std::vector<std::unique_ptr<ILight>> &Scene::getLights() const {
  return _lights;
}

void Scene::render(bool sfml) {
  auto [width, height] = _camera.getResolution();

  if (sfml) {
    std::thread sfmlThread([&]() { displaySFML(width, height); });
    sfmlThread.join();
  }
}

void Scene::displaySFML(int width, int height) {
  std::cout << "SFML mode activated" << std::endl;
  std::cout << "Rendering scene of size " << width << "x" << height
            << std::endl;
  std::cout << "Number of primitives: " << _primitives.getPrimitives().size()
            << std::endl;
  std::cout << "Number of lights: " << _lights.size() << std::endl;

  if (_lights.empty()) {
    std::cout << "Warning: No lights in scene, adding default ambient light"
              << std::endl;
    auto defaultLight = std::make_unique<AmbientLight>();
    defaultLight->setIntensity(0.5f);
    defaultLight->setColor(255.0f, 255.0f, 255.0f);
    _lights.push_back(std::move(defaultLight));
  }

  sf::RenderWindow window(sf::VideoMode(width, height), "Ray Tracer");
  sf::Image image;
  image.create(width, height, sf::Color::Black);
  double u, v = 0;

  const auto &primitives = _primitives.getPrimitives();

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      u = static_cast<double>(x) / (width - 1);
      v = static_cast<double>(y) / (height - 1);
      Math::Ray r = _camera.ray(u, v);

      Lighting closestColor;
      closestColor.color = Color(255, 255, 255);
      closestColor.intensity = 0.0f;

      double closestDistance = -1;
      Math::Point3D intersectionPoint;
      bool enlightened = false;
      Color objColor;

      for (const auto &prim : primitives) {
        hitData hitResult = prim->hits(r);
        if (hitResult.distance > 0 &&
            (closestDistance == -1 || hitResult.distance < closestDistance)) {
          closestDistance = hitResult.distance;
          intersectionPoint = hitResult.intersection;
          objColor = prim->getMaterial()->getColor();
        }
      }

      if (closestDistance > 0) {
        enlightened = false;
        for (const auto &light : _lights) {
          closestColor =
              light->applyLight(intersectionPoint, closestColor, primitives);
          enlightened = true;
        }
      }

      if (!enlightened) {
        closestColor.color = Color(0, 0, 0);
      } else {
        closestColor.color = closestColor.color * closestColor.intensity;
        closestColor.color = closestColor.color * objColor;
      }

      sf::Color sfmlColor(static_cast<sf::Uint8>(closestColor.color.r),
                          static_cast<sf::Uint8>(closestColor.color.g),
                          static_cast<sf::Uint8>(closestColor.color.b));
      image.setPixel(x, y, sfmlColor);
    }

    if (y % (height / 10) == 0) {
      std::cout << "Rendering... " << (y * 100 / height) << "%" << std::endl;
    }
  }

  std::cout << "Rendering complete. Displaying window..." << std::endl;

  sf::Texture texture;
  texture.loadFromImage(image);
  sf::Sprite sprite(texture);

  while (window.isOpen()) {
    sf::Event event;
    while (window.pollEvent(event)) {
      if (event.type == sf::Event::Closed ||
          (event.type == sf::Event::KeyPressed &&
           event.key.code == sf::Keyboard::Escape)) {
        window.close();
      }
    }
    window.clear();
    window.draw(sprite);
    window.display();
  }
}
