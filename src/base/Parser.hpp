/*
** EPITECH PROJECT, 2025
** RayTracerProject
** File description:
** Parser
*/

#ifndef PARSER_HPP_
#define PARSER_HPP_

#include <libconfig.h++>
#include <memory>
#include <string>
#include <vector>
#include "../../includes/Color.hpp"
#include "../Exceptions/RayTracerException.hpp"
#include "../factories/LightFactory.hpp"
#include "../factories/PluginManager.hpp"
#include "../factories/PrimitiveFactory.hpp"
#include "../lights/AmbientLight.hpp"
#include "../lights/DirectionalLight.hpp"
#include "../lights/PointLight.hpp"
#include "../materials/MirrorMaterial.hpp"
#include "../math/Math.hpp"
#include "../primitives/Cone.hpp"
#include "../primitives/Cylinder.hpp"
#include "../primitives/LimitedCylinder.hpp"
#include "../primitives/Plane.hpp"
#include "../primitives/PrimitiveGroup.hpp"
#include "../primitives/Sphere.hpp"
#include "./Camera.hpp"
#include "./FlatColorMaterial.hpp"

struct Resolution {
    int width, height;
};

class Parser {
   public:
    Parser(const std::string &filepath);
    ~Parser() = default;
    void parse();

    const Camera &getCamera() const;
    const std::vector<std::shared_ptr<IPrimitive>> &getPrimitives() const;
    const std::vector<std::unique_ptr<ILight>> &getLights() const;
    const std::string &getFilePath() const {
        return _filepath;
    }

   private:
    void parseCamera(const libconfig::Setting &cam);
    void parsePrimitives(const libconfig::Setting &primitives);
    void parseSpheres(const libconfig::Setting &sphList);
    void parsePlanes(const libconfig::Setting &planeList);
    void parseCylinders(const libconfig::Setting &cylList);
    void parseLimitedCylinders(const libconfig::Setting &cylList);
    void parseCones(const libconfig::Setting &coneList);
    void parseLights(const libconfig::Setting &light);
    void parseAmbientLight(const libconfig::Setting &ambient);
    void parseDirectionalLights(const libconfig::Setting &directionalList);
    void parsePointLights(const libconfig::Setting &pointList);

    libconfig::Config _cfg;
    std::string _filepath;

    Camera _camera;
    std::vector<std::shared_ptr<IPrimitive>> _primitives;
    std::vector<std::unique_ptr<ILight>> _lights;
};

#endif /* !PARSER_HPP_ */
