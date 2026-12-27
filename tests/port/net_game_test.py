#!/usr/bin/env python3
"""Two native instances play network, direct-connection and modem games on
localhost, driven by scripted input, and must agree on the game state.

    net_game_test.py HEROES_BINARY [--fixed] [--keep DIR]

Needs $HOMM1_DATA (the game folder). Without it the test is
skipped (exit 77). Each instance runs headless in its own copy of the game
folder with HOMM1_NET_TRACE set: every saved game it sends, receives and
loads, and every battle it fights with the other side, appends a line with a
hash of what both peers must agree on (REMOTE.h).

1. A new network game: the host sets up the first scenario, the save goes to
   the guest, the host ends its turn, the AI players move, the guest ends its
   turn and the save comes back.
2. A battle: from the host's first save of that game a copy is made with the
   guest's hero (given a single peasant) next to the host's hero and the
   computer players retired. Both load it as a network game; the host
   attacks, both sides fight on auto combat, then each ends its turns until
   the time is up.
3. The same start as 1 over a direct connection and over the modem.

A battle's outcome (result, armies as fought, heroes) must hash the same on
both sides, and at every hand-off the save received must be the one loaded.

Built with HOMM1_FIX_BUGS (--fixed), the program must also receive exactly the
save that was sent. Without it, two bugs of the original must show, and nothing
else may differ: some spaces of the save arrive as other bytes, and the last
four packed bytes are not sent, so the end of the save is made up.
"""
from __future__ import annotations

import argparse
import os
import shutil
import socket
import subprocess
import sys
import tempfile
import time
from pathlib import Path

# Display coordinates (the 640x480 game image).
NEW_GAME = (497, 104)
LOAD_GAME = (497, 170)
CHOICE = {1: (497, 104), 2: (497, 170), 3: (497, 236), 4: (497, 302)}
SCENARIO_OK = (382, 437)
FILE_FIRST = (468, 63)
FILE_OK = (392, 305)
END_TURN = (505, 370)
CONFIRM_YES = (168, 163)
COMBAT_AUTO = (20, 470)
RESULT_OK = (304, 429)
# The guest's hero is placed one cell down and right of the host's, which the
# view centres on cell (7, 7) of 32-pixel cells.
ATTACK = (272, 272)

HERO = 182
TOWN = 55
CELL = 10
GRID = 72
# What the four packed bytes that the original does not send can unpack to: a
# repeat is at most 60 bytes long, and its code takes more than a byte.
UNSENT = 4 * 60
HEROES = 36
TOWNS = 36
TRIGGER_HERO = 0x80 | 61
CREATURE_PEASANT = 0
# The saved game's dead player count and flags.
DEAD_COUNT = 227
DEAD_FLAGS = 228


def free_port() -> int:
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as probe:
        probe.bind(("127.0.0.1", 0))
        return probe.getsockname()[1]


def replay(*steps: tuple) -> str:
    """Steps are (delay_ms, action, *arguments); the first delay is absolute."""
    lines = []
    for index, (delay, action, *arguments) in enumerate(steps):
        when = str(delay) if index == 0 else f"+{delay}"
        lines.append(" ".join([when, action, *map(str, arguments)]))
    return "\n".join(lines) + "\n"


def click(delay: int, point: tuple[int, int]) -> tuple:
    return (delay, "click", point[0], point[1])


def find(directory: Path, name: str) -> Path | None:
    for entry in directory.iterdir():
        if entry.name.lower() == name.lower():
            return entry
    return None


