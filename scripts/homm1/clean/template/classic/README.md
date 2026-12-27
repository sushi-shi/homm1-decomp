# Heroes of Might and Magic, Buka 2003, with its text

The C++ source of Heroes of Might and Magic for Windows, in the edition that
Buka released in Russia in 2003, with its scenario editor. It is the code of
[`source-buka-2003`](https://github.com/sushi-shi/homm1-decomp/tree/source-buka-2003),
but every text stands in the code in Russian, as the game shows it, where that
branch has an ID and a file of translations. Read this one to see what a piece
of code says. Both branches build the same Russian programs.

You need your own copy of the game for the maps, graphics and sound.

This branch, `classic-buka-2003`, is generated. To change something, see
[Contributing](#contributing).

## Reading the source

| Folder | Contents |
| --- | --- |
| [src/SOURCE](src/SOURCE) | The game: adventure map, towns, combat, computer players, network play |
| [src/BASE](src/BASE) | Windows, widgets, archives, pictures, fonts, sound and input, shared with the editor |
| [src/EDITOR](src/EDITOR) | The scenario editor and its [random map generator](src/EDITOR/MAPOBJ.cpp) |
| [include](include) | Headers |
| [vendor](vendor) | LZHUF, which packs a save for sending, and the headers of Audiere and Miles |
| [imports](imports) | Names that the sound and movie DLLs export |

- [What each release changed](https://github.com/sushi-shi/homm1-decomp/blob/decomp-buka-2003/docs/versions/README.md)
- [How the original was compiled](https://github.com/sushi-shi/homm1-decomp/blob/decomp-buka-2003/docs/compiler.md)

The files are UTF-8. The original has its text in the Windows-1251 code page, so
the build gives the compiler a copy with those bytes, under
`build/ru/localized`.

## Build

On Linux with [Nix](https://nixos.org/download):

```sh
nix develop -c python3 build.py                               # the game
nix develop -c python3 build.py --target editor               # the scenario editor
nix develop -c python3 build.py --target all                  # both
```

This writes `build/ru/HEROES.EXE` and `build/ru/EDITOR.EXE`. The first run
downloads Visual C++ 6.0, which runs under Wine. For the original icons, add
`--icon-from /path/to/HEROES.EXE` and `--icon-from /path/to/EDITOR.EXE`. Without
them the programs have none.

If Nix says that `nix-command` or `flakes` is disabled, add
`--extra-experimental-features 'nix-command flakes'` after `nix`.

## Run

On Linux, this builds the game with its icon, sets it up and starts it:

```sh
nix run .#play -- --game /path/to/game-or-cd.iso   # the first time
nix run .#play                                     # later
nix run .#editor                                   # the scenario editor
```

`--game` takes an installed game folder, the CD or its image. The files are
copied to `~/.local/share/homm1-buka`, and saved games stay there. The game
switches the screen to 640x480; if yours cannot do that, add `--window`.
`nix run .#play -- --help` lists the other options.

On Windows, rename the `HEROES.EXE` or `EDITOR.EXE` in the folder of the
installed game and copy the built one there. The game asks for its CD, like the
original.

## Build without Nix

You need Linux, Python 3, Wine with 32-bit support, `llvm-rc`, `llvm-cvtres` and
Clang from LLVM, and the
[toolchain](https://github.com/sushi-shi/homm1-decomp/releases/tag/toolchain-buka-2003-v2),
which is Visual C++ 6.0 SP5 with the WinG and DirectX 1 files. Unpack it and
name its folder:

```sh
python3 build.py --toolchain /path/to/toolchains --target all
```

| Option | Meaning |
| --- | --- |
| `--target game`, `editor` or `all` | What to build. The default is the game. |
| `--icon-from EXE` | Take the icon from your executable of the same name. Can be repeated. |
| `--jobs N` | Compile this many files at once. |
| `--out DIR` | Write to this folder instead of `build`. |

### Visual Studio

[vs/Heroes1.sln](vs/Heroes1.sln) opens in Visual Studio 2022 or newer with the
workload "Desktop development with C++". Building it runs the build above in the
default WSL 2 distribution, which needs Nix with flakes enabled. **ru** (Win32)
is the only configuration. The programs are in `build/vs/<language>`. Clone with
LF line endings: `git -c core.autocrlf=false clone ...`.

## Contributing

Changes made here are overwritten by the next export. Choose the branch that
fits:

| Branch | What to send there |
| --- | --- |
| [`decomp-buka-2003`](https://github.com/sushi-shi/homm1-decomp/tree/decomp-buka-2003) | Corrections to this source, its text and its build |
| [`engine-buka-2003`](https://github.com/sushi-shi/homm1-decomp/tree/engine-buka-2003) | Small C++ improvements and optional bug fixes. The game plays the same, and saves and maps stay compatible. |
| [`new-world`](https://github.com/sushi-shi/homm1-decomp/tree/new-world) | Large refactors and work on the game for Linux, Windows and the browser |

Nothing is built on this branch. The other branches are in the
[full list](https://github.com/sushi-shi/homm1-decomp/tree/decomp-buka-2003#branches).

## License

The project's own work is in the public domain under [CC0 1.0](LICENSE). This
gives no rights to New World Computing's or Buka's game, or to the Microsoft,
RAD Game Tools and other material it uses. Game files are not included.
