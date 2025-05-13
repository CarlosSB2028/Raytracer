#include "../../includes/AmbientLight.hpp"
#include "../plugin/LightFactory.hpp"
#include <iostream>

std::unique_ptr<ILight> createAmbientLight(const libconfig::Setting &setting) {
  try {
    auto light = std::make_unique<AmbientLight>();

    if (setting.exists("intensity")) {
      double intensity = setting["intensity"];
      light->setIntensity(static_cast<float>(intensity));
    } else {
      light->setIntensity(0.0f);
    }

    if (setting.exists("color")) {
      const libconfig::Setting &col = setting["color"];
      int r, g, b;
      if (col.lookupValue("r", r) && col.lookupValue("g", g) &&
          col.lookupValue("b", b)) {
        light->setColor(static_cast<float>(r), static_cast<float>(g),
                        static_cast<float>(b));
      } else {
        std::cerr << "Error: Could not read color values" << std::endl;
        light->setColor(255.0f, 255.0f, 255.0f);
      }
    } else {
      light->setColor(255.0f, 255.0f, 255.0f);
    }

    return light;
  } catch (const libconfig::SettingNotFoundException &e) {
    std::cerr << "Missing setting in ambient light config: " << e.getPath()
              << std::endl;
    throw;
  } catch (const libconfig::SettingTypeException &e) {
    std::cerr << "Type error in ambient light config: " << e.getPath()
              << std::endl;
    auto defaultLight = std::make_unique<AmbientLight>();
    defaultLight->setIntensity(0.5f);
    defaultLight->setColor(255.0f, 255.0f, 255.0f);
    std::cerr << "Using default ambient light instead" << std::endl;
    return defaultLight;
  } catch (const std::exception &e) {
    std::cerr << "Error creating ambient light: " << e.what() << std::endl;
    throw;
  }
}

extern "C" void registerPlugin() {
  LightFactory::getInstance().registerType("ambient", createAmbientLight);
}

extern "C" const char *getPluginInfo() { return "Ambient Light Plugin v1.0"; }
