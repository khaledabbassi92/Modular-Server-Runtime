#include "ssa/server_runtime.hpp"
#include <sstream>

namespace ssa {
ServerRuntime::ServerRuntime(LogSink sink) : log_sink_(std::move(sink)) {}
void ServerRuntime::log(std::string_view message) const {
    if (log_sink_) log_sink_(message);
}
void ServerRuntime::register_builtin_commands() {
    commands_.register_command("ping", [](std::string_view) { return CommandResult{true, "pong"}; });
    commands_.register_command("help", [this](std::string_view) {
        std::ostringstream out;
        out << "commands:";
        for (const auto& name : commands_.commands()) out << ' ' << name;
        return CommandResult{true, out.str()};
    });
    commands_.register_command("shutdown", [this](std::string_view) {
        request_stop();
        return CommandResult{true, "shutdown requested"};
    });
    commands_.register_command("echo", [](std::string_view args) {
        return CommandResult{true, std::string(args)};
    });
}
}
