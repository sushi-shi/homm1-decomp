# Heroes of Might and Magic: `engine-buka-2003`

This is the hand-edited engine branch of the 2003 Buka Heroes of Might and
Magic and its scenario editor. Keep changes small and easy to review. The
default build of both programs behaves like the original. Machine code may
change.

## Build and test

```sh
nix develop                     # Wine, LLVM, Python and the pinned VC6 toolchain
python3 build.py                # build/ru/HEROES.EXE; --locale en, --icon-from EXE
python3 build.py --target all   # also build/ru/EDITOR.EXE
python3 build.py --fix-bugs     # with the optional fixes; build both ways
python3 catalog.py check        # every language's catalog
nix run .#play -- --game PATH   # build and run the game; later runs drop --game
nix run .#editor -- --window    # the editor, in a 640x480 Wine desktop
```

There is no test suite here. `new-world` has the tests and the scripted input,
and runs them on the same game code after each merge.

## Compatibility

- Prefer clearer control flow, stronger types and safer interfaces. The
  sources must keep compiling with Visual C++ 6.0 and with the C++20 compilers
  that `new-world` uses.
- Keep save and map layouts, numeric IDs, network messages and the number and
  order of random draws. An early return that skips one draw changes every
  later battle.
- Keep the original's bugs in the default build. Put a fix inside
  `#if HOMM1_FIX_BUGS`, with the original code in the `#else`, and add a row to
  [docs/optional-fixes.md](docs/optional-fixes.md): how to see the bug, and what
  happens with the switch off and on. Build both ways.
- A renamed or new text needs its entry in `locales/messages.pot` and every
  `.po` file.

## Where changes go

- A mistake in the reconstruction goes to `decomp-buka-2003` first. This
  branch gets it from the next export, through `source-buka-2003`.
- Large refactors and platform work go to `new-world`, changes to the
  Tournament Edition to `engine-te`.
- `homm1 ripple` on `decomp-buka-2003` merges source into this branch and this
  branch into the next ones
  ([guide](https://github.com/sushi-shi/homm1-decomp/blob/decomp-buka-2003/docs/tooling/ripple.md)).
  Adapt an incoming fix to the hand-edited code. Never replace this branch with
  a generated tree.
- Don't commit game data or retail binaries.
