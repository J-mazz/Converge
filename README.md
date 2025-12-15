# Converge

Converge is a cross-platform project with a shared C++ core and mobile app scaffolding.

## Repo layout

- `converge-core/`: portable C++20 core library (CMake) with unit tests
- `android/`: Android app layer
- `ios/`: iOS app layer
- `core/`: additional shared components/scaffolding
- `scripts/`: developer utilities

## Build & test (portable / NDK-friendly)

This is the default path and is designed to work with standard CMake toolchains (including Android NDK).

```bash
cmake -S converge-core -B build/converge-core -DCMAKE_BUILD_TYPE=Release
cmake --build build/converge-core
ctest --test-dir build/converge-core --output-on-failure
```

## Optional: host-only C++20 compiled modules

The core can also be built in an experimental compiled-modules mode (recommended: Clang + Ninja on desktop). This is intentionally disabled on Android toolchains.

```bash
cmake -S converge-core -B build/converge-core-mod -G Ninja -DCMAKE_BUILD_TYPE=Release -DCONVERGE_USE_MODULES=ON
cmake --build build/converge-core-mod
ctest --test-dir build/converge-core-mod --output-on-failure
```
