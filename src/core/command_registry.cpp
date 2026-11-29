#include "ssa/command_registry.hpp"
#include <mutex>
#include <cctype>

namespace ssa {
bool CommandRegistry::valid_name(std::string_view name) {
    if (name.empty() || name.size() > 64) return false;
    for (unsigned char c : name) {
        if (!(std::isalnum(c) || c == '_' || c == '-' || c == '/' || c == '.')) return false;
    }
    return true;
}
bool CommandRegistry::register_command(std::string name, CommandHandler handler) {
    if (!valid_name(name) || !handler) return false;
    std::unique_lock lock(mutex_);
    return handlers_.emplace(std::move(name), std::move(handler)).second;
}
bool CommandRegistry::unregister_command(std::string_view name) {
    std::unique_lock lock(mutex_);
    return handlers_.erase(std::string(name)) != 0;
}
CommandResult CommandRegistry::dispatch(std::string_view name, std::string_view arguments) const {
    CommandHandler handler;
    {
        std::shared_lock lock(mutex_);
        auto it = handlers_.find(std::string(name));
        if (it == handlers_.end()) return {false, "unknown command"};
        handler = it->second;
    }
    try { return handler(arguments); }
    catch (const std::exception& e) { return {false, std::string("handler error: ") + e.what()}; }
    catch (...) { return {false, "handler error: unknown exception"}; }
}
std::vector<std::string> CommandRegistry::commands() const {
    std::shared_lock lock(mutex_);
    std::vector<std::string> result;
    result.reserve(handlers_.size());
    for (const auto& [name, _] : handlers_) result.push_back(name);
    return result;
}
}
