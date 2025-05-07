/*
** EPITECH PROJECT, 2025
** RayTracerProject
** File description:
** Parser
*/

#ifndef PARSER_HPP_
#define PARSER_HPP_

#include <libconfig.h++>
#include <string>
#include <vector>
#include "Camera.hpp"
#include "math.hpp"

/*Une fois les formes crées, ajoutez les ici/ remplacez les fausses*/
struct Resolution { int width, height; };
struct Color { int r, g, b; };

//FAUX
struct Sphere {
    Math::Vector3D position;
    int radius;
    Color color;
};

//FAUX
struct Plane {
    std::string axis;
    int position;
    Color color;
};

//FAUX
struct LightConfig {
    float ambient;
    float diffuse;
    std::vector<Math::Point3D> pointLights;
    std::vector<Math::Vector3D> directionalLights;
};

class Parser {
public:
    Parser(const std::string& filepath);
    ~Parser() = default;
    void parse();

    const Camera& getCamera() const;
    const std::vector<Sphere>& getSpheres() const;
    const std::vector<Plane>& getPlanes() const;
    const LightConfig& getLights() const;

private:
    libconfig::Config _cfg;
    std::string _filepath;

    Camera _camera;
    std::vector<Sphere> _spheres;
    std::vector<Plane> _planes;
    LightConfig _lights;
};


#endif /* !PARSER_HPP_ */
