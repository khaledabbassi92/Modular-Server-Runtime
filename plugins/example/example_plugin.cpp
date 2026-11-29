#define SSA_PLUGIN_EXPORTS
#include "ssa/plugin_api.h"
#include <cstdio>
#include <cstring>

namespace {
int SSA_PLUGIN_CALL greet(void*, const char* arguments, char* output, uint32_t capacity) {
    if (!output || capacity == 0) return 1;
    const char* name = (arguments && arguments[0]) ? arguments : "developer";
    std::snprintf(output, capacity, "hello, %s (from example plugin)", name);
    return 0;
}
}
extern "C" SSA_PLUGIN_EXPORT int SSA_PLUGIN_CALL
ssa_plugin_init(const ssa_host_api* host, ssa_plugin_descriptor* descriptor) {
    if (!host || !descriptor || host->abi_version != SSA_PLUGIN_ABI_VERSION ||
        host->struct_size < sizeof(ssa_host_api) || !host->register_command) return 1;
    descriptor->abi_version = SSA_PLUGIN_ABI_VERSION;
    descriptor->struct_size = sizeof(ssa_plugin_descriptor);
    std::strncpy(descriptor->name, "example-greeter", sizeof(descriptor->name) - 1);
    if (!host->register_command(host->host_context, "greet", greet, nullptr)) return 2;
    if (host->log) host->log(host->host_context, "example-greeter initialized");
    return 0;
}
