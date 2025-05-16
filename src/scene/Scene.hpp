// Copyright 2025 <Epitech>
/*
** EPITECH PROJECT, 2025
** B-OOP-400 Raytracer
** File description:
** Screen class
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>
#include "../../includes/Interface/ILight.hpp"
#include "../base/Camera.hpp"
#include "../base/Screen.hpp"
#include "../lights/GroupLights.hpp"
#include "../math/Math.hpp"
#include "../primitives/Cylinder.hpp"
#include "../primitives/Plane.hpp"
#include "../primitives/PrimitiveGroup.hpp"
#include "../primitives/Sphere.hpp"

struct Pixel {
    sf::Uint8 r, g, b;
};

class Scene {
   private:
    Camera _camera;
    PrimitiveGroup _primitives;
    std::vector<std::unique_ptr<ILight>> _lights;
    std::string _configFilePath;
    std::filesystem::file_time_type _lastWriteTime;
    sf::Image _image;
    sf::Image _previewImage;
    bool _previewRenderDone;
    bool _renderDone;

    void displaySFML(int width, int height);
    void renderPixels(int width, int height, bool isPreview, int sample);
    void writePPM(const std::string &filename, int width, int height,
        const sf::Image &pixels);

   public:
    Scene();
    ~Scene();

    void setCamera(const Camera &camera);
    void addPrimitive(std::shared_ptr<IPrimitive> primitive);
    void addLight(std::unique_ptr<ILight> light);

    void setConfigFilePath(const std::string &path);
    bool checkConfigModified();
    void reloadConfig();
    // void updateSFMLImage(sf::Image &image, int width, int height,
    //     const sf::Image &pixels);

    const Camera &getCamera() const;
    const PrimitiveGroup &getPrimitives() const;
    const std::vector<std::unique_ptr<ILight>> &getLights() const;

    void render(
        bool sfml = false, const std::string &outputFile = "output.ppm");
};
