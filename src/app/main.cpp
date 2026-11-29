#include "ssa/plugin_manager.hpp"
#include "ssa/udp_server.hpp"
#include <cstdlib>
#include <iostream>
#include <filesystem>
#include <string>

int main(int argc, char** argv) {
    std::string bind_address = "127.0.0.1";
    unsigned long port = 8080;
    std::string plugin_directory = "plugins";
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--bind" && i + 1 < argc) bind_address = argv[++i];
        else if (arg == "--port" && i + 1 < argc) port = std::stoul(argv[++i]);
        else if (arg == "--plugin-dir" && i + 1 < argc) plugin_directory = argv[++i];
        else if (arg == "--help") {
            std::cout << "Usage: ssa_server [--bind IPv4] [--port PORT] [--plugin-dir DIR]\\n";
            return 0;
        }
    }
    if (port > 65535) {
        std::cerr << "Invalid port\\n";
        return 2;
    }
    ssa::ServerRuntime runtime([](std::string_view line) { std::cout << "[ssa] " << line << '\n'; });
    runtime.register_builtin_commands();
    ssa::PluginManager plugins(runtime);
    // The example plugin is loaded explicitly by path or from the plugin directory.
    try {
        for (const auto& entry : std::filesystem::directory_iterator(plugin_directory)) {
            if (entry.is_regular_file()) {
                const auto ext = entry.path().extension().string();
#ifdef _WIN32
                if (ext == ".dll")
#else
                if (ext == ".so" || ext == ".dylib")
#endif
                    plugins.load(entry.path().string());
            }
        }
    } catch (const std::filesystem::filesystem_error&) {
        runtime.log("plugin directory unavailable; starting without external plugins");
    }
    ssa::UdpServer server(runtime, bind_address, static_cast<std::uint16_t>(port));
    if (!server.run()) {
        std::cerr << "Server failed to start or stopped after a socket error\\n";
        return 1;
    }
    plugins.unload_all();
    return 0;
}
