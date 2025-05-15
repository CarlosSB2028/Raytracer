/*
** EPITECH PROJECT, 2025
** OBJloader.cpp
** File description:
** _
*/

#include "./OBJloader.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>
#include "../Exceptions/RayTracerException.hpp"
#include "../base/FlatColorMaterial.hpp"

bool isValidTriangle(
    const Math::Point3D &v0, const Math::Point3D &v1, const Math::Point3D &v2) {
    // Check if any vertices are the same
    if ((v0.x == v1.x && v0.y == v1.y && v0.z == v1.z) ||
        (v0.x == v2.x && v0.y == v2.y && v0.z == v2.z) ||
        (v1.x == v2.x && v1.y == v2.y && v1.z == v2.z)) {
        return false;
    }

    // Check if the triangle has area (not collinear)
    Math::Vector3D edge1 = v1 - v0;
    Math::Vector3D edge2 = v2 - v0;
    Math::Vector3D cross = edge1.cross(edge2);

    return cross.length_squared() > 1e-10;
}

std::shared_ptr<Mesh> ObjLoader::loadObjFile(
    const std::string &filepath, std::shared_ptr<IMaterial> material) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        throw FileException("Could not open OBJ file: " + filepath);
    }

    auto mesh = std::make_shared<Mesh>(material);

    std::vector<Math::Point3D> vertices;
    std::string line;

    vertices.push_back(Math::Point3D(0, 0, 0));

    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string token;

        iss >> token;

        if (token == "v") {
            double x, y, z;
            iss >> x >> y >> z;
            vertices.push_back(Math::Point3D(x, y, z));
        } else if (token == "f") {
            std::string corner1, corner2, corner3;
            iss >> corner1 >> corner2 >> corner3;

            int v1, v2, v3;

            if (corner1.find('/') != std::string::npos) {
                v1 = std::stoi(corner1.substr(0, corner1.find('/')));
                v2 = std::stoi(corner2.substr(0, corner2.find('/')));
                v3 = std::stoi(corner3.substr(0, corner3.find('/')));
            } else {
                v1 = std::stoi(corner1);
                v2 = std::stoi(corner2);
                v3 = std::stoi(corner3);
            }

            if (isValidTriangle(vertices[v1], vertices[v2], vertices[v3])) {
                mesh->addTriangle(vertices[v1], vertices[v2], vertices[v3]);
            } else {
                std::cout << "Skipping degenerate triangle: " << v1 << " " << v2
                          << " " << v3 << std::endl;
            }
        }
        // Ignore other OBJ elements
    }

    std::cout << "Loaded OBJ with " << vertices.size() - 1 << " vertices"
              << std::endl;

    file.close();
    return mesh;
}