class Instance:
    def __init__(self, root: Path, name: str, data: Path):
        self.root = root / name
        self.name = name
        self.game = self.root / "game"
        shutil.copytree(data, self.game, ignore=shutil.ignore_patterns(
            "*.exe", "*.EXE", "*.dll", "*.DLL", "*.GM*", "*.gm*", "*.CGM", "*.cgm"))
        self.trace = self.root / "net.trace"
        self.log = self.root / "log.txt"
        self.process: subprocess.Popen | None = None

    def start(self, binary: Path, script: str, arguments: list[str], timeout: int) -> None:
        (self.root / "input.replay").write_text(script)
        self.trace.write_text("")
        environment = dict(
            os.environ, HOMM1_DATA=str(self.game), HOMM1_INPUT_REPLAY=str(self.root / "input.replay"),
            HOMM1_NO_DIALOGS="1", SDL_AUDIO_DRIVER="dummy", HOMM1_NET_TRACE=str(self.trace),
            SDL_VIDEODRIVER="dummy",
            HOMM1_NET_TRACE_DUMP="1", HOMM1_CONFIG=str(self.root / "config"),
            # An explicit --port must win over the environment.
            HOMM1_NET_PORT="1995", HOMM1_NET_JOIN="",
            ASAN_OPTIONS=os.environ.get("ASAN_OPTIONS", "detect_leaks=0"))
        self.process = subprocess.Popen(
            ["timeout", str(timeout), str(binary), "/I0", *arguments],
            env=environment, cwd=self.root, stdout=self.log.open("w"), stderr=subprocess.STDOUT)

    def wait(self) -> int:
        assert self.process is not None
        return self.process.wait()

    def dumps(self, event: str) -> list[bytes]:
        return [path.read_bytes() for path in sorted(self.root.glob(f"net.trace.*.{event}"))]

    def events(self) -> list[tuple[str, str]]:
        result = []
        for line in self.trace.read_text().splitlines():
            fields = dict(field.split("=", 1) for field in line.split()[1:])
            result.append((line.split()[0], fields["hash"]))
        return result


def run_pair(binary: Path, host: Instance, guest: Instance, host_script: str, guest_script: str,
             host_arguments: list[str], guest_arguments: list[str], timeout: int) -> bool:
    host.start(binary, host_script, host_arguments, timeout)
    time.sleep(2)
    guest.start(binary, guest_script, guest_arguments, timeout)
    results = (host.wait(), guest.wait())
    for instance, result in zip((host, guest), results):
        if result != 0:
            print(f"{instance.name} ended with {result}; its log:")
            print(instance.log.read_text()[-3000:])
            return False
    return True


class Transfer:
    """How the saves have to arrive, and what the original's two bugs changed."""

    def __init__(self, fixed: bool):
        self.fixed = fixed
        self.spaces = 0
        self.ends = 0

    def check(self, sent: bytes, received: bytes) -> str | None:
        """What is wrong with a received save."""
        if len(sent) != len(received):
            return f"sent {len(sent)} bytes, received {len(received)}"
        changed = [i for i in range(len(sent)) if sent[i] != received[i]]
        if self.fixed:
            return f"{len(changed)} bytes differ, the first at {changed[0]}" if changed else None
        end = len(sent) - UNSENT
        other = [i for i in changed if i < end and sent[i] != ord(" ")]
        if other:
            return f"{len(other)} bytes differ that the original sends, the first at {other[0]}"
        self.spaces += sum(i < end for i in changed)
        self.ends += any(i >= end for i in changed)
        return None

    def missing(self) -> list[str]:
        """The bugs of the original that did not show."""
        if self.fixed:
            return []
        errors = []
        if not self.spaces:
            errors.append("original: no space of a save arrived as another byte")
        if not self.ends:
            errors.append("original: the end of every save arrived")
        return errors


def check_handoffs(phase: str, sender: Instance, receiver: Instance, minimum: int,
                   transfer: Transfer) -> list[str]:
    """Every save the sender sent must arrive and be loaded."""
    sent = [value for event, value in sender.events() if event == "send"]
    received = [value for event, value in receiver.events() if event == "receive"]
    loaded = [value for event, value in receiver.events() if event == "load"]
    errors = []
    count = min(len(sent), len(received))
    if count < minimum:
        errors.append(f"{phase}: {sender.name} -> {receiver.name}: {count} hand-offs, "
                      f"expected at least {minimum} (sent {len(sent)}, received {len(received)})")
    for index, (out, back) in enumerate(zip(sender.dumps("send"), receiver.dumps("receive"))):
        wrong = transfer.check(out, back)
        if wrong:
            errors.append(f"{phase}: hand-off {index} {sender.name} -> {receiver.name}: {wrong}")
    for index in range(count):
        if index < len(loaded) and loaded[index] != received[index]:
            errors.append(f"{phase}: hand-off {index} on {receiver.name}: received "
                          f"{received[index]}, state after loading {loaded[index]}")
    return errors


def check_battles(phase: str, host: Instance, guest: Instance, minimum: int) -> list[str]:
    ours = [value for event, value in host.events() if event == "combat"]
    theirs = [value for event, value in guest.events() if event == "combat"]
    errors = []
    if min(len(ours), len(theirs)) < minimum:
        errors.append(f"{phase}: {len(ours)} battles on the host, {len(theirs)} on the guest, "
                      f"expected at least {minimum}")
    if ours != theirs:
        errors.append(f"{phase}: battle outcomes differ: host {ours}, guest {theirs}")
    return errors


