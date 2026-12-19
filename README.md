# Race

A small racing game prototype written in C++26, using C++ modules.

## Native build

Requires CMake 3.20 or newer and GCC 14 or newer.

```sh
cmake -S . -B build
cmake --build build --target race
./build/native/race
```

## WebAssembly

The Wasm target requires Emscripten with Clang 24 or a compatible newer toolchain. With `em++` on `PATH`:

```sh
cmake -S . -B build
cmake --build build --target wasm
```

If `em++` is not on `PATH`, set `RACE_EMXX` when configuring CMake.

This generates `build/wasm/race.html`, `build/wasm/race.js`, and `build/wasm/race.wasm` locally.

## Play

On each turn, choose:

- `a` to accelerate
- `b` to brake
- `c` to coast

The player and CPU race to the end of the track; the first to finish wins.
