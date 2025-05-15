/*
** EPITECH PROJECT, 2025
** RayTracerProject
** File description:
** Scene implementation
*/

#include "../includes/Scene.hpp"
#include "../includes/AmbientLight.hpp"
#include <fstream>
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

void Scene::render(bool sfml, const std::string &outputFile) {
  auto [width, height] = _camera.getResolution();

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

  _pixelBuffer = renderPixels(width, height);

  writePPM(outputFile, width, height, _pixelBuffer);
  std::cout << "Image saved to " << outputFile << std::endl;

  if (sfml) {
    std::thread sfmlThread([&]() { displaySFML(width, height, _pixelBuffer); });
    sfmlThread.join();
  }
}

std::vector<Pixel> Scene::renderPixels(int width, int height) {
  std::vector<Pixel> pixels;
  pixels.resize(width * height);

  const auto &primitives = _primitives.getPrimitives();
  double u, v = 0;

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      u = static_cast<double>(x) / (width - 1);
      v = static_cast<double>(y) / (height - 1);
      Math::Ray r = _camera.ray(u, v);

      Lighting closestColor;
      closestColor.color = Color(255, 255, 255);
      closestColor.intensity = 0.0f;

      Lighting ambientLight = {Color(0, 0, 0), 0.0f};
      bool enlightened = false;
      Color objColor;
      std::shared_ptr<IMaterial> material = nullptr;
      Math::Vector3D normal;

      hitData closestHit;
      closestHit.distance = -1;

      for (const auto &prim : primitives) {
        hitData hitResult = prim->hits(r);
        if (hitResult.distance > 0 &&
            (closestHit.distance < 0 ||
             hitResult.distance < closestHit.distance)) {
          closestHit = hitResult;
          material = prim->getMaterial();
          if (material->getType() == IMaterial::FLAT_COLOR) {
            objColor = material->getColor();
          } else if (material->getType() == IMaterial::MIRROR) {
            objColor = material->getColor();
            Color reflectionColor = material->computeReflection(
                r, closestHit.normal, closestHit.intersection,
                primitives, _lights, 5);
            float reflectivity = material->getReflectivity();
            objColor = objColor * (1.0f - reflectivity) + reflectionColor;
          } else if (material->getType() == IMaterial::TRANSPARENT) {
            objColor = material->getColor();
            Color transparentColor = material->computeRefraction(
                r, closestHit.normal, closestHit.intersection,
                primitives, _lights, 5);
            float transparency = material->getTransparency();
            objColor = objColor * (1.0f - transparency) + transparentColor;
          } else if (material->getType() == IMaterial::REFRACTIVE) {
            objColor = material->getColor();
            Color refractiveColor = material->computeRefraction(
                r, closestHit.normal, closestHit.intersection,
                primitives, _lights, 5);
            float transparency = material->getTransparency();
            objColor = objColor * (1.0f - transparency) + refractiveColor;
          } else if (material->getType() == IMaterial::CHESSBOARD) {
            objColor = material->getColorAt(closestHit.intersection);
          } else if (material->getType() == IMaterial::PERLIN_NOISE) {
            objColor = material->getColorAt(closestHit.intersection);
          } else {
            objColor = material->getColor();
          }
        }
      }

      if (closestHit.distance > 0) {
        enlightened = false;
        for (const auto &light : _lights) {
          if (dynamic_cast<AmbientLight *>(light.get())) {
            ambientLight = light->applyLight(
                closestHit.intersection, closestHit.normal,
                _camera.getPosition(), ambientLight, primitives);
          } else {
            closestColor = light->applyLight(
                closestHit.intersection, closestHit.normal,
                _camera.getPosition(), closestColor, primitives);
          }
          enlightened = true;
        }
      }

      if (!enlightened) {
        closestColor.color = Color(0, 0, 0);
      } else {
        ambientLight.color = ambientLight.color * ambientLight.intensity;
        ambientLight.color = ambientLight.color * objColor;

        closestColor.color = closestColor.color * closestColor.intensity;
        closestColor.color = closestColor.color * objColor;

        closestColor.color.r =
            std::min(255, std::max(static_cast<int>(closestColor.color.r),
                                   static_cast<int>(ambientLight.color.r)));
        closestColor.color.g =
            std::min(255, std::max(static_cast<int>(closestColor.color.g),
                                   static_cast<int>(ambientLight.color.g)));
        closestColor.color.b =
            std::min(255, std::max(static_cast<int>(closestColor.color.b),
                                   static_cast<int>(ambientLight.color.b)));
      }

      pixels[y * width + x] = {static_cast<sf::Uint8>(closestColor.color.r),
                               static_cast<sf::Uint8>(closestColor.color.g),
                               static_cast<sf::Uint8>(closestColor.color.b)};
    }

    if (height >= 10 && y % (height / 10) == 0) {
      std::cout << "Rendering... " << (y * 100 / height) << "%" << std::endl;
    }
  }

  std::cout << "Rendering complete." << std::endl;
  return pixels;
}

void Scene::displaySFML(int width, int height,
                        const std::vector<Pixel> &pixels) {
  std::cout << "Displaying window with SFML..." << std::endl;

  sf::RenderWindow window(sf::VideoMode(width, height), "Ray Tracer");
  sf::Image image;
  image.create(width, height, sf::Color::Black);

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      const auto &pixel = pixels[y * width + x];
      image.setPixel(x, y, sf::Color(pixel.r, pixel.g, pixel.b));
    }
  }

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

void Scene::writePPM(const std::string &filename, int width, int height,
                     const std::vector<Pixel> &pixels) {
  std::ofstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Error: Could not open file " << filename << " for writing"
              << std::endl;
    return;
  }

  file << "P3" << std::endl;
  file << width << " " << height << std::endl;
  file << "255" << std::endl;

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      const auto &pixel = pixels[y * width + x];
      file << static_cast<int>(pixel.r) << " " << static_cast<int>(pixel.g)
           << " " << static_cast<int>(pixel.b) << " ";

      if (x % 5 == 4) {
        file << std::endl;
      }
    }
    file << std::endl;
  }

  file.close();
}