def craft_battle(save: bytes) -> bytes:
    """Moves player 1's hero next to player 0's, leaves it one peasant and
    retires the computer players, so that the game is the two humans'."""
    data = bytearray(save)
    heroes = next(base for base in range(len(data) - HEROES * HERO)
                  if all(data[base + i * HERO] == i for i in range(HEROES)))
    world = heroes - 1 - GRID * GRID * CELL
    towns = heroes + HEROES * HERO + HEROES

    def cell(x: int, y: int) -> int:
        return world + (x * GRID + y) * CELL

    def hero_of(player: int) -> int:
        for i in range(HEROES):
            offset = heroes + i * HERO
            if data[offset + 1] == player and data[offset + 30] and data[offset + 31]:
                return offset
        raise SystemExit(f"the save has no hero of player {player}")

    host, guest = hero_of(0), hero_of(1)
    hx, hy = data[host + 30], data[host + 31]
    target = (hx + 1, hy + 1)
    free = cell(*target)
    if data[free] < 20 or data[free + 2] != 0xff or data[free + 4] != 0xff or data[free + 8]:
        raise SystemExit("the cell down and right of the host's hero is not free land")
    gx, gy = data[guest + 30], data[guest + 31]
    old = cell(gx, gy)
    data[old + 8], data[old + 9] = data[guest + 35], data[guest + 36]
    for t in range(TOWNS):
        town = towns + t * TOWN
        if data[town + 4] == gx and data[town + 5] == gy and data[town + 21] == data[guest]:
            data[town + 21] = 0xff
    data[guest + 35], data[guest + 36] = data[free + 8], data[free + 9]
    data[free + 8], data[free + 9] = TRIGGER_HERO, data[guest]
    data[guest + 30], data[guest + 31] = target
    army = guest + 87
    data[army:army + 5] = bytes([CREATURE_PEASANT, 0xff, 0xff, 0xff, 0xff])
    data[army + 5:army + 15] = bytes([1, 0] + [0] * 8)
    data[DEAD_COUNT] = 2
    data[DEAD_FLAGS:DEAD_FLAGS + 4] = bytes([0, 0, 1, 1])
    return bytes(data)


def multiplayer(start: tuple[int, int], connection: int, role: int) -> list[tuple]:
    return [click(3000, start), click(1500, CHOICE[3]), click(1500, CHOICE[connection]),
            click(1500, CHOICE[role])]


def serial_setup(role: int) -> list[tuple]:
    # COM 1 and 9600 baud; the transport ignores both.
    return [click(1500, CHOICE[1]), click(1500, CHOICE[2])]


def phase_new_game(binary: Path, root: Path, data: Path, connection: str,
                   transfer: Transfer) -> tuple[list[str], bytes]:
    host, guest = Instance(root, f"{connection}-host", data), Instance(root, f"{connection}-guest", data)
    port = free_port()
    host_arguments = ["--port", str(port)]
    guest_arguments = ["--port", str(port), "--join", f"127.0.0.1:{port}"]
    if connection == "network":
        host_steps = multiplayer(NEW_GAME, 2, 1)
        guest_steps = multiplayer(NEW_GAME, 2, 2)
    elif connection == "direct":
        host_steps = multiplayer(NEW_GAME, 4, 1) + serial_setup(1)
        guest_steps = multiplayer(NEW_GAME, 4, 2) + serial_setup(2)
    else:
        # The modem: the init string as offered, then a number of digits
        # only, which dials --join. The guest's modem answers.
        host_steps = multiplayer(NEW_GAME, 3, 1) + serial_setup(1) + [
            (300, "key", "enter"), (1500, "key", "1"), (300, "key", "enter")]
        guest_steps = multiplayer(NEW_GAME, 3, 2) + serial_setup(2) + [(300, "key", "enter")]
        host_arguments = ["--port", str(port), "--join", f"127.0.0.1:{port}"]
        guest_arguments = ["--port", str(port)]
    if connection == "network":
        # The full turn cycle: the host ends its turn (confirming, its hero
        # can still move), the AI players move, the guest ends its turn.
        host_script = replay(*host_steps, click(8000, SCENARIO_OK), click(12000, END_TURN),
                             click(1500, CONFIRM_YES), (45000, "exit"))
        guest_script = replay(*guest_steps, click(40000, END_TURN), click(1500, CONFIRM_YES),
                              (20000, "exit"))
        minimum_back = 1
    else:
        host_script = replay(*host_steps, click(8000, SCENARIO_OK), (15000, "exit"))
        guest_script = replay(*guest_steps, (28000, "exit"))
        minimum_back = 0
    if not run_pair(binary, host, guest, host_script, guest_script, host_arguments,
                    guest_arguments, 240):
        return [f"{connection}: an instance failed"], b""
    errors = check_handoffs(connection, host, guest, 1, transfer)
    errors += check_handoffs(connection, guest, host, minimum_back, transfer)
    dumps = host.dumps("send")
    return errors, dumps[0] if dumps else b""


