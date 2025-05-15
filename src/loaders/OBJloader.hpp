/*
** EPITECH PROJECT, 2025
** OBJloader.hpp
** File description:
** _
*/

#ifndef OBJ_LOADER_HPP
#define OBJ_LOADER_HPP

#include <memory>
#include <string>
#include "../primitives/Mesh.hpp"

class ObjLoader {
   public:
    static std::shared_ptr<Mesh> loadObjFile(
        const std::string &filepath, std::shared_ptr<IMaterial> material);
};

#endif  // OBJ_LOADER_HPP
