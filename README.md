# Race

A small real-time 2D racing game prototype written in C++26, using C++ modules and plain structs.
Two cars race along a track: accelerate, brake, and steer to stay on the road — driving onto the
grass slows you down. The first car to the finish line wins.

The same game core runs natively in the terminal and in the browser as raw WebAssembly rendered
on a canvas, with no third-party libraries.

## Native build

Requires CMake 3.28 or newer, GCC 14 or newer, and Ninja as the build generator.

```sh
cmake -S . -B build -G Ninja
cmake --build build --target race
./build/native/race
```

The native player needs an interactive terminal (TTY). The game runs in real time; key presses
apply impulses, and holding a key repeats them through terminal key autorepeat.

Controls:

- `w` / Up arrow: accelerate
- `s` / Down arrow: brake
- `a`, `d` / Left, Right arrows: steer
- `r`: restart
- `q`: quit

## WebAssembly

The raw Wasm build requires LLVM/Clang 24 or newer with Wasm support and `wasm-ld`. It uses no third-party libraries or generated JavaScript glue.

With `clang++` and `wasm-ld` on `PATH`:

```sh
cmake -S . -B build -G Ninja
cmake --build build --target wasm
```

If they are not on `PATH`, set `RACE_WASM_CXX` and `RACE_WASM_LD` when configuring CMake.

This generates `build/wasm/race.wasm` and `build/wasm/race.html` locally. Serve the `build/wasm`
directory over HTTP and open `race.html` in a browser. The HTML harness uses only the browser's
native `WebAssembly` and canvas APIs, with a `requestAnimationFrame` game loop and held-key
keyboard controls (arrow keys or WASD, `R` to restart).

## Game rules

- The track is 500 units long and 4 units wide; both cars start in the middle.
- The player's car has a slightly higher top speed than the CPU's.
- Steering authority grows with speed; the outer edges of the track are grass and heavily
  decelerate any car on them.
- The race ends when the first car reaches the finish line.
