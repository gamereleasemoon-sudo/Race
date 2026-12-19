# Race

A small real-time 2D racing game prototype. Two cars race along a curving track: accelerate, brake,
and steer to follow the S-bends — driving onto the grass slows you down. The first car to complete
3 laps wins.

## Architecture

The game logic lives entirely in the platform-independent C++26 core (`src/track.cpp`,
`src/car.cpp`, `src/game.cpp`, using C++ modules and plain structs). Each platform provides only
a host that handles rendering and input:

- `src/wasm.cpp` — thin Wasm host: input mask in, game state out. No game logic.
- `web/race.html` — browser host for a served Wasm build (canvas rendering, keyboard input).

Other platforms can host the same C++ core the same way.

## WebAssembly

The raw Wasm build requires LLVM/Clang 23 or newer with Wasm support and `wasm-ld` (verified with
Clang 23.1.8). It uses no third-party libraries or generated JavaScript glue.

On Debian 12/13 and Ubuntu 22.04/24.04, install the required tools with:

```sh
bash tools/install_clang.sh
```

The installer uses the signed LLVM apt repository and requires root or `sudo`. Set `LLVM_VERSION`
to override the default version 23.

Build the Wasm and generate a self-contained local HTML file with:

```sh
cmake -S . -B build -G Ninja \
  -DRACE_WASM_CXX=/usr/bin/clang++-23 \
  -DRACE_WASM_LD=/usr/bin/wasm-ld-23
cmake --build build --target wasm
python3 tools/embed_wasm.py
```

If the tools are installed elsewhere, set `RACE_WASM_CXX` and `RACE_WASM_LD` when configuring CMake.

This generates `build/wasm/race.wasm`, `build/wasm/race.html`, and `build/wasm/race-embedded.html`.
Serve the `build/wasm` directory over HTTP to use `race.html` with `race.wasm`, or open
`race-embedded.html` directly for local use. The HTML harness uses only the browser's native
`WebAssembly` and canvas APIs, with a `requestAnimationFrame` game loop and held-key keyboard
controls (arrow keys or WASD, `R` to restart).

## Game rules

- The track is 500 units long and 4 units wide, with S-bends that shift the road center by up to
  3 units either way (wavelength 250 units). Both cars start at the beginning.
- The player's car has a slightly higher top speed than the CPU's.
- Steering authority grows with speed; the outer edges of the track are grass and heavily
  decelerate any car on them. You must steer to follow the curves or drift onto the grass.
- The CPU keeps to its lane and pulls out to overtake when you block it.
- The race is 3 laps. Cars rotate visually when steering. The first car to complete all laps wins.
