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
#include "Math.hpp"
#include "PrimitiveGroup.hpp"
#include "Sphere.hpp"
#include "Plane.hpp"
#include "Cylinder.hpp"
#include "LimitedCylinder.hpp"
#include "Cone.hpp"
#include "Color.hpp"
#include "AmbientLight.hpp"
#include "DirectionalLight.hpp"
#include <memory>

/*Une fois les formes crées, ajoutez les ici/ remplacez les fausses*/
struct Resolution { int width, height; };

class Parser {
public:
    Parser(const std::string& filepath);
    ~Parser() = default;
    void parse();

    const Camera& getCamera() const;
    const std::vector<std::shared_ptr<IPrimitive>>& getPrimitives() const;
    const std::vector<std::unique_ptr<ILight>>& getLights() const;

private:
    void parseCamera(const libconfig::Setting& cam);
    void parsePrimitives(const libconfig::Setting& primitives);
    void parseSpheres(const libconfig::Setting& sphList);
    void parsePlanes(const libconfig::Setting& planeList);
    void parseCylinders(const libconfig::Setting& cylList);
    void parseLimitedCylinders(const libconfig::Setting& cylList);
    void parseCones(const libconfig::Setting& coneList);
    void parseLights(const libconfig::Setting& light);
    void parseAmbientLight(const libconfig::Setting& ambient);
    void parseDirectionalLights(const libconfig::Setting& directionalList);
    void parsePointLights(const libconfig::Setting& pointList);

    libconfig::Config _cfg;
    std::string _filepath;

    Camera _camera;
    std::vector<std::shared_ptr<IPrimitive>> _primitives;
    std::vector<std::unique_ptr<ILight>> _lights;
};


#endif /* !PARSER_HPP_ */
