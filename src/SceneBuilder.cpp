/*
** EPITECH PROJECT, 2025
** RayTracerProject
** File description:
** SceneBuilder implementation
*/

#include "../includes/SceneBuilder.hpp"
#include "../includes/Scene.hpp"
#include "../includes/AmbientLight.hpp"
#include <iostream>

SceneBuilder::SceneBuilder()
{
    _scene = std::make_unique<Scene>();
}

SceneBuilder::~SceneBuilder()
{
}

SceneBuilder& SceneBuilder::setCamera(const Camera& camera)
{
    _scene->setCamera(camera);
    return *this;
}

SceneBuilder& SceneBuilder::addSphere(const Sphere& sphere)
{
    _scene->addSphere(sphere);
    return *this;
}

SceneBuilder& SceneBuilder::addPlane(const Plane& plane)
{
    _scene->addPlane(plane);
    return *this;
}

SceneBuilder& SceneBuilder::addCylinder(const Cylinder& cylinder)
{
    _scene->addCylinder(cylinder);
    return *this;
}

SceneBuilder& SceneBuilder::addLight(std::unique_ptr<ILight> light)
{
    _scene->addLight(std::move(light));
    return *this;
}

SceneBuilder& SceneBuilder::buildFromParser(const Parser& parser)
{
    _scene->setCamera(parser.getCamera());

    for (const auto& sphere : parser.getSpheres()) {
        _scene->addSphere(sphere);
    }
    for (const auto& plane : parser.getPlanes()) {
        _scene->addPlane(plane);
    }
    for (const auto& cylinder : parser.getCylinders()) {
        _scene->addCylinder(cylinder);
    }
    for (const auto& light : parser.getLights()) {
        _scene->addLight(light->clone());
    }
    return *this;
}

std::unique_ptr<Scene> SceneBuilder::build()
{
    auto result = std::move(_scene);
    _scene = std::make_unique<Scene>();
    return result;
}
