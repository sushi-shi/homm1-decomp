# Optional fixes

`HOMM1_FIX_BUGS` turns on all the fixes below, for the game and the editor
together. On this branch it is on by default. Turned off, both programs keep
these bugs of the original.

The Tournament Edition fixes more bugs. Those fixes are part of the edition and
are always on. The [catalogue](te/catalogue.md) describes them, for example the
boats at an occupied dock (`TE-FIX-1`, `TE-FIX-2`) and the letters of mines
(`TE-FIX-8`). This project's own additions to it, the `BUG` rows of its
[list of changes](te/changes.tsv), are always on too, but for `BUG-ADV-6`,
`BUG-ADV-8`, `BUG-EDT-6` and a part of `BUG-ENG-1`, which are below.

```sh
nix run .#original-bugs                                                           # play without the fixes
cmake --preset linux -DHOMM1_FIX_BUGS=OFF                                         # build without them
nix develop -c python3 build.py --target all --no-fix-bugs --out build/original   # the Visual C++ 6 programs
```

On NixOS, set `programs.homm1-te.fixBugs = false`. Some faults of the original are
[always corrected](port/divergences.md), because the game could not run on other
systems with them.

In Visual Studio, set the property `Homm1FixBugs` to `0`, for example in the
environment before you start it.

Both settings read the same maps and saved games. In a network game all players
should use the same setting: some fixes change what the computer players do and
how many random numbers are drawn. To compare the two, use copies of one saved
game.

## Adventure map

| Fix | How to see it | Off | On |
| --- | --- | --- | --- |
| [Town Gate](../src/SOURCE/ADVMGR.cpp) | Lose all your towns and cast Town Gate. | The game says that you have no town, and then puts the hero into the first town of the map, whoever owns it. | It stops after the message. |
| [Teleports out of sight](../src/SOURCE/ADVMGR.cpp) | Let a computer player cast Dimension Door where you cannot see it. | The hero is put back where it was, but the spell and the movement are spent. If something else took that place, a copy of the hero can stay on the map. | The hero moves. |
| [Flags of mines](../src/SOURCE/GAME.cpp) | Take the alchemist's lab in the top row of W95M1234, at 40,1. | The flag appears at the bottom of the map, one column to the left. | No flag is drawn, because its place is above the map. |
| [Starting heroes](../src/SOURCE/GAME.cpp) | Play a campaign up to the scenarios against the enemy lords, 5 to 8. | Your starting hero is drawn among all heroes of its class, also those that the lord has on the map. It can then be on the map twice, and it belongs to the lord. | The heroes on the map are left out of the draw. |

## Battles

| Fix | How to see it | Off | On |
| --- | --- | --- | --- |
| [Target of a spell](../src/SOURCE/SPELLS.cpp) | Choose a spell and click without moving the pointer, after you aimed one at the same place earlier. | The game uses the old target without a check. A stack that is immune now, or on the wrong side, is hit anyway. An empty place can crash the game. | The target is checked again. |

## Saving and network games

| Fix | How to see it | Off | On |
| --- | --- | --- | --- |
| [Saving to a full or read-only place](../src/SOURCE/GAME.cpp) | Save over a file that is write-protected. | The game shows the error and ends. | It shows the error and goes on. |
| [Saves sent to the other player](../src/SOURCE/GAME.cpp) | Play over a network, a modem or a cable, and compare `DATA/REMOTE.GAM` on both sides after one player ends the turn. | The last four packed bytes are never sent, so the other side makes up the end of the save. That part holds which places of the map each player has seen. A few spaces can arrive as zeros, because [unpacking](../vendor/lzhuf/encoder.cpp) starts from what the last packing left. | Both sides have the same save. |

## Text

| Fix | How to see it | Off | On |
| --- | --- | --- | --- |
| [Width of a line](../src/BASE/FONT.cpp) | Call `font::LineWidth` with a text that has a line break. The game itself does not. | It never returns. | It adds up the widths of all lines. |

## Scenario editor

| Fix | How to see it | Off | On |
| --- | --- | --- | --- |
| [Terrain at the edges](../src/EDITOR/EDITMGR.cpp) | Paint one row of terrain along the south edge of a map, or one column along the east edge. | The editor takes it away again. It compares the edge with the top of the next column, or with what follows the map in memory, and finds other terrain there. | It stays. |

The original has more bugs than these. Those that nobody has corrected yet are
in the [list of differences](port/divergences.md#retail-gameplay-bugs-kept).
