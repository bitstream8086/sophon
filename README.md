# Sophon

Sophon is an on-demand personal learning and systems application. Its planned
interfaces are a TUI, an AIUI, and a Web UI, all backed by one shared C++ core.

This repository is an initial build foundation. It currently contains only the
CMake project, a version/help executable, and a smoke test. The application
features and interfaces have not been implemented yet.

## Requirements

- A C++20-capable compiler
- CMake 3.25 or newer
- A CMake-supported build tool (for example, Ninja or Make)

## Build

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
```

Run the executable:

```sh
./build/sophon --help
./build/sophon --version
```

See [docs/architecture.md](docs/architecture.md) for the agreed architectural
constraints and implementation sequence.
