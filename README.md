# Race

A small top-down 2D racing game prototype written in Rust. Two cars race around a closed,
curving circuit: accelerate, brake, and steer to follow the road. Driving onto the grass
slows the car down. The first car to complete 3 laps wins.

## Architecture

The game logic is a dependency-free Rust core in `src/`:

- `src/track.rs` — a closed 160-point circuit, centerline projection, and track geometry.
- `src/car.rs` — x/y movement, speed, heading-based steering, grass drag, and lap progress.
- `src/game.rs` — player input, CPU steering, race status, and winning.
- `src/wasm.rs` — the raw WebAssembly API used by the browser host.
- `web/race.html` — responsive canvas rendering with keyboard and multi-touch input. Cars are
  drawn at their real x/y position and rotated by their heading; the track is a closed road
  rather than a scrolling strip.

The same core can be tested natively with Cargo. The browser build uses the Rust Wasm target
and no third-party packages or JavaScript game engine.

## Build and test

Install the Wasm target once:

```sh
rustup target add wasm32-unknown-unknown
```

Run the native tests and compile the browser module:

```sh
cargo test
cargo build --release --target wasm32-unknown-unknown
mkdir -p build/wasm
cp target/wasm32-unknown-unknown/release/race.wasm build/wasm/
cp web/race.html build/wasm/
python3 tools/embed_wasm.py
```

This creates `build/wasm/race.wasm`, `build/wasm/race.html`, and the self-contained
`build/wasm/race-embedded.html`. Serve `build/wasm` over HTTP to use `race.html` with
`race.wasm`, or open `race-embedded.html` directly for local use.

## Controls and rules

- Up/W: accelerate.
- Down/S: brake.
- Left/Right or A/D: steer; the car turns according to its speed and heading.
- R or the Restart race button: restart the race.
- On phones and narrow screens, hold **Go** and use **Left/Right** to steer; **Brake** slows the
  car. The controls support simultaneous touches. Rotate the phone sideways for a larger view.
- The circuit is a closed loop with real bends. The white edges mark the road and the grass
  outside them slows cars down.
- Both cars start side by side at the checkered finish line. The CPU follows the circuit and
  the player has a slightly higher top speed. Complete 3 laps to win.
