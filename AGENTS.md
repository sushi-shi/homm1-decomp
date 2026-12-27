# Heroes of Might and Magic: `new-world-te`

This branch is the Tournament Edition (TE 1.05 f3) of the 2003 Buka Heroes of
Might and Magic and its editor on the native game. It is built from `new-world`,
with the `engine-te` changes applied again on it, and merges `new-world`.

## Build, run and test

```sh
nix develop                     # .#port: the native build alone
cmake --preset linux            # presets: linux, wasm (emcmake), windows (MinGW)
cmake --build --preset linux
build/linux/heroes --data DIR   # build/linux/heroes-editor: the editor
ctest --preset linux            # HOMM1_DATA=DIR adds the tests on game data
cmake --preset linux -DHOMM1_FIX_BUGS=OFF  # without the optional fixes; test both settings
nix flake check                 # native, original-bugs, sanitized, windows, windows-tests, launcher
nix build .#windows             # also .#native, .#wasm; nix run .#web serves it
HOMM1_GAME=PATH nix run         # heroes-te; .#heroes-te-editor; .#native -- --data DIR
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

- The changes in `docs/te/changes.tsv` are always on, unless their note names
  `HOMM1_FIX_BUGS`. Make a change to the edition on `engine-te` first, then here.
- Always correct what the game cannot run with on other systems, and add it to
  `docs/port/divergences.md`. Other fixes that are not part of the edition go to
  `engine-buka-2003`, behind `HOMM1_FIX_BUGS`, which is on by default here and
  off on `new-world` ([docs/optional-fixes.md](docs/optional-fixes.md)).
- The shared sources keep compiling with Visual C++ 6 (`build.py --target all`).
- Windows builds stay fully static: each `.exe` imports only Windows' own DLLs.
- Merge only changes that add no new complexity.
- `homm1 ripple merge new-world-te` on `decomp-buka-2003` merges `new-world`
  into this branch and runs its builds
  ([guide](https://github.com/sushi-shi/homm1-decomp/blob/decomp-buka-2003/docs/tooling/ripple.md)).
- Don't commit game data or retail binaries.

## Documentation

`README.md` (playing, installing), `docs/port/` (builds, tests) and `docs/te/`.
