# Migration from the original prototype

## Preserved concepts

- UDP datagram-based client/server communication.
- Text command dispatch.
- Runtime loading of native shared-library plugins.
- Plugin-provided commands.
- Server logging and a shutdown command.

## Reworked

- Replaced process-wide globals with `ServerRuntime`, `CommandRegistry`, `PluginManager`, and `UdpServer` ownership.
- Replaced `std::string`, `std::vector`, `std::function`, and STL containers crossing the DLL boundary with a versioned C ABI (`include/ssa/plugin_api.h`).
- Replaced hard-coded Windows-only Winsock loading with Windows/Linux socket and dynamic-library implementations.
- Replaced absolute local paths in `build.json` and the custom Python compiler script with CMake.
- Added test targets and GitHub Actions CI.

## Intentionally not carried forward

The ImGui/GLFW/OpenGL administration window was not included in this refactor because its dependencies were not vendored and the original build file referenced absolute paths on the original author's computer. The server logs to stdout for now. A GUI can later be implemented as a separate client of a stable management API rather than being coupled to server internals.

The original GUI command queue and placeholder command handlers were not production-ready interfaces. The v2 protocol uses one command per UDP datagram: `ping`, `echo text`, `help`, `shutdown`, and plugin commands such as `greet Ada`.

## Binary artifacts

The uploaded `.exe` and `.dll` files were excluded. Build artifacts should be produced by CMake/CI for the target platform, not committed as source.
