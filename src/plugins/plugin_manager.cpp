#include "ssa/plugin_manager.hpp"
#include <algorithm>
#include <cstring>
#include <filesystem>
#include <iostream>
#include <unordered_set>
#ifdef _WIN32
  #define NOMINMAX
  #include <windows.h>
#else
  #include <dlfcn.h>
#endif

namespace ssa {
struct PluginManager::LoadedPlugin {
    std::string name;
    std::string path;
#ifdef _WIN32
    HMODULE handle{};
#else
    void* handle{};
#endif
    std::vector<std::string> commands;
};
namespace {
struct RegistrationContext {
    ServerRuntime* runtime{};
    std::vector<std::string>* names{};
};
void SSA_PLUGIN_CALL host_log(void* context, const char* message) {
    auto* registration = static_cast<RegistrationContext*>(context);
    if (registration && registration->runtime && message) registration->runtime->log(message);
}
int SSA_PLUGIN_CALL host_register(void* context, const char* name, ssa_command_fn handler, void* plugin_context) {
    auto* registration = static_cast<RegistrationContext*>(context);
    if (!registration || !registration->runtime || !name || !handler) return 0;
    std::string command_name(name);
    const bool added = registration->runtime->commands().register_command(
        command_name, [handler, plugin_context](std::string_view args) {
            std::string input(args);
            char output[2048]{};
            const int status = handler(plugin_context, input.c_str(), output, sizeof(output));
            return CommandResult{status == 0, output};
        });
    if (added) registration->names->push_back(std::move(command_name));
    return added ? 1 : 0;
}
void close_library(PluginManager::LoadedPlugin& plugin) {
#ifdef _WIN32
    if (plugin.handle) FreeLibrary(plugin.handle);
#else
    if (plugin.handle) dlclose(plugin.handle);
#endif
    plugin.handle = {};
}
}
PluginManager::PluginManager(ServerRuntime& runtime) : runtime_(runtime) {}
PluginManager::~PluginManager() { unload_all(); }
bool PluginManager::load(const std::string& path) {
    auto plugin = std::make_unique<LoadedPlugin>();
    plugin->path = path;
#ifdef _WIN32
    plugin->handle = LoadLibraryA(path.c_str());
    auto symbol = plugin->handle ? reinterpret_cast<ssa_plugin_init_fn>(
        GetProcAddress(plugin->handle, "ssa_plugin_init")) : nullptr;
#else
    plugin->handle = dlopen(path.c_str(), RTLD_NOW | RTLD_LOCAL);
    auto symbol = plugin->handle ? reinterpret_cast<ssa_plugin_init_fn>(
        dlsym(plugin->handle, "ssa_plugin_init")) : nullptr;
#endif
    if (!plugin->handle || !symbol) {
        runtime_.log("plugin load failed: library or ssa_plugin_init symbol unavailable");
        close_library(*plugin);
        return false;
    }
    RegistrationContext registration{&runtime_, &plugin->commands};
    ssa_host_api host{SSA_PLUGIN_ABI_VERSION, sizeof(ssa_host_api), &registration,
                      host_log, host_register};
    ssa_plugin_descriptor descriptor{};
    descriptor.abi_version = SSA_PLUGIN_ABI_VERSION;
    descriptor.struct_size = sizeof(descriptor);
    if (symbol(&host, &descriptor) != 0 || descriptor.abi_version != SSA_PLUGIN_ABI_VERSION) {
        for (const auto& name : plugin->commands) runtime_.commands().unregister_command(name);
        close_library(*plugin);
        runtime_.log("plugin initialization failed or ABI mismatch");
        return false;
    }
    plugin->name = descriptor.name[0] ? descriptor.name : std::filesystem::path(path).stem().string();
    if (std::any_of(plugins_.begin(), plugins_.end(), [&](const auto& p) { return p->name == plugin->name; })) {
        for (const auto& name : plugin->commands) runtime_.commands().unregister_command(name);
        close_library(*plugin);
        runtime_.log("plugin name already loaded");
        return false;
    }
    runtime_.log(std::string("plugin loaded: ") + plugin->name);
    plugins_.push_back(std::move(plugin));
    return true;
}
void PluginManager::unload_all() noexcept {
    for (auto it = plugins_.rbegin(); it != plugins_.rend(); ++it) {
        for (const auto& name : (*it)->commands) runtime_.commands().unregister_command(name);
        close_library(**it);
        runtime_.log(std::string("plugin unloaded: ") + (*it)->name);
    }
    plugins_.clear();
}
std::vector<PluginInfo> PluginManager::loaded() const {
    std::vector<PluginInfo> result;
    for (const auto& p : plugins_) result.push_back({p->name, p->path});
    return result;
}
}
