# HoMM1 Buka 2003 reconstruction

Byte-matching C++ reconstruction of the Buka 2003 Windows `HEROES.EXE` and
its scenario editor `EDITOR.EXE` (`config/retail/targets.json`), built with
the pinned Visual C++ 6.0 SP5 toolchain. Retail bytes are the authority. The
reconstruction is complete: every function of both programs matches, and both
link byte-identical to retail. Changes must keep it that way.

**Target MAX, not CUR (standing rule).** The score goal is each function's MAX for its current source. A CUR dip on a function whose own source did not change (TU state, handle or register tie-breaks caused by edits elsewhere) is expected noise: do not chase it, do not block a push on it, and never add declarations or other source just to steer it back; name it in the commit message and move on. Only a source edit that lowers a function's own MAX needs a justification.

## Build and gates

- Work inside `nix develop .#build`. Run `homm1 build` after any source,
  claim, config or tooling change.
- Every commit keeps `homm1 compare --baseline` at 100% and `homm1 build
  verify` passing. `homm1 link` builds the candidate executable; never use
  `/FORCE`.
- `homm1 build verify` includes `homm1 verify behaviour`, the game-behaviour
  tests ([workflow](docs/workflow.md#game-behaviour-gate)). Their expected
  outputs are snapshots of retail behaviour, so change one only on purpose.
- The README status block is generated (`homm1 verify readme`); never edit
  it by hand. `homm1 verify bank` updates the score ledger.

## Source rules

- Ordinary C++ with real types. No decompiler output, byte blobs, naked
  assembly, dummy bodies, address masking, pragmas, or helpers that only hide
  a cast (`IDX`-style); enum-indexed data uses the typed enum wrappers.
- Data identities, types and initializers come from retail bytes and their
  code users.
- Compiler profiles live in `config/units.toml`; changing one needs
  retail-backed evidence.
- Comments describe behaviour, not how a match was achieved. Keep cast
  reasons, `VA`/`DATA` annotations and `#line` directives (they pin retail
  assertion line numbers).
- Layout-fitted spellings (globals' .bss order, locals' /Od slots) use
  `#define clean storage` aliases; generated branches resolve them.
- Repository text is self-contained: no references to other projects.

## Layout

| Path | Contents |
| --- | --- |
| `src/BASE`, `src/SOURCE`, `src/EDITOR`, `include/` | reconstructed source and headers |
| `vendor/` | third-party code (Audiere, Miles, LZHUF) |
| `config/`, `config/retail/` | build contracts; retail facts |
| `scripts/homm1/` | tooling; keep `homm1.core.usage.logged` on entry points (`homm1 audit usage`) |
| `tools/` | Rust tools |
| `docs/`, `docs/patterns/` | reference docs; measured compiler mechanisms |
| `build/` (ignored) | retail images, toolchains, Wine prefixes, generated files |

## Shared game sources

Choose the first branch that owns the change.

- `decomp-buka-2003` (this branch) owns the reconstruction, its evidence, the
  matching tools and the exporter. Both programs stay byte-exact. Bring a
  reconstruction or exporter fix found downstream back here first.
- `source-buka-2003` is generated with `homm1 ripple export`, and
  `classic-buka-2003`, the same code with the Russian text written out in it,
  with `homm1 ripple export classic`. Never edit them by hand. Nothing merges
  the second. The first is the repository's default branch, so a plain clone and
  a new pull request land there: check out, and target, the branch that owns the
  change.
- `engine-buka-2003` takes small, hand-written C++ improvements: clearer types,
  safer interfaces, simpler control flow. Machine code may change. Keep the
  original behaviour, bugs included, and the save, map and network formats.
  Put a bug fix inside `#if HOMM1_FIX_BUGS`, which is off by default, and check
  both settings.
- `new-world` owns large refactors and the native versions for Linux, Windows
  and the browser. It keeps the original gameplay; its
  `docs/port/divergences.md` lists where it must differ.
- `engine-te` and `new-world-te` are the Tournament Edition on the engine and
  on New World. The edition's own rules and fixes belong there, on both.

[config/branches.toml](config/branches.toml) describes the steps between
them and [`homm1 ripple`](docs/tooling/ripple.md) takes them, with the
[ripple skill](.agents/skills/ripple/SKILL.md). Run `export`, `merge engine`,
then `merge new-world`; publish each step before the next. Keep downstream
edits when resolving a merge. A published engine change only needs the merges
below it.

Every README has the same drawing and table of the branches. Write them with
`homm1 ripple readme` ([guide](docs/tooling/ripple.md#readme)), not by hand.

The Win95 1.0, 1.1 and 1.2 branches are earlier editions with their own
scores. Nothing is carried to them.

## Skills

`.agents/skills/` (linked from `.claude/skills`): `matcher` for
reconstruction, `wall-identifier` for diagnosing a non-matching function,
`holista` for helper recovery, `permute` for compiler-state experiments,
`era-review` for reading the source as its original authors, `ripple` for
carrying a change through the branches.
