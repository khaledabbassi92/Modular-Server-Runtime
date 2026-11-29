# Scalable Server Architecture

A modular C++20 server runtime with a command dispatcher, a versioned C plugin ABI, dynamic plugin loading, a UDP request/response transport, automated tests, and cross-platform CI.

> **Project status:** engineering prototype / portfolio project. It is not yet a hardened production server. See [SECURITY.md](docs/SECURITY.md) for current boundaries.

## What it does

This is a clean v2 refactor of the uploaded prototype. It keeps the original UDP request/response model and dynamic native-plugin concept, but replaces global state and the C++-STL-based DLL interface with owned runtime components and a versioned C ABI. The old ImGui frontend and machine-specific build script were not carried forward: the uploaded GUI depended on external, locally installed ImGui/GLFW/GLEW paths that were not part of the repository. Runtime logs now go to the console. See [MIGRATION.md](docs/MIGRATION.md).

- Runs a UDP server (default `127.0.0.1:8080`).
- Dispatches incoming text commands through a thread-safe registry.
- Loads native plugins (`.dll` on Windows, `.so` on Linux, `.dylib` on macOS).
- Exposes a versioned C ABI to plugins rather than sharing C++ STL objects across DLL boundaries.
- Removes commands registered by a plugin when plugins are unloaded.
- Provides built-in `ping`, `echo`, `help`, and `shutdown` commands.

## Quick start

Requirements: CMake 3.20+, C++20 compiler, and (optionally) Ninja.

```bash
cmake -S . -B build -DSSA_BUILD_TESTS=ON
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Run the server:

```bash
./build/ssa_server --bind 127.0.0.1 --port 8080 --plugin-dir ./build/plugins
```

On Windows, the executable is usually `build/Release/ssa_server.exe` with a Visual Studio generator, or `build/ssa_server.exe` with Ninja.

Send a UDP request (Linux/macOS):

```bash
printf 'ping' | nc -u -w1 127.0.0.1 8080
printf 'greet Ada' | nc -u -w1 127.0.0.1 8080
```

PowerShell example:

```powershell
$client = [System.Net.Sockets.UdpClient]::new()
$client.Connect("127.0.0.1", 8080)
$data = [Text.Encoding]::UTF8.GetBytes("ping")
[void]$client.Send($data, $data.Length)
$remote = [System.Net.IPEndPoint]::new([System.Net.IPAddress]::Any, 0)
[Text.Encoding]::UTF8.GetString($client.Receive([ref]$remote))
$client.Dispose()
```

## Repository layout

```text
include/ssa/       Public C++ headers and plugin ABI
src/core/          Runtime and command registry
src/networking/    UDP transport
src/plugins/       Dynamic library lifecycle
src/app/           Executable entry point
plugins/example/   Example independently-built plugin
tests/             Unit and integration tests
benchmarks/        Reserved for repeatable performance workloads
docs/              Architecture, plugin, security and operations guides
.github/workflows/ CI and release packaging
```

## Protocol

One UDP datagram contains one command. The first whitespace-delimited token is the command name; the remaining text is passed as its argument string. Replies are `OK <message>` or `ERR <message>`.

Built-ins:
- `ping` → `OK pong`
- `echo hello` → `OK hello`
- `help` → command list
- `shutdown` → requests a graceful stop

## Plugin development

See [PLUGIN_DEVELOPMENT.md](docs/PLUGIN_DEVELOPMENT.md). The sample plugin registers `greet`, which responds with a greeting.

## Engineering quality

- CMake build with Debug and Release presets.
- Unit tests for command registration, dispatch, invalid names, unregistering, built-ins, and concurrent dispatch.
- Integration test loads the compiled example plugin and verifies unload behavior.
- GitHub Actions builds and tests Windows and Linux in Debug and Release.
- Release workflow packages platform artifacts on version tags.

## Roadmap

1. Add bounded worker pool and request queue.
2. Add TCP transport and protocol framing.
3. Add process-isolated plugin workers for crash/security boundaries.
4. Add authentication, authorization, rate limits, and audit events.
5. Add structured logging, metrics, tracing, and load-test reports.
6. Add fuzzing, sanitizers, and coverage reporting.
7. Add plugin manifests, dependency resolution, and signed plugin packages.

## License

MIT. See [LICENSE](LICENSE).
