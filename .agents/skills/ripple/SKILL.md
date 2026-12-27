---
name: ripple
description: Carry reconstruction, engine, New World or Tournament Edition changes through the repository's branches with `homm1 ripple` and report what is behind. Use after landing a change, when publishing or exporting, when asked whether the branches are in step, or when a fix turns up downstream.
---

# Ripple a change outward

[config/branches.toml](../../../config/branches.toml) defines the branches and
checks. [The tool guide](../../../docs/tooling/ripple.md) explains every step.

```text
decomp --export--> source --merge--> engine --merge--> new-world
   +--export--> classic                +--merge--> te     +--merge--> new-world-te
```

Start a reconstruction, matching tool or export fix on `decomp-buka-2003`.
Small C++ improvements go to `engine-buka-2003`, large refactors and the native
versions to `new-world`. Both keep the original behaviour and formats. What the
Tournament Edition does belongs to `engine-te`, and again to `new-world-te`.
Send a fix found downstream to the first branch that has the mistake.

## Order

1. Run `homm1 ripple status --fetch` in a checkout of `decomp-buka-2003`.
2. Publish the change on the branch that owns it.
3. Take the steps below that branch in order: `export`, `merge engine`,
   `merge new-world`, `merge te`, `merge new-world-te`, and `export classic`.
   Each step needs its upstream pushed before `--push`.
4. Finish with `homm1 ripple status --fetch`. It exits 0 when every branch is
   level.

Pushing publishes. Leave out `--push` unless the user asked for it.

## Source (export)

In `nix develop .#build`, in a clean checkout of `decomp-buka-2003` itself,
with both retail executables staged:

```sh
nice -n 19 homm1 ripple export          # verify, commit locally, build a fresh clone
nice -n 19 homm1 ripple export --push   # the same, then a fast-forward push
nice -n 19 homm1 ripple export classic  # the same for classic-buka-2003
```

`homm1 clean --verify` proves the generated code against the matching build
before the commit exists. The fresh clone then has to build the game and the
editor in Russian and in English. On a failure the local source branch is put
back and the clone stays under `build/ripple/export-*/clone`. Find the cause,
fix it in the reconstruction or in `scripts/homm1/clean` on decomp, and export
again.

## Hand-edited branches (merges)

```sh
homm1 ripple merge engine --push
homm1 ripple merge new-world --push
homm1 ripple merge te --push
homm1 ripple merge new-world-te --push
```

On a conflict, keep the intent of both changes: adapt the incoming fix to the
hand-edited code in `build/ripple/merge-<key>`. The command keeps the branch's
own `README.md` and `AGENTS.md` and says when the upstream changed one: look
whether the change applies there too. Then look for old names in code only that
branch has, commit there and repeat the same command for the checks and the
push.
Never replace a branch with the exported tree.

## Never

- Edit or commit to `source-buka-2003` or `classic-buka-2003` by hand.
- Force-push a branch of the graph, or push one around `homm1 ripple` before
  its checks have run.
- Carry anything to the Win95 branches; report them.

## Report

Per edge: what moved from which commit to which (pushed or local), the checks
that ran and their result, and what is still behind and why. End with the last
`homm1 ripple status` output.
