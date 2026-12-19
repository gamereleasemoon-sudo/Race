# Race

A small racing game prototype written in C++26, using C++ modules.

## Build

The native build uses GCC's `-std=c++26 -fmodules-ts` flags.

```sh
make
./build/race
```

## WebAssembly

The Wasm target requires Emscripten with Clang 24 or a compatible newer toolchain.

```sh
make wasm
```

This generates `build/wasm/race.html`, `build/wasm/race.js`, and `build/wasm/race.wasm` locally.

## Play

On each turn, choose:

- `a` to accelerate
- `b` to brake
- `c` to coast

The player and CPU race to the end of the track; the first to finish wins.
