# Optional fixes

`HOMM1_FIX_BUGS` turns on all the fixes below, for the game and the editor
together. It is off by default, and then both programs keep these bugs of the
original.

```sh
nix run .#fixed                                                            # play with the fixes
cmake --preset linux -DHOMM1_FIX_BUGS=ON                                   # build them in
nix develop -c python3 build.py --target all --fix-bugs --out build/fixed   # the Visual C++ 6 programs
```

On NixOS, set `programs.homm1.fixBugs = true`. Some faults of the original are
[always corrected](port/divergences.md), because the game could not run on other
systems with them.

In Visual Studio, set the property `Homm1FixBugs` to `1`, for example in the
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
| [Letters of mines](../src/SOURCE/ADVMGR.cpp) | Put a hero on a mine and look at the world map with a View spell. | The letter is that of another mine, chosen by the number of the hero. | The letter is that of the mine under the hero. |
| [Flags of mines](../src/SOURCE/GAME.cpp) | Take the alchemist's lab in the top row of W95M1234, at 40,1. | The flag appears at the bottom of the map, one column to the left. | No flag is drawn, because its place is above the map. |
| [Starting heroes](../src/SOURCE/GAME.cpp) | Play a campaign up to the scenarios against the enemy lords, 5 to 8. | Your starting hero is drawn among all heroes of its class, also those that the lord has on the map. It can then be on the map twice, and it belongs to the lord. | The heroes on the map are left out of the draw. |

## Boats

| Fix | How to see it | Off | On |
| --- | --- | --- | --- |
| [Your shipyard](../src/SOURCE/TOWNMGR.cpp) | Stand with a hero in a boat at the dock of your town, open the town and use the shipyard. | It can build a boat under the hero. At other times it refuses although the dock is free, because it compares a place in the view with a place on the map. | It refuses only when something is at the dock. |
| [Computer players](../src/SOURCE/PHILAI.cpp) | Leave a hero in a boat at the dock of a computer player who wants a boat. | The new boat replaces the hero on the map, and another hero can board it there. | The computer waits until the dock is free. |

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
