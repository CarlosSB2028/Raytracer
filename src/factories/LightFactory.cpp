/*
** EPITECH PROJECT, 2025
** LightFactory.cpp
** File description:
** _
*/

#include "./LightFactory.hpp"
#include <iostream>

LightFactory &LightFactory::getInstance() {
  static LightFactory instance;
  return instance;
}

void LightFactory::registerType(const std::string &type,
                                CreateFunc createFunc) {
  if (_factories.find(type) != _factories.end()) {
    std::cerr << "Warning: Light type '" << type
              << "' already registered, overwriting" << std::endl;
  }
  _factories[type] = createFunc;
  std::cout << "Registered light type: " << type << std::endl;
}

std::unique_ptr<ILight>
LightFactory::createLight(const std::string &type,
                          const libconfig::Setting &setting) const {
  auto it = _factories.find(type);
  if (it == _factories.end()) {
    std::cerr << "Error: Unknown light type '" << type << "'" << std::endl;
    return nullptr;
  }

  try {
    return it->second(setting);
  } catch (const std::exception &e) {
    std::cerr << "Error creating light of type '" << type << "': " << e.what()
              << std::endl;
    return nullptr;
  }
}

bool LightFactory::isTypeRegistered(const std::string &type) const {
  return _factories.find(type) != _factories.end();
}

std::vector<std::string> LightFactory::getRegisteredTypes() const {
  std::vector<std::string> types;
  for (const auto &pair : _factories) {
    types.push_back(pair.first);
  }
  return types;
}