def phase_battle(binary: Path, root: Path, data: Path, save: bytes, transfer: Transfer) -> list[str]:
    host, guest = Instance(root, "battle-host", data), Instance(root, "battle-guest", data)
    games = find(host.game, "GAMES")
    if games is None:
        games = host.game / "GAMES"
        games.mkdir()
    (games / "NETTEST.GM2").write_bytes(craft_battle(save))
    port = free_port()
    host_steps = multiplayer(LOAD_GAME, 2, 1) + [
        click(6000, FILE_FIRST), click(1000, FILE_OK),
        # Show the route to the guest's hero, then go: the attack.
        click(8000, ATTACK), click(2000, ATTACK),
        click(8000, COMBAT_AUTO), click(20000, RESULT_OK)]
    # Then end the turn whenever it is ours; the hero can always move.
    for _ in range(8):
        host_steps += [click(6500, END_TURN), click(1500, CONFIRM_YES)]
    host_steps.append((5000, "exit"))
    guest_steps = multiplayer(LOAD_GAME, 2, 2) + [click(25000, COMBAT_AUTO)]
    # Auto combat takes effect only on this side's turn: keep asking.
    for _ in range(10):
        guest_steps.append(click(1500, COMBAT_AUTO))
    guest_steps.append(click(3000, RESULT_OK))
    # The guest's hero is gone: ending its turn asks nothing.
    for _ in range(10):
        guest_steps.append(click(6000, END_TURN))
    guest_steps.append((9000, "exit"))
    if not run_pair(binary, host, guest, replay(*host_steps), replay(*guest_steps),
                    ["--port", str(port)], ["--port", str(port), "--join", f"127.0.0.1:{port}"],
                    300):
        return ["battle: an instance failed"]
    errors = check_battles("battle", host, guest, 1)
    errors += check_handoffs("battle", host, guest, 2, transfer)
    errors += check_handoffs("battle", guest, host, 1, transfer)
    return errors


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("binary", type=Path)
    parser.add_argument("--fixed", action="store_true", help="the program is built with HOMM1_FIX_BUGS")
    parser.add_argument("--keep", type=Path, help="run in DIR and keep it")
    args = parser.parse_args()
    data = os.environ.get("HOMM1_DATA")
    if not data:
        print("skipped: needs HOMM1_DATA")
        return 77
    binary = args.binary.resolve()
    transfer = Transfer(args.fixed)
    with tempfile.TemporaryDirectory() as scratch:
        root = args.keep.resolve() if args.keep else Path(scratch)
        root.mkdir(parents=True, exist_ok=True)
        errors, save = phase_new_game(binary, root, Path(data), "network", transfer)
        if save:
            errors += phase_battle(binary, root, Path(data), save, transfer)
        else:
            errors.append("network: the host sent no save")
        for connection in ("direct", "modem"):
            phase_errors, _ = phase_new_game(binary, root, Path(data), connection, transfer)
            errors += phase_errors
        errors += transfer.missing()
        for instance in sorted(root.glob("*/net.trace")):
            print(f"{instance.parent.name}:")
            for line in instance.read_text().splitlines():
                print(f"  {line}")
    if errors:
        for error in errors:
            print(f"FAIL: {error}")
        return 1
    if args.fixed:
        print("ok: both sides agreed at every hand-off and on every battle")
    else:
        print("ok: both sides agreed on every battle; as in the original, "
              f"{transfer.spaces} spaces arrived as other bytes and the end of {transfer.ends} saves "
              "was made up")
    return 0


if __name__ == "__main__":
    sys.exit(main())
