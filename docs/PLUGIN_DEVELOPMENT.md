# Plugin development

## Contract

A plugin is a native shared library exporting:

```cpp
extern "C" SSA_PLUGIN_EXPORT int SSA_PLUGIN_CALL
ssa_plugin_init(const ssa_host_api* host, ssa_plugin_descriptor* descriptor);
```

Use `include/ssa/plugin_api.h`. The host API provides:
- `log(host_context, message)`
- `register_command(host_context, command_name, handler, plugin_context)`

A command handler receives its opaque plugin context, argument string, output buffer, and buffer capacity. Return `0` for success and nonzero for failure. Always respect the output buffer capacity.

## Build the sample

The top-level CMake project builds `plugins/example` as a shared library automatically. The library is emitted to `build/plugins` (or the generator-specific equivalent).

## Add a command

1. Implement a function matching `ssa_command_fn`.
2. Export `ssa_plugin_init`.
3. Check `host->abi_version` and `host->struct_size`.
4. Fill in `ssa_plugin_descriptor`.
5. Register one or more command names through the host callback.
6. Return zero only when initialization succeeds.

## Unload rules

The host unregisters commands owned by a plugin before unloading its library. Do not retain host pointers after unload. Do not spawn background threads unless the plugin has a separately designed stop/join lifecycle; the current ABI does not yet expose one.
