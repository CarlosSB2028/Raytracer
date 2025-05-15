/*
** EPITECH PROJECT, 2025
** PluginManager.cpp
** File description:
** _
*/

#include "./PluginManager.hpp"
#include <dlfcn.h>
#include <iostream>
#include "../Exceptions/RayTracerException.hpp"

PluginManager &PluginManager::getInstance() {
    static PluginManager instance;
    return instance;
}

void PluginManager::loadPlugins(const std::string &pluginDir) {
    try {
        for (const auto &entry :
            std::filesystem::directory_iterator(pluginDir)) {
            if (entry.path().extension() == ".so") {
                loadPlugin(entry.path().string());
            }
        }
    } catch (const std::filesystem::filesystem_error &e) {
        std::cerr << "Error accessing plugin directory: " << e.what()
                  << std::endl;
    }
}

bool PluginManager::loadPlugin(const std::string &pluginPath) {
    try {
        auto plugin = std::make_shared<Libdl>(pluginPath, RTLD_LAZY);

        if (plugin->getHandle() == nullptr) {
            throw PluginException("Failed to load plugin: " + pluginPath);
        }

        using RegisterFuncType = void (*)();
        RegisterFuncType registerFunc = reinterpret_cast<RegisterFuncType>(
            plugin->libdlsym("registerPlugin"));

        if (registerFunc) {
            registerFunc();
            std::cout << "Registered plugin: " << pluginPath << std::endl;
            _plugins.push_back(plugin);
            return true;
        } else {
            throw PluginException(
                "Plugin doesn't have a registerPlugin function: " + pluginPath);
        }
    } catch (const PluginException &e) {
        std::cerr << e.getFormattedMessage() << std::endl;
        return false;
    } catch (const std::exception &e) {
        std::cerr << "Error loading plugin " << pluginPath << ": " << e.what()
                  << std::endl;
        return false;
    }
}

const std::vector<std::shared_ptr<Libdl>> &PluginManager::getPlugins() const {
    return _plugins;
}
