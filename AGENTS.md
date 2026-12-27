# Heroes of Might and Magic: `new-world`

This branch has the 2003 Buka Heroes of Might and Magic and its scenario editor
for Linux, Windows and the browser, with SDL3 in place of Windows. Large
refactors of the game belong here too. It merges `engine-buka-2003`, the
hand-edited Windows source.

## Build, run and test

```sh
nix develop                     # .#port: the native build alone
cmake --preset linux            # presets: linux, wasm (emcmake), windows (MinGW)
cmake --build --preset linux
build/linux/heroes --data DIR   # build/linux/heroes-editor: the editor
ctest --preset linux            # HOMM1_DATA=DIR adds the tests on game data
cmake --preset linux -DHOMM1_FIX_BUGS=ON   # the optional fixes; test both settings
nix flake check                 # native, fixed, sanitized, windows, windows-tests, launcher
nix build .#windows             # also .#native, .#wasm; nix run .#web serves it
HOMM1_GAME=PATH nix run         # the launcher; .#heroes-editor; .#native -- --data DIR
```

## Layout

| Path | Contents |
| --- | --- |
| `src/SOURCE`, `src/BASE`, `src/EDITOR` | the game, its engine library, the editor (headers: `include/`) |
| `src/PORT`, `src/PLATFORM` | native units for the Windows-bound ones; SDL3, web |
| `tests/port`, `tools/port` | ctest programs, fuzzers, survey; its runner, interop |
| `nix/`, `locales/` | launcher, Windows and browser builds; text catalogs |

## Headless testing hooks

- `HOMM1_INPUT_REPLAY=FILE` scripts either program, one `MS ACTION ARGS` a line
  (`+MS` after the previous): `click X Y`, `key K`, `shot PATH` (a BMP
  screenshot), `check [PATH]` (display against the game's picture), `exit`.
- `HOMM1_NO_DIALOGS=1` logs message boxes; use `xvfb-run`, `SDL_AUDIO_DRIVER=dummy`.
- `HOMM1_TIME_SCALE=N` speeds the clock up; `HOMM1_TICK_START=N` sets its start.
- `HOMM1_SURVEY_WATCHDOG=SECONDS` stops a stalled survey run (`-DHOMM1_SURVEY=ON`).
- `HOMM1_NET_TRACE=FILE` hashes every save and battle a network game exchanges.

## Branch rules

- Keep the original's gameplay. Always correct what the game cannot run with on
  other systems, such as a read outside a table, give the original's result
  where it had one, and add it to `docs/port/divergences.md`. A bug that can be
  reproduced stays; its fix goes inside `#if HOMM1_FIX_BUGS` and into
  `docs/optional-fixes.md`, on `engine-buka-2003` where the code is shared.
- The shared sources keep compiling with Visual C++ 6 (`build.py --target all`).
- A small C++ improvement that changes no behaviour belongs on
  `engine-buka-2003`, a mistake in the reconstruction on `decomp-buka-2003`.
  Both reach this branch by merges.
- Windows builds stay fully static: each `.exe` imports only Windows' own DLLs.
- Merge only changes that add no new complexity.
- `homm1 ripple merge new-world` on `decomp-buka-2003` merges `engine-buka-2003`
  into this branch and runs its builds
  ([guide](https://github.com/sushi-shi/homm1-decomp/blob/decomp-buka-2003/docs/tooling/ripple.md)).
- Don't commit game data or retail binaries.

## Documentation

`README.md` (playing, installing) and `docs/port/` (builds, tests, lessons).
