#pragma once
#include <functional>
#include <shared_mutex>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace ssa {
struct CommandResult {
    bool success{true};
    std::string message;
};
using CommandHandler = std::function<CommandResult(std::string_view)>;

class CommandRegistry {
public:
    bool register_command(std::string name, CommandHandler handler);
    bool unregister_command(std::string_view name);
    CommandResult dispatch(std::string_view name, std::string_view arguments) const;
    std::vector<std::string> commands() const;
    static bool valid_name(std::string_view name);
private:
    mutable std::shared_mutex mutex_;
    std::unordered_map<std::string, CommandHandler> handlers_;
};
}
