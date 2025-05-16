/*
** EPITECH PROJECT, 2025
** RayTracerProject
** File description:
** Scene implementation
*/

#include "./Scene.hpp"
#include "../Exceptions/RayTracerException.hpp"
#include "../base/Parser.hpp"
#include "../lights/AmbientLight.hpp"
#include <algorithm>
#include <atomic>
#include <chrono>
#include <fstream>
#include <functional>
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

void Scene::setConfigFilePath(const std::string &path) {
  _configFilePath = path;
  _lastWriteTime = std::filesystem::last_write_time(path);
}

bool Scene::checkConfigModified() {
  if (_configFilePath.empty())
    return false;

  try {
    auto currentWriteTime = std::filesystem::last_write_time(_configFilePath);
    if (currentWriteTime != _lastWriteTime) {
      _lastWriteTime = currentWriteTime;
      return true;
    }
  } catch (const std::filesystem::filesystem_error &e) {
    std::cerr << "Error checking file modification time: " << e.what()
              << std::endl;
  }

  return false;
}

void Scene::reloadConfig() {
  try {
    std::cout << "Config file changed, reloading scene..." << std::endl;

    Parser parser(_configFilePath);
    parser.parse();

    _primitives = PrimitiveGroup();
    _lights.clear();

    _camera = parser.getCamera();

    for (const auto &primitive : parser.getPrimitives()) {
      _primitives.add(primitive);
    }

    for (const auto &light : parser.getLights()) {
      _lights.push_back(light->clone());
    }

    auto [width, height] = _camera.getResolution();
    _pixelBuffer = renderPixels(width, height, 4);

    std::cout << "Scene reloaded successfully!" << std::endl;
  } catch (const RayTracerException &e) {
    std::cerr << "Error reloading config: " << e.getFormattedMessage()
              << std::endl;
  } catch (const std::exception &e) {
    std::cerr << "Unhandled error reloading config: " << e.what() << std::endl;
  }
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

  _pixelBuffer = renderPixels(width, height, 4);

  writePPM(outputFile, width, height, _pixelBuffer);
  std::cout << "Image saved to " << outputFile << std::endl;

  if (sfml) {
    std::thread sfmlThread([&]() { displaySFML(width, height, _pixelBuffer); });
    sfmlThread.join();
  }
}

