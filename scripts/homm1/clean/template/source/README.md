# Heroes of Might and Magic, Buka 2003

The C++ source of Heroes of Might and Magic, New World Computing's strategy game
of 1995, for Windows, in the edition that Buka released in Russia in 2003, with
its scenario editor. It was reconstructed from the released programs, and the
[reconstruction](https://github.com/sushi-shi/homm1-decomp/tree/decomp-buka-2003)
rebuilds both byte for byte. The text is kept apart from the code, in Russian
and in English, so the programs can be built in either language.

**To play it on Linux, on today's Windows or in the browser, use
[`new-world`](https://github.com/sushi-shi/homm1-decomp/tree/new-world).** This
branch builds the original 32-bit Windows programs. The Tournament Edition and
the Windows 95 releases are on [other branches](#branches).

You need your own copy of the game for the maps, graphics and sound.

This branch, `source-buka-2003`, is generated. To change something, see
[Contributing](#contributing).

## Reading the source

| Folder | Contents |
| --- | --- |
| [src/SOURCE](src/SOURCE) | The game: adventure map, towns, combat, computer players, network play |
| [src/BASE](src/BASE) | Windows, widgets, archives, pictures, fonts, sound and input, shared with the editor |
| [src/EDITOR](src/EDITOR) | The scenario editor and its [random map generator](src/EDITOR/MAPOBJ.cpp) |
| [include](include) | Headers |
| [locales](locales) | The text of the game and the editor, one file for each language |
| [vendor](vendor) | LZHUF, which packs a save for sending, and the headers of Audiere and Miles |
| [imports](imports) | Names that the sound and movie DLLs export |

- [What each release changed](https://github.com/sushi-shi/homm1-decomp/blob/decomp-buka-2003/docs/versions/README.md)
- [How the original was compiled](https://github.com/sushi-shi/homm1-decomp/blob/decomp-buka-2003/docs/compiler.md)
- [Texts and translations](#texts-and-translations)

The programs built here behave like the originals but are not the same files:
the line numbers in their error messages are those of this source.

## Build

On Linux with [Nix](https://nixos.org/download):

```sh
git clone https://github.com/sushi-shi/homm1-decomp.git
cd homm1-decomp
nix develop -c python3 build.py                               # the game, in Russian
nix develop -c python3 build.py --target editor               # the scenario editor
nix develop -c python3 build.py --target all                  # both
nix develop -c python3 build.py --target all --locale en      # English
```

This writes `build/ru/HEROES.EXE` and `build/ru/EDITOR.EXE`, or the same in
`build/en`. The first run downloads Visual C++ 6.0, which runs under Wine. For
the original icons, add `--icon-from /path/to/HEROES.EXE` and
`--icon-from /path/to/EDITOR.EXE`. Without them the programs have none.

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
copied to `~/.local/share/homm1-buka`, and saved games stay there. `--locale en`
runs the English build and is remembered. The game switches the screen to
640x480; if yours cannot do that, add `--window`. `nix run .#play -- --help`
lists the other options.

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
| `--locale ru` or `en` | The language. The default is Russian. |
| `--icon-from EXE` | Take the icon from your executable of the same name. Can be repeated. |
| `--jobs N` | Compile this many files at once. |
| `--out DIR` | Write to this folder instead of `build`. |

### Visual Studio

[vs/Heroes1.sln](vs/Heroes1.sln) opens in Visual Studio 2022 or newer with the
workload "Desktop development with C++". Building it runs the build above in the
default WSL 2 distribution, which needs Nix with flakes enabled. Choose **en**
or **ru** (Win32). The programs are in `build/vs/<language>`. Clone with LF line
endings: `git -c core.autocrlf=false clone ...`.

## Texts and translations

The source names each text by an ID, as in `localization::Tr("table.gSpellNames.0")`.
[locales/messages.pot](locales/messages.pot) lists them all. Building puts the
text of the chosen language into a copy of the source under
`build/<language>/localized`; nothing is looked up while the game runs. Change
the `.po` files, not the copies.

A new language needs a `locales/<language>.json` with its code page and
keyboard. Then:

```sh
python3 catalog.py update    # creates the .po file
python3 catalog.py check     # finds missing and wrong entries
```

The game draws text with the fonts in its data files. They have ASCII and, in
Buka's edition, Cyrillic letters. Other letters need new fonts too.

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
         source-buka-2003 (you are here)   classic-buka-2003
                 |
                 | merge
                 v
         engine-buka-2003 ----------- merge -----------> engine-te
                 |
                 | merge
                 v
            new-world ------------- merge -------------> new-world-te
```

An `export` generates a branch, so nothing is changed there by hand. A `merge`
carries every change on. An arrow without a word leads to the next release, whose
reconstruction began from the one before.
[How changes move between branches](https://github.com/sushi-shi/homm1-decomp/blob/decomp-buka-2003/docs/tooling/ripple.md)

| Branch | Contents |
| --- | --- |
| [`decomp-buka-2003`](https://github.com/sushi-shi/homm1-decomp/tree/decomp-buka-2003) | The reconstruction of Buka's edition of 2003, its evidence and tools |
| `source-buka-2003` | The same source without the tools, generated. It builds in Russian and English. GitHub shows this branch first. |
| [`classic-buka-2003`](https://github.com/sushi-shi/homm1-decomp/tree/classic-buka-2003) | The generated source with the Russian text written out in it |
| [`engine-buka-2003`](https://github.com/sushi-shi/homm1-decomp/tree/engine-buka-2003) | Small C++ improvements and optional bug fixes. The game plays the same, and saves and maps stay compatible. |
| [`new-world`](https://github.com/sushi-shi/homm1-decomp/tree/new-world) | Large refactors and the game for Linux, Windows and the browser |
| [`engine-te`](https://github.com/sushi-shi/homm1-decomp/tree/engine-te) | The Tournament Edition for Windows, on the engine branch |
| [`new-world-te`](https://github.com/sushi-shi/homm1-decomp/tree/new-world-te) | The Tournament Edition for Linux, Windows and the browser |
| [`decomp-win95-1.0`](https://github.com/sushi-shi/homm1-decomp/tree/decomp-win95-1.0) | The reconstruction of the first Windows release, February 1996 |
| [`source-win95-1.0`](https://github.com/sushi-shi/homm1-decomp/tree/source-win95-1.0) | Its source without the tools, generated |
| [`decomp-win95-1.1`](https://github.com/sushi-shi/homm1-decomp/tree/decomp-win95-1.1) | The reconstruction of Win95 1.1, May 1996 |
| [`decomp-win95-1.2`](https://github.com/sushi-shi/homm1-decomp/tree/decomp-win95-1.2) | The reconstruction of Win95 1.2, August 1997 |

## Contributing

Changes made here are overwritten by the next export. Choose the branch that
fits:

| Branch | What to send there |
| --- | --- |
| [`decomp-buka-2003`](https://github.com/sushi-shi/homm1-decomp/tree/decomp-buka-2003) | Corrections to this source, its text and its build |
| [`engine-buka-2003`](https://github.com/sushi-shi/homm1-decomp/tree/engine-buka-2003) | Small C++ improvements and optional bug fixes. The game plays the same, and saves and maps stay compatible. |
| [`new-world`](https://github.com/sushi-shi/homm1-decomp/tree/new-world) | Large refactors and work on the game for Linux, Windows and the browser |

GitHub suggests `source-buka-2003` for a new pull request. Choose one of these
instead.

## License

The project's own work is in the public domain under [CC0 1.0](LICENSE). This
gives no rights to New World Computing's or Buka's game, or to the Microsoft,
RAD Game Tools and other material it uses. Game files are not included.
