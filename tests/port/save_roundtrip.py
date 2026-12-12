#!/usr/bin/env python3
"""Loads the shipped saved game in the real program and saves it again.

    save_roundtrip.py HEROES_BINARY [--disk-full]

With --disk-full the temporary save points to /dev/full. The game must keep\nrunning after reporting the error and leave the old save intact.\n\nNeeds $HOMM1_DATA (the game folder); without it the test is
skipped (exit 77). The game folder is copied to a temporary folder first.
A script of clicks (HOMM1_INPUT_REPLAY) opens the load screen, loads
GAMES\\________.GM1, opens the file options and saves over it. The new file
must equal the shipped one byte for byte except the 17-byte save-name field
(offset 207), which holds the name of the file the game saved to.
"""
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

NAME_OFFSET = 207
NAME_SIZE = 0x11
SAVE = "________.GM1"

# Load the first save, open file options and save over the same slot.
CLICKS = [(3000, 497, 170), (1500, 497, 104), (2000, 468, 63), (1000, 392, 305),
          (4500, 604, 378), (2000, 252, 140), (2000, 243, 330)]


def run(binary: Path, root: Path, shot: Path | None = None) -> None:
    # Allow extra time for the message box on a full disk.
    scale = 2 if shot else 1
    actions = [f"{'+' if i else ''}{delay * scale} click {x} {y}"
               for i, (delay, x, y) in enumerate(CLICKS)]
    if shot:
        actions += ["+6000 key return", f"+4000 shot {shot}", "+1000 exit"]
    else:
        actions.append("+2000 exit")
    replay = root.parent / "save.replay"
    replay.write_text("\n".join(actions) + "\n")
    environment = dict(os.environ, HOMM1_DATA=str(root), HOMM1_INPUT_REPLAY=str(replay),
                       HOMM1_NO_DIALOGS="1", SDL_AUDIO_DRIVER="dummy", SDL_VIDEODRIVER="dummy",
                       HOMM1_CONFIG=str(root.parent / "config"))
    subprocess.run([str(binary), "/I0"], env=environment, cwd=root.parent,
                   timeout=300, check=True)


def main() -> int:
    binary = Path(sys.argv[1]).resolve()
    disk_full = "--disk-full" in sys.argv[2:]
    if disk_full and not Path("/dev/full").exists():
        print("skipped: needs /dev/full")
        return 77
    data = os.environ.get("HOMM1_DATA")
    if not data:
        print("skipped: needs HOMM1_DATA")
        return 77
    with tempfile.TemporaryDirectory() as scratch:
        root = Path(scratch) / "game"
        shutil.copytree(data, root, ignore=shutil.ignore_patterns("*.exe", "*.EXE", "*.dll", "*.DLL"))
        games = next(p for p in root.iterdir() if p.name.upper() == "GAMES")
        save = next(p for p in games.iterdir() if p.name.upper() == SAVE)
        original = save.read_bytes()
        if disk_full:
            save.with_name(save.name + ".partial").symlink_to("/dev/full")
            shot = root.parent / "after.bmp"
            run(binary, root, shot)
            if not shot.exists() or save.read_bytes() != original:
                print("the game stopped or the old save changed after a failed write")
                return 1
            return 0
        run(binary, root)
        saved = save.read_bytes()
    if len(saved) != len(original):
        print(f"size {len(saved)} differs from the shipped {len(original)}")
        return 1
    differences = [i for i in range(len(saved)) if saved[i] != original[i]
                   and not NAME_OFFSET <= i < NAME_OFFSET + NAME_SIZE]
    if differences:
        print(f"{len(differences)} bytes differ, first at offset {differences[0]}")
        return 1
    print(f"ok: {SAVE} saved again is identical outside its name field ({len(saved)} bytes)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
