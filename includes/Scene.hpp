// Copyright 2025 <Epitech>
/*
** EPITECH PROJECT, 2025
** B-OOP-400 Raytracer
** File description:
** Screen class
*/

#pragma once

#include "Math.hpp"
#include "Screen.hpp"
#include "Camera.hpp"
#include "math.h"
#include "GroupLights.hpp"
#include "PrimitiveGroup.hpp"
#include "ILight.hpp"
#include "Sphere.hpp"
#include "Plane.hpp"
#include "LimitedCylinder.hpp"
#include <vector>
#include <memory>
#include <SFML/Graphics.hpp>

class Scene
{
private:
    Camera _camera;
    PrimitiveGroup _primitives;
    std::vector<std::unique_ptr<ILight>> _lights;

    void displaySFML(int width, int height);

public:
    Scene();
    ~Scene();

    void setCamera(const Camera& camera);
    void addPrimitive(std::shared_ptr<IPrimitive> primitive);
    void addLight(std::unique_ptr<ILight> light);

    const Camera& getCamera() const;
    const PrimitiveGroup& getPrimitives() const;
    const std::vector<std::unique_ptr<ILight>>& getLights() const;

    void render(bool sfml = false);
};
