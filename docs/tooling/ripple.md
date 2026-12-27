# Carrying changes between branches: `homm1 ripple`

## Where changes start

| Change | Branch |
| --- | --- |
| Correct the reconstruction, recover a name, improve the matching tools or fix the export | `decomp-buka-2003` |
| Improve the C++ in small steps: clearer types, safer interfaces, simpler control flow, an optional bug fix | `engine-buka-2003` |
| Reorganize whole subsystems, or work on the Linux, Windows and browser versions | `new-world` |
| Change what the Tournament Edition does | `engine-te`, then the same change on `new-world-te` |

`source-buka-2003` and `classic-buka-2003` are generated and take no changes of
their own. `source-buka-2003` is still the repository's default branch: GitHub
shows it first, a plain `git clone` checks it out, and a new pull request points
at it until you choose the branch from the table.

**Engine keeps the game compatible.** Changes are small and hand-written. A
stronger type or a simpler loop may change the machine code, but a saved game
or a map must still load, two programs must still play each other over the
network, and the same inputs must give the same result. Keep the number and
order of random draws. A bug fix goes inside `#if HOMM1_FIX_BUGS`, which is off
by default, and into the branch's `docs/optional-fixes.md`; check both settings.

**New World keeps the original gameplay.** It has the native versions and the
large refactors. The same switch turns on the optional fixes. What it has to
correct to run at all, such as a read outside a table, it always corrects, and
its `docs/port/divergences.md` says how and why.

```text
decomp --export--> source --merge--> engine --merge--> new-world
   |                                   |                  |
   +--report--> Win95 1.0, 1.1, 1.2    +--merge--> te     +--merge--> new-world-te
   +--export--> classic
```

[config/branches.toml](../../config/branches.toml) defines each step. The
[ripple skill](../../.agents/skills/ripple/SKILL.md) has the short procedure.

```sh
homm1 ripple status --fetch
homm1 ripple export --push              # decomp to source
homm1 ripple export classic --push      # decomp to the source with its text
homm1 ripple merge engine --push        # source to engine
homm1 ripple merge new-world --push     # engine to New World
homm1 ripple merge te --push            # engine to the Tournament Edition
homm1 ripple merge new-world-te --push  # New World to its Tournament Edition
homm1 ripple status --fetch
```

Run these in a checkout of `decomp-buka-2003`. Without `--push` a command
works on local branches only. Start at the branch that owns the change: an
edit already published on engine only needs the merges below it.

## Branches that were renamed

In December 2026 the hand-edited branches took these names:

| Before | Now |
| --- | --- |
| `port` | `new-world` |
| `source-te` | `engine-te` |
| `port-te` | `new-world-te` |

`engine-buka-2003` is new, between source and `new-world`. To move a local
branch with its commits:

```sh
git fetch origin --prune
git branch -m port new-world
git branch --set-upstream-to=origin/new-world new-world
```

GitHub sends old web links to the new name. Git and Nix do not follow a
rename: change `github:sushi-shi/homm1-decomp/port` in a flake to
`github:sushi-shi/homm1-decomp/new-world`.

## The graph

`[branch.KEY]` gives a branch its `ref`, or `planned = true` until it exists.
`[[edge]]` joins two branches with a `kind`:

| Kind | Edges | The downstream branch takes upstream's work by |
| --- | --- | --- |
| `export` | decomp -> source, decomp -> classic | `homm1 clean --verify --publish`: one generated commit on top of the last, recording `Source-Commit: <decomp commit>` ([clean source](../clean-source.md#publication)). The edge's `variant` says which tree. |
| `merge` | source -> engine -> new-world, engine -> te, new-world -> new-world-te | a Git merge of the upstream tip that keeps the downstream edits |
| `none` | decomp -- Win95 1.0, 1.1 and 1.2, te -- new-world-te | nothing; `status` reports it |

A merge edge lists the files that describe a branch as `own`: the downstream
branch keeps its version of them ([merge](#merge)). An export or merge edge
lists its checks. Each is a command that must succeed
in a fresh checkout of the result:

```toml
[[edge.check]]
name = "English game and editor"
run = ["nix", "develop", "-c", "python3", "build.py", "--target", "all", "--locale", "en"]
```

A check runs as from a fresh shell: only `HOME`, `USER`, the locale, `TERM`,
`TZ` and Nix's own variables pass through, and `PATH` without its `/nix/store`
entries. The build shell's toolchain, Wine
prefix and variables cannot stand in for the ones of the checked flake.

## status

```sh
homm1 ripple status [--fetch] [--json]
```

`--fetch` first updates the remote-tracking refs of every configured branch
that exists on `origin`. The branch table compares each local branch with
`origin`. The edges are judged on the newer of the two (local when they
diverged), so an export made locally and not pushed shows as level on its edge
and as `ahead of origin (not pushed)` in the table.

- **export:** the decomp commit the source tip records against decomp's tip,
  with the number of commits between. When local source differs from
  `origin`'s, a second line says what the pushed one records.
- **merge:** level when the downstream branch contains the upstream tip.
  Otherwise the number of upstream commits it lacks, or that the two share no
  history.
- **none:** where the two last shared history, or the commit a generated
  branch records, and how far upstream has moved since. It never counts as
  behind.

Exit 0 when every edge is level and no local branch is ahead of `origin`, 1
when something is behind or not pushed, 2 on an error.

A new export first shows `source -> engine` as `BEHIND`. After the engine
merge, the edges below engine show `BEHIND` until they are merged in turn.

## export

```sh
homm1 ripple export [BRANCH] [--push] [--fetch]
```

`BRANCH` is `source`, the default, or `classic`. The steps are written for
`source`; `classic` takes the same ones for `classic-buka-2003`, the same code
with the Russian text written out in it. Nothing is merged from that branch, so
it can wait until source has gone out.

Run it in `nix develop .#build`, in a checkout of `decomp-buka-2003` itself
with nothing uncommitted. The toolchain and both retail executables must be
installed (`homm1 toolchain install`, `homm1 init --exe ... --editor-exe
...`). It:

1. with `--push`, fetches both branches and refuses when the decomp commit is
   not on `origin` yet. It also refuses when local source and `origin`'s have
   diverged. A missing or older local source branch first moves to
   `origin`'s;
2. runs `homm1 clean --verify --publish source-buka-2003` into
   `build/ripple/export-<time>/tree`. The
   [verification](../clean-source.md#verification) is what proves the
   generated code: with the assertion lines kept, the tree must reproduce every
   object and both linked programs, link times aside. Only then is the commit
   added;
3. clones the source branch into `build/ripple/export-<time>/clone` and builds
   the game and the editor there in Russian and in English (`classic` has only
   Russian);
4. on success removes the run folder and, with `--push`, pushes the source
   branch as a fast-forward. On a failed check it puts the local source branch
   back, keeps the clone for inspection and exits 1.

The published source does not link to the retail bytes by itself: its
assertions carry their own line numbers and its locals their readable names
([clean source](../clean-source.md#verification)). That is why the byte check
is part of the export and the clone is only built.

Output goes to the terminal and the check log to
`build/ripple/export-<time>.log`. One language takes one to two minutes to
build. On a shared machine, start the command with `nice -n 19`.

## merge

```sh
homm1 ripple merge BRANCH [--push] [--fetch]
```

`BRANCH` is the short key (`engine`, `new-world`, `te`, `new-world-te`) or the
full name. The command takes one step: it checks the branch out at
`build/ripple/merge-<key>`, merges its upstream's tip and runs the checks:

| Branch | Checks |
| --- | --- |
| `engine-buka-2003`, `engine-te` | the text catalog; the game and the editor with Visual C++ 6, in Russian and in English, and again with the other setting of the optional fixes |
| `new-world`, `new-world-te` | the text catalog; `nix flake check` (Linux with its tests, with both settings of the optional fixes and with sanitizers; Windows with its tests; the launcher); the browser build; the game and the editor with Visual C++ 6 |

The engine's checks take about four minutes. New World's took seven with four
cores. `nice` does not reach the builds that the Nix daemon runs, so on a shared
machine bound them with `NIX_CONFIG`:

```sh
NIX_CONFIG=$'max-jobs = 1\ncores = 4' nice -n 19 homm1 ripple merge new-world
```

The command creates the local branch from `origin`'s or fast-forwards it. It
refuses branches that diverged from `origin`, share no history with their
upstream or are checked out elsewhere. With `--push` the upstream must already
be on `origin`; the push is a fast-forward, made only after the checks passed.

- **Conflict.** Resolve the files in the reported checkout, run `git commit`
  there and repeat the command, which then runs the checks. Keep the intent of
  both sides. If source corrects a comparison that engine has moved into a
  helper, make the correction in that helper.
- **Files that describe a branch.** `README.md` and `AGENTS.md` are listed as
  `own` on every merge edge: the receiving branch keeps its version, also where
  Git would combine the two without a conflict. The command says when the
  upstream changed one of them. Carry over by hand what applies. After a merge
  made without this command, run `git checkout HEAD -- README.md AGENTS.md`
  before `git commit`.
- **Renames.** A renaming pass on decomp also reaches code that only the
  downstream branch has, where Git sees no conflict. On `new-world` that is
  `src/PORT`, `src/PLATFORM`, the record codecs, the `*Host.h` headers and the
  tests. List the identifiers the old upstream has and the new one lacks, and
  look for them in the merged tree. `config/reviews/naming-*.tsv` lists the
  renames of parameters and locals. The build finds the rest.
- **Failed check.** The merge stays local, checked out where it is. Correct
  the problem on the branch that owns it and run the step again.

## readme

Every branch's README has the same first section, "Branches": a drawing of all
branches with "(you are here)" beside its own, and a table.
`scripts/homm1/branch_section.py` makes it from
[config/branches.toml](../../config/branches.toml).

```sh
homm1 ripple readme                             # which README differs
homm1 ripple readme new-world /path/README.md   # write the section into a file
```

After a change to a branch's name, description or place in the drawing, write
the section into the README of every branch, and into
`scripts/homm1/clean/template/source/README.md` and
`scripts/homm1/clean/template/classic/README.md` for the generated ones.

## The Tournament Edition

`engine-te` has the edition as source changes for the Windows programs, and
`new-world-te` has it on the native game. Both merge their upstream with this
tool. The edition's own changes do not travel by merge: each is made on
`engine-te` and applied again on `new-world-te`, where the native code may
need more. `docs/te` on either branch describes the changes.

## How the branches were joined

Until 2026-12-12 every export was a new root commit, and `new-world` (then
`port`) and `engine-te` (then `source-te`) merged each with a hand-picked base.
The last three exports are `a5004479a`, `69b18ab2d` and `fff0f1429`. Both
branches contain the first two.

`engine-buka-2003` starts with a merge commit whose parents are `69b18ab2d` and
`fff0f1429` and whose tree is that of `fff0f1429`. It gives the next merges an
ordinary base in both directions, so no published branch had to be rewritten.
Later exports go on top of `fff0f1429`.

## Tests

`scripts/homm1/test_ripple.py` builds temporary repositories with a local bare
repository as `origin`. The verification and every check are stubs, so nothing
compiles and nothing goes to the network:

```sh
PYTHONPATH=scripts python3 -m unittest homm1.test_ripple
```