std::vector<Pixel> Scene::renderPixels(int width, int height,
                                       int samplesPerPixel = 4) {
  if (width <= 0 || height <= 0) {
    throw RenderingException(
        "Invalid dimensions for rendering: " + std::to_string(width) + "x" +
        std::to_string(height));
  }

  std::vector<Pixel> pixels(width * height);

  unsigned int numThreads = std::thread::hardware_concurrency();
  if (numThreads == 0)
    numThreads = 4;

  std::cout << "Rendering using " << numThreads << " threads" << std::endl;

  int rowsPerThread = height / numThreads;

  std::vector<std::thread> threads;

  std::atomic<int> completedRows(0);
  std::atomic<bool> renderingComplete(false);

  auto renderRows = [this, width, height, samplesPerPixel, &pixels,
                     &completedRows](int startRow, int endRow) {
    int sampleSide = static_cast<int>(std::sqrt(samplesPerPixel));

    for (int y = startRow; y < endRow; y++) {
      for (int x = 0; x < width; x++) {
        int r = 0, g = 0, b = 0;

        for (int sy = 0; sy < sampleSide; sy++) {
          for (int sx = 0; sx < sampleSide; sx++) {
            double u =
                std::min(1.0, (x + (sx + 0.5) / sampleSide) / (width - 1));
            double v =
                std::min(1.0, (y + (sy + 0.5) / sampleSide) / (height - 1));
            Math::Ray ray = _camera.ray(u, v);

            Lighting closestColor;
            closestColor.color = Color(255, 255, 255);
            closestColor.intensity = 0.0f;

            Lighting ambientLight = {Color(0, 0, 0), 0.0f};
            bool enlightened = false;
            Color objColor;
            std::shared_ptr<IMaterial> material = nullptr;
            //Math::Vector3D normal;

            hitData closestHit;
            closestHit.distance = -1;

            const auto &primitives = _primitives.getPrimitives();
            for (const auto &prim : primitives) {
              hitData hitResult = prim->hits(ray);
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
                      ray, closestHit.normal, closestHit.intersection, primitives,
                      _lights, 5);
                  float reflectivity = material->getReflectivity();
                  objColor = objColor * (1.0f - reflectivity) + reflectionColor;
                } else if (material->getType() == IMaterial::TRANSPARENT) {
                  objColor = material->getColor();
                  Color transparentColor = material->computeRefraction(
                      ray, closestHit.normal, closestHit.intersection, primitives,
                      _lights, 5);
                  float transparency = material->getTransparency();
                  objColor =
                      objColor * (1.0f - transparency) + transparentColor;
                } else if (material->getType() == IMaterial::REFRACTIVE) {
                  objColor = material->getColor();
                  Color refractiveColor = material->computeRefraction(
                      ray, closestHit.normal, closestHit.intersection, primitives,
                      _lights, 5);
                  float transparency = material->getTransparency();
                  objColor = objColor * (1.0f - transparency) + refractiveColor;
                } else if (material->getType() == IMaterial::CHESSBOARD) {
                  objColor = material->getColorAt(closestHit.intersection);
                } else if (material->getType() == IMaterial::PERLIN_NOISE) {
                  objColor = material->getColorAt(closestHit.intersection);
                } else if (material->getType() == IMaterial::TEXTURE_FILE) {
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

              closestColor.color.r = std::min(
                  255, std::max(static_cast<int>(closestColor.color.r),
                                static_cast<int>(ambientLight.color.r)));
              closestColor.color.g = std::min(
                  255, std::max(static_cast<int>(closestColor.color.g),
                                static_cast<int>(ambientLight.color.g)));
              closestColor.color.b = std::min(
                  255, std::max(static_cast<int>(closestColor.color.b),
                                static_cast<int>(ambientLight.color.b)));
            }

            r += closestColor.color.r;
            g += closestColor.color.g;
            b += closestColor.color.b;
          }
        }

        pixels[y * width + x] = {static_cast<sf::Uint8>(r / samplesPerPixel),
                                 static_cast<sf::Uint8>(g / samplesPerPixel),
                                 static_cast<sf::Uint8>(b / samplesPerPixel)};
      }
      completedRows.fetch_add(1);
    }
  };

  for (unsigned int i = 0; i < numThreads; i++) {
    int startRow = i * rowsPerThread;
    int endRow = (i == numThreads - 1) ? height : (i + 1) * rowsPerThread;
    threads.emplace_back(renderRows, startRow, endRow);
  }

  std::thread progressThread([&completedRows, &renderingComplete, height]() {
    while (!renderingComplete) {
      int rowsDone = completedRows.load();
      int percentage = (rowsDone * 100) / height;

      std::cout << "\rRendering progress: " << percentage << "% (" << rowsDone
                << "/" << height << " rows)" << std::flush;

      std::this_thread::sleep_for(std::chrono::milliseconds(100));

      if (rowsDone >= height)
        break;
    }
    std::cout << "\rRendering complete: 100% (" << height << "/" << height
              << " rows)" << std::endl;
  });

  for (auto &thread : threads) {
    thread.join();
  }

  renderingComplete = true;
  progressThread.join();

  return pixels;
}

void Scene::displaySFML(int width, int height,
                        const std::vector<Pixel> &pixels) {
  std::cout << "Displaying window with SFML..." << std::endl;

  sf::RenderWindow window(sf::VideoMode(width, height), "Ray Tracer");
  sf::Image image;
  image.create(width, height, sf::Color::Black);
  sf::Texture texture;
  sf::Sprite sprite;

  updateSFMLImage(image, width, height, pixels);
  texture.loadFromImage(image);
  sprite.setTexture(texture);

  sf::Clock reloadClock;
  const float reloadCheckInterval = 1.f;

  while (window.isOpen()) {
    sf::Event event;
    while (window.pollEvent(event)) {
      if (event.type == sf::Event::Closed ||
          (event.type == sf::Event::KeyPressed &&
           event.key.code == sf::Keyboard::Escape)) {
        window.close();
      }
    }

    if (reloadClock.getElapsedTime().asSeconds() >= reloadCheckInterval) {
      reloadClock.restart();

      if (checkConfigModified()) {
        reloadConfig();
        window.create(sf::VideoMode(width, height), "Ray Tracer");
        updateSFMLImage(image, width, height, _pixelBuffer);
        texture.loadFromImage(image);
        sprite.setTexture(texture);
      }
    }

    window.clear();
    window.draw(sprite);
    window.display();
  }
}

void Scene::updateSFMLImage(sf::Image &image, int width, int height,
                            const std::vector<Pixel> &pixels) {
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      const auto &pixel = pixels[y * width + x];
      image.setPixel(x, y, sf::Color(pixel.r, pixel.g, pixel.b));
    }
  }
}

void Scene::writePPM(const std::string &filename, int width, int height,
                     const std::vector<Pixel> &pixels) {
  std::ofstream file(filename);
  if (!file.is_open()) {
    throw FileException("Could not open file " + filename + " for writing");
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
