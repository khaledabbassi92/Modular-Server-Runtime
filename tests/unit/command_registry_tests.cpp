#include "test_support.hpp"
#include "ssa/command_registry.hpp"
#include <atomic>
#include <thread>
#include <vector>
using namespace ssa;
TEST(register_and_dispatch_command) {
    CommandRegistry registry;
    REQUIRE(registry.register_command("hello", [](std::string_view a) { return CommandResult{true, "hi " + std::string(a)}; }));
    auto result = registry.dispatch("hello", "world");
    REQUIRE(result.success);
    REQUIRE(result.message == "hi world");
}
TEST(reject_invalid_and_duplicate_commands) {
    CommandRegistry registry;
    REQUIRE(!registry.register_command("", [](auto) { return CommandResult{}; }));
    REQUIRE(!registry.register_command("bad name", [](auto) { return CommandResult{}; }));
    REQUIRE(registry.register_command("ping", [](auto) { return CommandResult{}; }));
    REQUIRE(!registry.register_command("ping", [](auto) { return CommandResult{}; }));
}
TEST(unknown_command_returns_error) {
    CommandRegistry registry;
    REQUIRE(!registry.dispatch("missing", "").success);
}
TEST(unregister_command) {
    CommandRegistry registry;
    registry.register_command("x", [](auto) { return CommandResult{}; });
    REQUIRE(registry.unregister_command("x"));
    REQUIRE(!registry.unregister_command("x"));
}
TEST(concurrent_dispatch_is_safe) {
    CommandRegistry registry;
    std::atomic<int> count{0};
    registry.register_command("increment", [&count](auto) { ++count; return CommandResult{}; });
    std::vector<std::thread> threads;
    for (int i = 0; i < 8; ++i)
        threads.emplace_back([&] { for (int j = 0; j < 500; ++j) registry.dispatch("increment", ""); });
    for (auto& t : threads) t.join();
    REQUIRE(count == 4000);
}
