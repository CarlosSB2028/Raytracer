// Copyright 2025 <Epitech>
/*
** EPITECH PROJECT, 2025
** B-OOP-400 Raytracer
** File description:
** Screen class
*/

#pragma once

#include "Camera.hpp"

#include "Cylinder.hpp"
#include "GroupLights.hpp"
#include "ILight.hpp"
#include "Math.hpp"
#include "Plane.hpp"
#include "PrimitiveGroup.hpp"
#include "Screen.hpp"
#include "Sphere.hpp"
#include "math.h"
#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include <vector>

struct Pixel {
  sf::Uint8 r, g, b;
};

class Scene {
private:
  Camera _camera;
  PrimitiveGroup _primitives;
  std::vector<std::unique_ptr<ILight>> _lights;
  std::vector<Pixel> _pixelBuffer;

  void displaySFML(int width, int height, const sf::Image &image,
                   const std::string &windowName, bool &done);
  std::vector<Pixel> renderPixels(int width, int height, const std::string &windowName, bool sfml, bool ppm = true);
  void writePPM(const std::string &filename, int width, int height,
                const std::vector<Pixel> &pixels);

public:
  Scene();
  ~Scene();

  void setCamera(const Camera &camera);
  void addPrimitive(std::shared_ptr<IPrimitive> primitive);
  void addLight(std::unique_ptr<ILight> light);

  const Camera &getCamera() const;
  const PrimitiveGroup &getPrimitives() const;
  const std::vector<std::unique_ptr<ILight>> &getLights() const;

  void render(bool sfml = false, const std::string &outputFile = "output.ppm");
};
