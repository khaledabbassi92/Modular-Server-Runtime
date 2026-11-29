# Quick start

```bash
cmake -S . -B build -DSSA_BUILD_TESTS=ON
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
./build/ssa_server --bind 127.0.0.1 --port 8080 --plugin-dir ./build/plugins
```

Send a UDP datagram containing `ping`, `echo your text`, `help`, or `greet YourName` to the server.
