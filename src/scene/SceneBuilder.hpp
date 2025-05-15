// Copyright 2025 <Epitech>
/*
** EPITECH PROJECT, 2025
** B-OOP-400 Raytracer
** File description:
** Screen class
*/

#pragma once

#include <memory>
#include "../../includes/Interface/ILight.hpp"
#include "../base/Camera.hpp"
#include "../base/Parser.hpp"
#include "../base/Screen.hpp"
#include "../lights/GroupLights.hpp"
#include "../math/Math.hpp"
#include "../primitives/LimitedCylinder.hpp"
#include "../primitives/Plane.hpp"
#include "../primitives/PrimitiveGroup.hpp"
#include "../primitives/Sphere.hpp"
#include "./Scene.hpp"

class SceneBuilder {
   private:
    std::unique_ptr<Scene> _scene;

   public:
    SceneBuilder();
    ~SceneBuilder();

    SceneBuilder &setCamera(const Camera &camera);
    SceneBuilder &addPrimitive(std::shared_ptr<IPrimitive> primitive);
    SceneBuilder &addLight(std::unique_ptr<ILight> light);

    SceneBuilder &buildFromParser(const Parser &parser);

    std::unique_ptr<Scene> build();
};
