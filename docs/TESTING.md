# Testing strategy

The current suite is dependency-free and runs through CTest.

## Unit tests

- Command name validation.
- Duplicate registration rejection.
- Dispatch success and unknown command handling.
- Command removal.
- Concurrent dispatch under multiple threads.
- Built-in commands and shutdown state.

## Integration tests

- Load the compiled example shared library.
- Verify plugin metadata.
- Dispatch a plugin-registered command.
- Unload the plugin and verify its command is no longer registered.

## Run

```bash
cmake -S . -B build -DSSA_BUILD_TESTS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

CI runs this suite on Windows and Ubuntu in Debug and Release configurations. This is not yet a network load test; benchmark and stress directories are reserved for that next stage.
