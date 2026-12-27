# Heroes of Might and Magic, Win95 1.0

The C++ source of Heroes of Might and Magic for Windows 95, in the first release
of February 1996. It was reconstructed from the released program with the
original compiler, Visual C++ 4.0. The
[reconstruction](https://github.com/sushi-shi/homm1-decomp/tree/decomp-win95-1.0)
is not finished: nearly all functions compile to the original code, and the
others are complete but differ in details.

You need your own copy of the game for the maps, graphics and sound.

This branch, `source-win95-1.0`, is generated. To change something, see
[Contributing](#contributing).

## Branches

```text
decomp-win95-1.0 ------------------> decomp-win95-1.1
    |                                    |
    | export                             v
    v                                decomp-win95-1.2
source-win95-1.0 (you are here)          |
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
            new-world ------------- merge -------------> new-world-te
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
| [`new-world-te`](https://github.com/sushi-shi/homm1-decomp/tree/new-world-te) | The Tournament Edition for Linux, Windows and the browser |
| [`decomp-win95-1.0`](https://github.com/sushi-shi/homm1-decomp/tree/decomp-win95-1.0) | The reconstruction of the first Windows release, February 1996 |
| `source-win95-1.0` | Its source without the tools, generated |
| [`decomp-win95-1.1`](https://github.com/sushi-shi/homm1-decomp/tree/decomp-win95-1.1) | The reconstruction of Win95 1.1, May 1996 |
| [`decomp-win95-1.2`](https://github.com/sushi-shi/homm1-decomp/tree/decomp-win95-1.2) | The reconstruction of Win95 1.2, August 1997 |

## Reading the source

| Folder | Contents |
| --- | --- |
| [src/SOURCE](src/SOURCE) | The game: adventure map, towns, combat, computer players, network play |
| [src/BASE](src/BASE) | Windows, widgets, archives, pictures, fonts, sound and input |
| [include](include) | Headers |
| [vendor](vendor) | LZHUF, which packs a save for sending, and the header of Miles |
| [imports](imports) | Names that the sound and movie DLLs export |

- [What each later release changed](https://github.com/sushi-shi/homm1-decomp/blob/decomp-buka-2003/docs/versions/README.md)

## Build

On Linux with [Nix](https://nixos.org/download):

```sh
git clone --branch source-win95-1.0 https://github.com/sushi-shi/homm1-decomp.git
cd homm1-decomp
nix develop -c python3 build.py --icon-from /path/to/HEROES.EXE
```

This writes `build/HEROES.EXE`. The first run downloads Visual C++ 4.0, which
runs under Wine. The path is your own executable, and only its icon is used.
Without `--icon-from` the game has no icon.

If Nix says that `nix-command` or `flakes` is disabled, add
`--extra-experimental-features 'nix-command flakes'` after `nix`.

## Run

On Linux, this builds the game, sets it up and starts it:

```sh
nix run path:. -- --data /path/to/HEROES   # the first time
nix run path:.                             # later
```

`--data` is the folder of the installed Windows 95 game, with `DATA/HEROES.AGG`,
`SMKWAI32.DLL` and `WAIL32.DLL`. It is copied to `build/game/game/`, where saved
games and high scores stay, and it is never written. Add `--cd /path/to/cd` with
the contents of the CD for sound effects and videos. The game runs in its own
Wine prefix, enlarged by gamescope. `PLAY_GAMESCOPE=0` runs plain Wine instead,
and `--dry-run` prepares everything without starting the game.

## Contributing

Changes made here are overwritten by the next export. Choose the branch that
fits:

| Branch | What to send there |
| --- | --- |
| [`decomp-win95-1.0`](https://github.com/sushi-shi/homm1-decomp/tree/decomp-win95-1.0) | Corrections to this source and its build |
| [`engine-buka-2003`](https://github.com/sushi-shi/homm1-decomp/tree/engine-buka-2003) | C++ improvements and bug fixes, for the Buka edition of 2003 |
| [`new-world`](https://github.com/sushi-shi/homm1-decomp/tree/new-world) | Work on the game for Linux, Windows and the browser |

Nothing is built on this branch.

## License

The project's own work is in the public domain under [CC0 1.0](LICENSE). This
gives no rights to New World Computing's game or to the Microsoft, RAD Game
Tools and other material it uses. Game files are not included.
