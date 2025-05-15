/*
** EPITECH PROJECT, 2025
** RayTracerProject
** File description:
** SceneBuilder implementation
*/

#include "./SceneBuilder.hpp"
#include <iostream>
#include "../lights/AmbientLight.hpp"
#include "./Scene.hpp"

SceneBuilder::SceneBuilder() {
    _scene = std::make_unique<Scene>();
}

SceneBuilder::~SceneBuilder() {
}

SceneBuilder &SceneBuilder::setCamera(const Camera &camera) {
    _scene->setCamera(camera);
    return *this;
}

SceneBuilder &SceneBuilder::addPrimitive(
    std::shared_ptr<IPrimitive> primitive) {
    _scene->addPrimitive(primitive);
    return *this;
}

SceneBuilder &SceneBuilder::addLight(std::unique_ptr<ILight> light) {
    _scene->addLight(std::move(light));
    return *this;
}

SceneBuilder &SceneBuilder::buildFromParser(const Parser &parser) {
    _scene->setCamera(parser.getCamera());
    _scene->setConfigFilePath(parser.getFilePath());

    for (const auto &primitive : parser.getPrimitives()) {
        _scene->addPrimitive(primitive);
    }
    for (const auto &light : parser.getLights()) {
        _scene->addLight(light->clone());
    }
    return *this;
}

std::unique_ptr<Scene> SceneBuilder::build() {
    auto result = std::move(_scene);
    _scene = std::make_unique<Scene>();
    return result;
}
