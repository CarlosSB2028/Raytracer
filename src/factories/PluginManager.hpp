#ifndef PLUGIN_MANAGER_HPP
#define PLUGIN_MANAGER_HPP

#include <filesystem>
#include <map>
#include <memory>
#include <string>
#include <vector>
#include "../base/Libdl.hpp"

class PluginManager {
   public:
    static PluginManager &getInstance();

    void loadPlugins(const std::string &pluginDir = "./plugins");

    bool loadPlugin(const std::string &pluginPath);

    const std::vector<std::shared_ptr<Libdl>> &getPlugins() const;

   private:
    PluginManager() = default;
    PluginManager(const PluginManager &) = delete;
    PluginManager &operator=(const PluginManager &) = delete;

    std::vector<std::shared_ptr<Libdl>> _plugins;
};

#endif  // PLUGIN_MANAGER_HPP
