#include "test_support.hpp"
#include "ssa/server_runtime.hpp"
using namespace ssa;
TEST(builtins_are_registered) {
    ServerRuntime runtime;
    runtime.register_builtin_commands();
    REQUIRE(runtime.commands().dispatch("ping", "").message == "pong");
    REQUIRE(runtime.commands().dispatch("echo", "hello there").message == "hello there");
    REQUIRE(runtime.commands().dispatch("help", "").message.find("ping") != std::string::npos);
}
TEST(shutdown_command_stops_runtime) {
    ServerRuntime runtime;
    runtime.register_builtin_commands();
    REQUIRE(runtime.running());
    REQUIRE(runtime.commands().dispatch("shutdown", "").success);
    REQUIRE(!runtime.running());
}
