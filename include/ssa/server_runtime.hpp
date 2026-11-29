#pragma once
#include "ssa/command_registry.hpp"
#include <atomic>
#include <functional>
#include <string>
#include <string_view>

namespace ssa {
class ServerRuntime {
public:
    using LogSink = std::function<void(std::string_view)>;
    explicit ServerRuntime(LogSink sink = {});
    CommandRegistry& commands() noexcept { return commands_; }
    const CommandRegistry& commands() const noexcept { return commands_; }
    void log(std::string_view message) const;
    void request_stop() noexcept { running_.store(false); }
    bool running() const noexcept { return running_.load(); }
    void register_builtin_commands();
private:
    CommandRegistry commands_;
    LogSink log_sink_;
    std::atomic<bool> running_{true};
};
}
