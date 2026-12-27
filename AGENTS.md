# Heroes of Might and Magic: `engine-te`

This branch is the Tournament Edition (TE 1.05 f3) of the 2003 Buka Heroes of
Might and Magic and its scenario editor, as ordinary source changes. It is built
on `engine-buka-2003` and compiles the Windows programs with the original
Visual C++ 6.0 SP5 toolchain under Wine.

## Build, run and test

```sh
nix develop                     # Wine, LLVM, Python and the pinned VC6 toolchain
python3 build.py                # build/ru/HEROES.EXE; --locale en, --icon-from EXE
python3 build.py --target all   # also build/ru/EDITOR.EXE
python3 build.py --no-fix-bugs  # without the optional fixes; build both ways
nix run .#play -- --game PATH   # build and run the game; later runs drop --game
nix run .#editor -- --window    # the editor, in a 640x480 Wine desktop
python3 catalog.py check        # every language's catalog
```

There is no test suite here: `new-world` and `new-world-te` carry the tests.

## Layout

| Path | Contents |
| --- | --- |
| `src/SOURCE`, `src/BASE`, `src/EDITOR` | the game, its engine library, the editor (headers: `include/`) |
| `build.json`, `build.py`, `play.py` | per-unit compiler profiles; the build; the Wine runner |
| `locales/`, `catalog.py` | text catalogs (`ru.po`, `en.po`) and their tool |
| `imports/`, `vendor/` | import stubs and headers of the runtime DLLs; lzhuf |

## Headless testing hooks

- None in the programs: they are the original Windows programs under Wine.
- `nix run .#play -- --dry-run` prints the runner's steps and changes nothing.
- `--window` keeps the game in a 640x480 Wine desktop instead of full screen.
- `--state DIR` moves the game copy and Wine prefix (default `homm1-buka`).
- `HOMM1_INPUT_REPLAY` and the other hooks are on `new-world` and `new-world-te`.

## Branch rules

- The changes in `docs/te/changes.tsv` are always on, unless their note names
  `HOMM1_FIX_BUGS`.
- `engine-buka-2003` and `new-world` keep the original's other bugs unless they
  are built with `HOMM1_FIX_BUGS`. This branch and `new-world-te` turn it on by
  default. A new fix that is not part of the edition goes to `engine-buka-2003`,
  behind the switch ([docs/optional-fixes.md](docs/optional-fixes.md)).
- Make a change to the edition here first, then apply it on `new-world-te`.
- These programs need the original's Smacker, Miles and Audiere DLLs, as the
  original did.
- `homm1 ripple merge te` on `decomp-buka-2003` merges `engine-buka-2003` into
  this branch and builds it ([guide](https://github.com/sushi-shi/homm1-decomp/blob/decomp-buka-2003/docs/tooling/ripple.md)).
- Merge only changes that add no new complexity.
- Don't commit game data or retail binaries.

## Documentation

`README.md` (building, playing) and `docs/te/` (`catalogue.md`, `changes.tsv`).
