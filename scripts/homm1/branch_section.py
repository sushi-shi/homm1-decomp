"""The "Branches" section that every branch's README has: one drawing, one table.

`homm1 ripple readme` compares the READMEs with it, and `homm1 ripple readme
BRANCH FILE` writes it into FILE. The names and the table's text come from
config/branches.toml. The drawing is here; `DRAWN` lists the steps in it, and a
test holds them against the edges of the graph.
"""

from __future__ import annotations

import re

URL = "https://github.com/sushi-shi/homm1-decomp"
HEADING = "## Branches"
HERE = " (you are here)"
#: The first of these headings that a README has comes after the section.
FOLLOWS = ("## Getting started", "## Contributing", "## License")

#: The exports and merges in the drawing, by the keys of config/branches.toml.
DRAWN = {
    ("decomp", "source"): "export",
    ("decomp", "classic"): "export",
    ("source", "engine"): "merge",
    ("engine", "new-world"): "merge",
    ("engine", "te"): "merge",
    ("new-world", "new-world-te"): "merge",
}
#: Drawn too, but `homm1 ripple` does not carry them: the source that the 1.0
#: reconstruction exports itself, and the release each reconstruction began from.
GENERATED = ("win95-1.0", "source-win95-1.0")
RELEASES = ("win95-1.0", "win95-1.1", "win95-1.2", "decomp")


def across(left: str, right: str, column: int, word: str = "") -> str:
    """`left` joined to `right`, which starts at `column`, by an arrow."""
    dashes = column - len(left) - 3
    label = f" {word} " if word else ""
    before = (dashes - len(label)) // 2
    return f"{left} {'-' * before}{label}{'-' * (dashes - len(label) - before)}> {right}"


def drawing(graph, here: str) -> str:
    def name(key: str) -> str:
        return graph.branches[key].ref + (HERE if key == here else "")

    releases = " " * 41
    return "\n".join([
        across(name("win95-1.0"), name("win95-1.1"), 37),
        "    |                                    |",
        "    | export                             v",
        "    v                                " + name("win95-1.2"),
        f"{name('source-win95-1.0'):<41}|",
        releases + "v",
        " " * 37 + name("decomp"),
        releases + "|",
        "                 +-----------------------+---------+",
        "                 | export                          | export",
        "                 v                                 v",
        f"{' ' * 9 + name('source'):<43}{name('classic')}",
        "                 |",
        "                 | merge",
        "                 v",
        across(" " * 9 + name("engine"), name("te"), 57, "merge"),
        "                 |",
        "                 | merge",
        "                 v",
        across(" " * 12 + name("new-world"), name("new-world-te"), 57, "merge"),
    ])


def section(graph, here: str) -> str:
    rows = []
    for branch in graph.branches.values():
        name = f"`{branch.ref}`"
        if branch.key != here:
            name = f"[{name}]({URL}/tree/{branch.ref})"
        rows.append(f"| {name} | {branch.about} |")
    return "\n".join([
        HEADING, "", "```text", drawing(graph, here), "```", "",
        "An `export` generates a branch, so nothing is changed there by hand. A `merge`",
        "carries every change on. An arrow without a word leads to the next release, whose",
        "reconstruction began from the one before.",
        f"[How changes move between branches]({URL}/blob/decomp-buka-2003/docs/tooling/ripple.md)",
        "", "| Branch | Contents |", "| --- | --- |", *rows, ""]) + "\n"


def found(readme: str) -> str | None:
    """The section as `readme` has it."""
    match = re.search(rf"^{HEADING}\n.*?(?=^## |\Z)", readme, re.M | re.S)
    return match.group(0) if match else None


def applied(readme: str, text: str) -> str:
    """`readme` with the section `text`, in its place or before the next heading."""
    old = found(readme)
    if old is not None:
        return readme.replace(old, text)
    for heading in FOLLOWS:
        if f"\n{heading}\n" in readme:
            return readme.replace(f"\n{heading}\n", f"\n{text}{heading}\n", 1)
    raise ValueError(f"no {' or '.join(FOLLOWS)} to put the section before")
