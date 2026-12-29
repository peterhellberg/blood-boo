# blood-boo

A port of [vex-boo](https://github.com/peterhellberg/vex-boo) — a friendly ghost shepherd game originally written for Firefly Zero in the Firefly Jam #3 — from Zig to [Blood](https://github.com/anomalyco/blood), running on the [vex](https://github.com/peterhellberg/vex) fantasy console.

Herd wandering ghosts back to their graves before dawn. Ghosts follow you when you get close, so lead them gently.

## Controls

| Input | Action |
|-------|--------|
| Arrow keys | Move the shepherd |
| `Z` | Start / play again |
| `X` | Back to menu |

## Build & run

Requires [Blood](https://blood-lang.org) 0.0.26+, `wasm-ld` on `PATH`, and `vex` on `PATH`.

From this directory:

```sh
make check    # blood test, blood check, blood lint
make build    # builds blood-boo.wasm
make run      # builds and opens blood-boo.wasm in vex -w
```

`BLOOD_CPU=no-simd128` is set by the Makefile because vex's wasm3 interpreter does not support SIMD opcodes.

The `vex` Blood bindings come from [`github:peterhellberg/vex@v0.6.5`](https://github.com/peterhellberg/vex/tree/v0.6.5/blood) (`blood/` subfolder), pinned in `package.lock`.

## Layout

- `game/` — the `blood-boo` package
  - `ff.blood` — Firefly Zero `ff` compatibility layer on top of `vex`: geometry, clipped drawing primitives, built-in 8×8 text, d-pad input, 60 Hz clock and xorshift PRNG
  - `state.blood`, `state.c` — flat `@repr(C)` `State` in a static C buffer (Blood has no mutable globals, and `std.hot`'s SIMD code is rejected by vex's wasm3), plus text scratch and number formatting
  - `palette.blood`, `random.blood`, `sound.blood`, `world.blood`, `entities.blood`, `main.blood` — game logic ported from `src/boo/*.zig`
  - `tests.blood` — pure logic tests
- `cart/` — wasm root exporting `boot()`, `update()` and `cheat()`, carrying `--allow-undefined` so the vex `env` imports link while `game/` still passes native `blood test`
- `.gitattributes` — GitHub Linguist overrides for `*.blood` (Zig) and `package.lock` (JavaScript), excluded from language stats

## Port notes

The rendering primitives, maze generation, ghost AI, palette interpolation and audio cues match the Zig original (verified byte-for-byte across sampled gameplay frames); the `ff` layer maps the Firefly Zero API onto vex's `env` calls, using vex's built-in 8×8 font, while `sound.blood` plays the cues on vex's four-channel tone synth.
