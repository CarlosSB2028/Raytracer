// Copyright 2025 <Epitech>
/*
** EPITECH PROJECT, 2025
** B-OOP-400 Raytracer
** File description:
** Screen class
*/

#pragma once

#include "math.hpp"
#include "screen.hpp"
#include "camera.hpp"
#include "math.h"
#include "groupLights.hpp"
#include "groupPrimitive.hpp"


class scene
{
private:
    Camera camera;
    Rectangle3D screen;
    groupPrimitive primitives;
    groupLights lights;
public:
    scene();
    ~scene();
};


