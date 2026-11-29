# Architecture

## Runtime flow

```text
UDP client
   |
   v
UDP transport -> parse command + arguments
   |
   v
CommandRegistry (shared-mutex protected)
   |
   +--> built-in handler
   |
   +--> plugin handler (registered through host API)
   |
   v
OK / ERR response -> UDP client
```

## Components

- **ServerRuntime:** owns the command registry, lifecycle flag, and log sink.
- **CommandRegistry:** validates command names and dispatches handlers. It copies a handler while holding a shared lock, then invokes it after releasing the lock.
- **PluginManager:** opens native libraries, resolves `ssa_plugin_init`, supplies a versioned host API, tracks plugin-owned commands, and unregisters those commands before unloading.
- **UdpServer:** owns the socket and translates datagrams into command dispatches.
- **Example plugin:** proves that third-party code can register a command without linking against internal C++ implementation details.

## ABI design

The plugin boundary uses a C ABI with fixed-width integers, plain structs, function pointers, explicit ABI version, and struct sizes. No `std::string`, `std::vector`, `std::function`, exceptions, or STL containers cross the boundary.

The ABI reduces compiler/runtime coupling but does not make arbitrary native plugins safe. A plugin executes in-process and can corrupt memory, terminate the host, or block it.

## Concurrency

The command registry supports concurrent dispatch and registration/unregistration through a shared mutex. The current UDP event loop is intentionally single-threaded. A production worker pool and bounded queue are future work, not claimed capabilities.

## Lifecycle

The application registers built-ins, loads plugins from the configured directory, runs the UDP loop, then unregisters plugin commands and unloads libraries on shutdown.
