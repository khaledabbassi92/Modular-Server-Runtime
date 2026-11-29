# Build and deployment

## Build

```bash
cmake -S . -B build -DSSA_BUILD_TESTS=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
```

## Run locally

```bash
./build/ssa_server --bind 127.0.0.1 --port 8080 --plugin-dir ./build/plugins
```

Bind to loopback for development. The server accepts IPv4 addresses and UDP datagrams.

## Operational notes

- Keep plugin binaries in a directory writable only by trusted administrators.
- Pin compiler/toolchain versions for reproducible builds.
- Run tests before packaging.
- Do not run with elevated privileges.
- Do not expose the UDP listener to the public internet until authentication, authorization, rate limiting, and abuse controls exist.
