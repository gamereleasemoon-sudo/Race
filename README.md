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
- `web/phone.html` + `tools/embed_wasm.py` — template and generator for `docs/index.html`, a
  self-contained phone/desktop page with the compiled Wasm embedded as base64. Its JavaScript
  only does rendering and input; there is no duplicated game logic.

Other platforms can host the same C++ core the same way.

## Play in a browser without building

`docs/index.html` is generated from the compiled Wasm and needs no build step or server — it can
be opened directly in any phone or computer browser. With GitHub Pages enabled it is published at
https://gamereleasemoon-sudo.github.io/Race/. After rebuilding the Wasm, regenerate it with:

```sh
python3 tools/embed_wasm.py            # uses build/wasm/race.wasm
# or: python3 tools/embed_wasm.py path/to/race.wasm
```

## WebAssembly

The raw Wasm build requires LLVM/Clang 23 or newer with Wasm support and `wasm-ld` (verified with
Clang 23.1.8). It uses no third-party libraries or generated JavaScript glue.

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

- The track is 500 units long and 4 units wide, with S-bends that shift the road center by up to
  3 units either way (wavelength 250 units). Both cars start at the beginning.
- The player's car has a slightly higher top speed than the CPU's.
- Steering authority grows with speed; the outer edges of the track are grass and heavily
  decelerate any car on them. You must steer to follow the curves or drift onto the grass.
- The CPU keeps to its lane and pulls out to overtake when you block it.
- The race is 3 laps. Cars rotate visually when steering. The first car to complete all laps wins.
