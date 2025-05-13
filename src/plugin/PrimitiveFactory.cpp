/*
** EPITECH PROJECT, 2025
** PrimitiveFactory.cpp
** File description:
** _
*/

#include "./PrimitiveFactory.hpp"
#include <iostream>

PrimitiveFactory &PrimitiveFactory::getInstance() {
  static PrimitiveFactory instance;
  return instance;
}

void PrimitiveFactory::registerType(const std::string &type,
                                    CreateFunc createFunc) {
  if (_factories.find(type) != _factories.end()) {
    std::cerr << "Warning: Primitive type '" << type
              << "' already registered, overwriting" << std::endl;
  }
  _factories[type] = createFunc;
  std::cout << "Registered primitive type: " << type << std::endl;
}

std::shared_ptr<IPrimitive>
PrimitiveFactory::createPrimitive(const std::string &type,
                                  const libconfig::Setting &setting) const {
  auto it = _factories.find(type);
  if (it == _factories.end()) {
    std::cerr << "Error: Unknown primitive type '" << type << "'" << std::endl;
    return nullptr;
  }

  try {
    return it->second(setting);
  } catch (const std::exception &e) {
    std::cerr << "Error creating primitive of type '" << type
              << "': " << e.what() << std::endl;
    return nullptr;
  }
}

bool PrimitiveFactory::isTypeRegistered(const std::string &type) const {
  return _factories.find(type) != _factories.end();
}

std::vector<std::string> PrimitiveFactory::getRegisteredTypes() const {
  std::vector<std::string> types;
  for (const auto &pair : _factories) {
    types.push_back(pair.first);
  }
  return types;
}
