#include "test_support.hpp"
#include "ssa/plugin_manager.hpp"
#include <cstdlib>
#ifndef SSA_TEST_PLUGIN_PATH
#define SSA_TEST_PLUGIN_PATH ""
#endif
using namespace ssa;
TEST(load_example_plugin_and_dispatch_its_command) {
    ServerRuntime runtime;
    PluginManager manager(runtime);
    const std::string path = SSA_TEST_PLUGIN_PATH;
    REQUIRE(!path.empty());
    REQUIRE(manager.load(path));
    REQUIRE(manager.loaded().size() == 1);
    REQUIRE(manager.loaded()[0].name == "example-greeter");
    auto result = runtime.commands().dispatch("greet", "Ada");
    REQUIRE(result.success);
    REQUIRE(result.message.find("Ada") != std::string::npos);
    manager.unload_all();
    REQUIRE(!runtime.commands().dispatch("greet", "Ada").success);
}
