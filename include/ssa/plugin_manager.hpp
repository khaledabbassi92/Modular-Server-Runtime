#pragma once
#include "ssa/plugin_api.h"
#include "ssa/server_runtime.hpp"
#include <memory>
#include <string>
#include <vector>

namespace ssa {
struct PluginInfo {
    std::string name;
    std::string path;
};
class PluginManager {
public:
    struct LoadedPlugin;
    explicit PluginManager(ServerRuntime& runtime);
    ~PluginManager();
    PluginManager(const PluginManager&) = delete;
    PluginManager& operator=(const PluginManager&) = delete;
    bool load(const std::string& path);
    void unload_all() noexcept;
    std::vector<PluginInfo> loaded() const;
private:
    ServerRuntime& runtime_;
    std::vector<std::unique_ptr<LoadedPlugin>> plugins_;
};
}
