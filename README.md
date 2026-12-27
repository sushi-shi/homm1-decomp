# homm1-decomp

This repository reconstructs the C++ source of Heroes of Might and Magic from
the released Windows programs. This branch, `decomp-buka-2003`, has the last
release, which Buka made for Russia in 2003. Built with the original compiler,
the game and its scenario editor are identical to the released programs, byte
for byte.

The branch has the source with the original addresses, the evidence behind it
and the tools that compare it with the originals.

**To read or build the original game, use
[`source-buka-2003`](https://github.com/sushi-shi/homm1-decomp/tree/source-buka-2003).
To play it on Linux, on today's Windows or in the browser, use
[`new-world`](https://github.com/sushi-shi/homm1-decomp/tree/new-world).**

You need your own copies of the original programs. The repository contains no
game files.

## Branches

```text
decomp-win95-1.0 ------------------> decomp-win95-1.1
    |                                    |
    | export                             v
    v                                decomp-win95-1.2
source-win95-1.0                         |
                                         v
                                     decomp-buka-2003 (you are here)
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
| `decomp-buka-2003` | The reconstruction of Buka's edition of 2003, its evidence and tools |
| [`source-buka-2003`](https://github.com/sushi-shi/homm1-decomp/tree/source-buka-2003) | The same source without the tools, generated. It builds in Russian and English. GitHub shows this branch first. |
| [`classic-buka-2003`](https://github.com/sushi-shi/homm1-decomp/tree/classic-buka-2003) | The generated source with the Russian text written out in it |
| [`engine-buka-2003`](https://github.com/sushi-shi/homm1-decomp/tree/engine-buka-2003) | Small C++ improvements and optional bug fixes. The game plays the same, and saves and maps stay compatible. |
| [`new-world`](https://github.com/sushi-shi/homm1-decomp/tree/new-world) | Large refactors and the game for Linux, Windows and the browser |
| [`engine-te`](https://github.com/sushi-shi/homm1-decomp/tree/engine-te) | The Tournament Edition for Windows, on the engine branch |
| [`new-world-te`](https://github.com/sushi-shi/homm1-decomp/tree/new-world-te) | The Tournament Edition for Linux, Windows and the browser |
| [`decomp-win95-1.0`](https://github.com/sushi-shi/homm1-decomp/tree/decomp-win95-1.0) | The reconstruction of the first Windows release, February 1996 |
| [`source-win95-1.0`](https://github.com/sushi-shi/homm1-decomp/tree/source-win95-1.0) | Its source without the tools, generated |
| [`decomp-win95-1.1`](https://github.com/sushi-shi/homm1-decomp/tree/decomp-win95-1.1) | The reconstruction of Win95 1.1, May 1996 |
| [`decomp-win95-1.2`](https://github.com/sushi-shi/homm1-decomp/tree/decomp-win95-1.2) | The reconstruction of Win95 1.2, August 1997 |

## Getting started

You need [Nix](https://nixos.org/download) with flakes enabled and these files
from the Buka release:

| Option of `homm1 init` | File |
| --- | --- |
| `--exe` | `HEROES.EXE` |
| `--editor-exe` | `EDITOR.EXE` |

```sh
git clone --branch decomp-buka-2003 https://github.com/sushi-shi/homm1-decomp.git
cd homm1-decomp
nix develop .#build
homm1 init --exe /path/to/HEROES.EXE --editor-exe /path/to/EDITOR.EXE
homm1 toolchain install     # downloads the compiler
homm1 tool wine --init
```

Then build both programs and compare them with yours:

```sh
homm1 build
homm1 build verify
```

The second command runs every check. One of them compares both linked programs
with the originals byte for byte. Everything the tools write is in `build/`,
which Git ignores.

`homm1 play --game /path/to/game-or-cd.iso` runs the built game.
[More about playing it](docs/play.md)

## Working on a function

Every function has a claim such as `VA(0x0046b6aa, ...)` with the address of the
original, and every one matches. To look at one, change its source and see
whether it still does:

```sh
homm1 sema disasm 0x0006b6aa      # the original machine code
homm1 match BASE/MOUSEMGR         # compile src/BASE/MOUSEMGR.cpp and score it
homm1 walls diagnose 0x0046b6aa   # what differs
homm1 verify status               # all scores
```

The rules for the source are in [AGENTS.md](AGENTS.md).

<!-- match-score:start -->
## Match status

_Auto-generated by `homm1 verify readme`; do not hand-edit. Scores are MAX (the best of each function's current source)._

**1,057 / 1,057 functions exact (100.00%) &middot; 100.00% fuzzy.** (HEROES.EXE)

_Comparison mode: strict data references._

| Module   | Units |    Functions exact |  Fuzzy |
| :------- | ----: | -----------------: | -----: |
| `SOURCE` |    36 | 760 / 760 (100.0%) | 100.0% |
| `BASE`   |    30 | 280 / 280 (100.0%) | 100.0% |
| `lzhuf`  |     2 |   17 / 17 (100.0%) | 100.0% |

_CUR / MAX / HIST: 1,057 / 1,057 / 1,057 exact &middot; 100.00% / 100.00% / 100.00% fuzzy (defined in [docs/match-status.md](docs/match-status.md)). Totals cover every in-`.text` reconstruction target; generated and library code is excluded._

### EDITOR.EXE

**489 / 489 functions exact (100.00%) &middot; 100.00% fuzzy.** A separate image with its own link graph and scores; shared units compile once per image.

| Module   | Units |    Functions exact |  Fuzzy |
| :------- | ----: | -----------------: | -----: |
| `BASE`   |    29 | 277 / 277 (100.0%) | 100.0% |
| `EDITOR` |     7 | 143 / 143 (100.0%) | 100.0% |
| `SOURCE` |     3 |   69 / 69 (100.0%) | 100.0% |
<!-- match-score:end -->

## Documentation

- [All pages](docs/README.md)
- [What each release changed](docs/versions/README.md), and
  [what Buka changed](docs/versions/buka-2003.md)
- [Matching tools](docs/tooling.md), [all commands](docs/tooling-map.md) and the
  [repository's own checks](docs/workflow.md)
- [Text and translations](docs/localization.md)
- [The Rust tools](tools/README.md), among them a port of the compression the
  game uses to send saves

## Pinned executables

The tools accept only these versions and check size and SHA-256, which are in
[config/retail/targets.json](config/retail/targets.json).

| File | Version | Compiler |
| --- | --- | --- |
| `HEROES.EXE` | Buka, Russian, April 2003 | Visual C++ 6.0 SP5 |
| `EDITOR.EXE` | The scenario editor of the same release, February 2003 | Visual C++ 6.0 SP5 |

[Other releases](docs/builds.md) are described but not used here.

## License

The project's own source and tools are [CC0 1.0](LICENSE). Files with their own
notices, such as those in `vendor/`, keep their terms. The original programs,
the compilers and the game's data are not covered.
