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
#include "GroupLights.hpp"
#include "GroupPrimitive.hpp"
#include "Scene.hpp"
#include "Parser.hpp"
#include "Sphere.hpp"
#include "Plane.hpp"
#include "Cylinder.hpp"
#include "ILight.hpp"
#include <memory>

class SceneBuilder
{
private:
    std::unique_ptr<Scene> _scene;

public:
    SceneBuilder();
    ~SceneBuilder();

    SceneBuilder& setCamera(const Camera& camera);
    SceneBuilder& addSphere(const Sphere& sphere);
    SceneBuilder& addPlane(const Plane& plane);
    SceneBuilder& addCylinder(const Cylinder& cylinder);
    SceneBuilder& addLight(std::unique_ptr<ILight> light);

    SceneBuilder& buildFromParser(const Parser& parser);

    std::unique_ptr<Scene> build();
};
