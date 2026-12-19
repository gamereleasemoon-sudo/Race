# Race

A small C-style racing game prototype written in C++26, using C++ modules and plain structs.

## Native build

Requires CMake 3.28 or newer, GCC 14 or newer, and Ninja as the build generator.

```sh
cmake -S . -B build -G Ninja
cmake --build build --target race
./build/native/race
```

## WebAssembly

The raw Wasm build requires LLVM/Clang 24 or newer with Wasm support and `wasm-ld`. It uses no third-party libraries or generated JavaScript glue.

With `clang++` and `wasm-ld` on `PATH`:

```sh
cmake -S . -B build -G Ninja
cmake --build build --target wasm
```

If they are not on `PATH`, set `RACE_WASM_CXX` and `RACE_WASM_LD` when configuring CMake.

This generates `build/wasm/race.wasm` and `build/wasm/race.html` locally. The HTML harness uses only the browser's native `WebAssembly` API.

## Play

On each turn, choose:

- `a` to accelerate
- `b` to brake
- `c` to coast

The player and CPU race to the end of the track; the first to finish wins.
