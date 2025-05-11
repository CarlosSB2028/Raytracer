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
#include "GroupPrimitive.hpp"
#include "ILight.hpp"
#include "Sphere.hpp"
#include "Plane.hpp"
#include "Cylinder.hpp"
#include <vector>
#include <memory>
#include <SFML/Graphics.hpp>

class Scene
{
private:
    Camera _camera;
    std::vector<Sphere> _spheres;
    std::vector<Plane> _planes;
    std::vector<Cylinder> _cylinders;
    std::vector<std::unique_ptr<ILight>> _lights;

    void displaySFML(int width, int height);

public:
    Scene();
    ~Scene();

    void setCamera(const Camera& camera);
    void addSphere(const Sphere& sphere);
    void addPlane(const Plane& plane);
    void addCylinder(const Cylinder& cylinder);
    void addLight(std::unique_ptr<ILight> light);

    const Camera& getCamera() const;
    const std::vector<Sphere>& getSpheres() const;
    const std::vector<Plane>& getPlanes() const;
    const std::vector<Cylinder>& getCylinders() const;
    const std::vector<std::unique_ptr<ILight>>& getLights() const;

    void render(bool sfml = false);
};
