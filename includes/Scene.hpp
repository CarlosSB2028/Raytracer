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


