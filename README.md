# Heroes of Might and Magic, Tournament Edition: New World

The Tournament Edition, version 1.05 f3, for Linux, Windows and the browser,
with its scenario editor. The edition is a set of changes to the Heroes of Might
and Magic that Buka released in Russia in 2003: it corrects bugs of the game and
its computer players, shows more in battles and on the map, and adds options,
quick saving and revised Russian texts. Its authors changed the finished
programs. Here the same changes are ordinary C++ on top of
[`new-world`](https://github.com/sushi-shi/homm1-decomp/tree/new-world).

- [What the edition changes, and how](docs/te/README.md)
- [Every change with its reason](docs/te/catalogue.md)

The text is in Russian or English. Two players can play over a network, but both
need the Tournament Edition.

You need your own copy of the Buka game. The maps, graphics and sound come from
there.

## Branches

```text
decomp-win95-1.0 ------------------> decomp-win95-1.1
    |                                    |
    | export                             v
    v                                decomp-win95-1.2
source-win95-1.0                         |
                                         v
                                     decomp-buka-2003
                                         |
                 +-----------------------+---------+
                 | export                          | export
                 v                                 v
         source-buka-2003                  classic-buka-2003
                 |
                 | merge
                 v
         engine-buka-2003 ----------- merge -----------> engine-te
                 |
                 | merge
                 v
            new-world ------------- merge -------------> new-world-te (you are here)
```

An `export` generates a branch, so nothing is changed there by hand. A `merge`
carries every change on. An arrow without a word leads to the next release, whose
reconstruction began from the one before.
[How changes move between branches](https://github.com/sushi-shi/homm1-decomp/blob/decomp-buka-2003/docs/tooling/ripple.md)

| Branch | Contents |
| --- | --- |
| [`decomp-buka-2003`](https://github.com/sushi-shi/homm1-decomp/tree/decomp-buka-2003) | The reconstruction of Buka's edition of 2003, its evidence and tools |
| [`source-buka-2003`](https://github.com/sushi-shi/homm1-decomp/tree/source-buka-2003) | The same source without the tools, generated. It builds in Russian and English. GitHub shows this branch first. |
| [`classic-buka-2003`](https://github.com/sushi-shi/homm1-decomp/tree/classic-buka-2003) | The generated source with the Russian text written out in it |
| [`engine-buka-2003`](https://github.com/sushi-shi/homm1-decomp/tree/engine-buka-2003) | Small C++ improvements and optional bug fixes. The game plays the same, and saves and maps stay compatible. |
| [`new-world`](https://github.com/sushi-shi/homm1-decomp/tree/new-world) | Large refactors and the game for Linux, Windows and the browser |
| [`engine-te`](https://github.com/sushi-shi/homm1-decomp/tree/engine-te) | The Tournament Edition for Windows, on the engine branch |
| `new-world-te` | The Tournament Edition for Linux, Windows and the browser |
| [`decomp-win95-1.0`](https://github.com/sushi-shi/homm1-decomp/tree/decomp-win95-1.0) | The reconstruction of the first Windows release, February 1996 |
| [`source-win95-1.0`](https://github.com/sushi-shi/homm1-decomp/tree/source-win95-1.0) | Its source without the tools, generated |
| [`decomp-win95-1.1`](https://github.com/sushi-shi/homm1-decomp/tree/decomp-win95-1.1) | The reconstruction of Win95 1.1, May 1996 |
| [`decomp-win95-1.2`](https://github.com/sushi-shi/homm1-decomp/tree/decomp-win95-1.2) | The reconstruction of Win95 1.2, August 1997 |

## Play on Linux

With [Nix](https://nixos.org/download):

```sh
HOMM1_GAME=/path/to/heroes.iso nix run github:sushi-shi/homm1-decomp/new-world-te
nix run github:sushi-shi/homm1-decomp/new-world-te#heroes-te-editor     # the scenario editor
```

Supply your own copy of the Buka 2003 edition: its CD image, the CD's files or
an installed game folder (a `.zip`, `.7z` or `.rar` of one works too). Tested
image: `Герои. Платиновая версия [Бука].iso`, SHA-256:

```text
cd9f410094783e40c537bbca20990c0e9128e6fe71fecff5fd54ccc8bdd99c72
```

The first start checks the files and copies them to
`~/.local/share/homm1-te/data`. After that you can leave out `HOMM1_GAME`. Saved
games, your maps and the high scores are in `~/.local/share/homm1-te/game`.
Settings are in `~/.config/homm1/heroes-te-ru.cfg`, or `heroes-te-en.cfg` for
the English build. They include the
[options of the edition](docs/te/catalogue.md). The movies at the start only
play with `PlayVideos=1`.

Put options after `--`, for example
`nix run github:sushi-shi/homm1-decomp/new-world-te -- --window`:

| Option | Meaning |
| --- | --- |
| `--window`, `--fullscreen` | Start in a window or fill the screen. F4 switches while you play. |
| `/C1` | Coloured pointers instead of black and white ones |
| `--port N`, `--join ADDRESS[:PORT]` | [Play over a network](docs/port/README.md#multiplayer) |
| `--data DIR` | Use this game folder as it is |

`heroes-te --help` lists them all.

If Nix says that `nix-command` or `flakes` is disabled, add
`--extra-experimental-features 'nix-command flakes'` after `nix`.

### Install it on NixOS

Add the game and a local folder holding your copy of the game to your flake
inputs:

```nix
inputs.homm1-te.url = "github:sushi-shi/homm1-decomp/new-world-te";
inputs.homm1-game = {
  url = "path:/path/to/folder-with-the-iso";
  flake = false;
};
```

Import the module and name your copy:

```nix
outputs = { nixpkgs, homm1-te, homm1-game, ... }: {
  nixosConfigurations."<host>" = nixpkgs.lib.nixosSystem {
    modules = [
      ./configuration.nix
      homm1-te.nixosModules.default
      {
        programs.homm1-te = {
          enable = true;
          game = "${homm1-game}/heroes.iso";   # your image's file name
        };
      }
    ];
  };
};
```

Nix checks the copy and lays its data out in its store when the configuration is
built. Rebuild, replacing `<host>` with your host's name, then launch:

```sh
sudo nixos-rebuild switch --flake '.#<host>'
heroes-te          # the game
heroes-te-editor   # the scenario editor
```

The module's options are `programs.homm1-te`, and its launchers, menu entries
and icons carry `-te`, so the port branch's flake (`programs.homm1`, `heroes`
and `heroes-editor`, the Buka edition) installs beside it.
`programs.homm1-te.locale = "en"` builds the programs with English text and
menus, and `programs.homm1-te.editor.enable = false` leaves the editor out;
[more about the install](docs/te/README.md#installing-it-with-the-flake).

## Play on Windows

There is no finished program to download, so [build it](#build) first.
`heroes.exe` and `heroes-editor.exe` are single files that need no DLL. Copy
them into the folder of the installed game, the one with `DATA`, `MAPS`,
`GAMES`, `SOUND` and `ANIM`, and start them there. Elsewhere, start them with
`--data C:\Games\Heroes`, or set `HOMM1_DATA` to that folder.

Settings are in `%APPDATA%\homm1`.

## Play in the browser

```sh
nix run github:sushi-shi/homm1-decomp/new-world-te#web
```

Then open `http://127.0.0.1:8000/`, choose your game folder and press **Play**.
`?program=editor` at the end of the address opens the scenario editor. The page
copies the files into the browser's storage and uploads nothing. Saved games
stay there, until you clear the data of the site.

## Controls

The game is played with the mouse, as the original was; the keyboard has the
original's shortcuts.

| Action | Keyboard / mouse |
| --- | --- |
| Select, move, act | Left mouse button |
| Information about what is under the pointer | Right mouse button (hold) |
| Move the hero one cell | Arrow keys or keypad, diagonals on 7, 9, 1 and 3 |
| Next hero / next town | H / T |
| Open the hero's or the town's screen | Enter |
| Cast a spell / dig / view the world / puzzle map | C / D / V / P |
| Scenario information | I |
| Save / load / new game / quit | S / L / N / Q |
| Quick save / quick load | F5 / F9 |
| Network chat | F2 |
| Full screen on or off | F4 |
| Combat: skip the stack's turn, cast, view the hero, view the stack | Space, C, H, T |
| Close a dialog | Escape |

## Languages

The programs are built in one language: Russian, or English with
`-DHOMM1_LOCALE=en`. In a NixOS configuration it is the option `locale = "en"`.
The maps and other data files stay as Buka made them.
[How the text is kept, and how to add a language](docs/port/README.md#the-text-catalog)

## Build

In a checkout of this branch:

```sh
git clone --branch new-world-te https://github.com/sushi-shi/homm1-decomp.git
cd homm1-decomp
```

| Command | Result |
| --- | --- |
| `nix build .#native` | Linux: `result/bin/homm1` and `homm1-editor`, after their tests |
| `nix build .#windows` | Windows: `result/bin/heroes.exe` and `heroes-editor.exe` |
| `nix build .#wasm` | Browser: the finished page in `result/share/homm1-web` |
| `nix develop -c python3 build.py --target all` | The original's 32-bit Windows programs, with Visual C++ 6.0: `build/ru/HEROES.EXE` and `EDITOR.EXE` |

`nix flake check` builds and tests everything but the page.

The edition corrects bugs of the original, so its builds turn on
[`HOMM1_FIX_BUGS`](docs/optional-fixes.md) too. `-DHOMM1_FIX_BUGS=OFF` keeps
those bugs of the original that the edition itself does not change. With Nix,
use `nix run .#original-bugs`, or `fixBugs = false` in a NixOS configuration.
Some faults are [always corrected](docs/port/divergences.md), because the game
could not run on other systems with them.

### Build without Nix

You need CMake 3.25 or newer, Ninja, Python 3 and a compiler with C++20: GCC 12
or Clang 15, or newer. CMake downloads SDL 3 if it is not installed.

```sh
cmake --preset linux
cmake --build --preset linux
build/linux/heroes --data /path/to/game           # the game
build/linux/heroes-editor --data /path/to/game    # the editor
ctest --preset linux                              # the tests
```

On Windows, use [MinGW-w64](https://www.mingw-w64.org/), for example the UCRT64
GCC of MSYS2, and Git, and the preset `windows`:

```powershell
cmake --preset windows
cmake --build --preset windows
```

For the browser you need [Emscripten](https://emscripten.org/):

```sh
emcmake cmake --preset wasm
cmake --build --preset wasm
python3 -m http.server --directory build/wasm
```

The browser version can be built directly on Windows. Install
[Git](https://git-scm.com/downloads/win),
[Python 3](https://www.python.org/downloads/windows/),
[CMake 3.25+](https://cmake.org/download/) and
[Ninja](https://ninja-build.org/), with their commands available on `PATH`. In
PowerShell, from your `new-world-te` checkout:

```powershell
git clone --depth 1 --branch 5.0.6 https://github.com/emscripten-core/emsdk.git build/emsdk
.\build\emsdk\emsdk.bat install 5.0.6
.\build\emsdk\emsdk.bat activate 5.0.6
Set-ExecutionPolicy -Scope Process RemoteSigned
.\build\emsdk\emsdk_env.ps1
emcmake cmake --preset wasm
cmake --build --preset wasm
python -m http.server --directory build/wasm
```

CMake downloads SDL automatically. For later builds, repeat from
`Set-ExecutionPolicy`.

[More about building and testing](docs/port/README.md)

### Visual Studio

[vs/Heroes1.sln](vs/Heroes1.sln) opens in Visual Studio 2022 or newer with the
workload "Desktop development with C++". It builds the Windows version with
MinGW in the default WSL 2 distribution, which needs Nix with flakes enabled.
Choose **Release-en**, **Release-ru**, **Debug-en** or **Debug-ru** (x64). The
programs are in `build/vs/<configuration>/game/` and `editor/`. Set `HOMM1_DATA`
to your game folder before you start Visual Studio, and use Start Without
Debugging. The property `Homm1FixBugs`, `1` unless you set it, turns the
[optional fixes](docs/optional-fixes.md) on or off. Clone with LF line endings:
`git -c core.autocrlf=false clone ...`.

## Reading the source

| Folder | Contents |
| --- | --- |
| [src/SOURCE](src/SOURCE) | The game: adventure map, towns, combat, computer players, network play |
| [src/BASE](src/BASE) | Windows, widgets, archives, pictures, fonts, sound and input, shared with the editor |
| [src/EDITOR](src/EDITOR) | The scenario editor and its [random map generator](src/EDITOR/MAPOBJ.cpp) |
| [src/PLATFORM](src/PLATFORM) | Window, sound, files and network on each system, with SDL 3, and the page for the browser |
| [src/PORT](src/PORT) | What replaces the parts of the game that were written for Windows or in assembly |
| [include](include) | Headers |
| [locales](locales) | The text of the game and the editor, one file for each language |
| [tests/port](tests/port), [tools/port](tools/port) | Tests, and the tools that run them |
| [vendor](vendor) | LZHUF, which packs a save for sending, and libraries |

- [What the edition changes, and how](docs/te/README.md)
- [How the port works](docs/port/README.md)
- [The bugs you can fix or keep](docs/optional-fixes.md)
- [Where the game differs from the original](docs/port/divergences.md), and
  which of its other bugs the edition fixes
- [What porting this code takes](docs/port/lessons.md)
- [What each release changed](https://github.com/sushi-shi/homm1-decomp/blob/decomp-buka-2003/docs/versions/README.md)

## Contributing

Send work on the native versions of the Tournament Edition to `new-world-te`.
Say which systems you tested. Changes to what the edition does are made on
`engine-te` first and then here.

| Branch | What to send there |
| --- | --- |
| [`new-world`](https://github.com/sushi-shi/homm1-decomp/tree/new-world) | Work on the native game itself. It is merged into this branch. |
| [`engine-te`](https://github.com/sushi-shi/homm1-decomp/tree/engine-te) | Changes to what the edition does |
| [`decomp-buka-2003`](https://github.com/sushi-shi/homm1-decomp/tree/decomp-buka-2003) | Mistakes in the reconstruction of the original |

## License

The project's own work is in the public domain under [CC0 1.0](LICENSE). This
gives no rights to New World Computing's or Buka's game, to the work of the
authors of the Tournament Edition, or to the Microsoft, RAD Game Tools and other
material it uses. Game files are not included.
