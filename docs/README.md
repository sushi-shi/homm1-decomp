# Project documentation

- [Matching workflow](tooling.md), [build system](build-system.md),
  [the scenario editor image](editor.md),
  [command map](tooling-map.md), [repository workflow](workflow.md).
- [Maintained Win95 1.2 branch](https://github.com/sushi-shi/homm1-decomp/tree/decomp-win95-1.2).
- [Version lineage](versions/README.md): [Win95 1.1](versions/win95-1.1.md),
  [Win95 1.2](versions/win95-1.2.md), [Buka 2003](versions/buka-2003.md).
- [Compiler and toolchain](compiler.md), [other builds](builds.md),
  [candidate linking](linker-flags.md),
  [candidate-image checks](image-diff.md), [playing the build](play.md),
  [generated source branches](clean-source.md),
  [changes between branches](tooling/ripple.md).
- [Score tracking](match-status.md), [permutation](permuter.md),
  [compiler patterns](patterns/INDEX.md), per-unit
  [equivalence surveys](equivalence/) of non-exact functions.
- [Cleanliness](cleanliness-metrics.md), [source markers](comment-markers.md),
  [constants](constants.md), [enum reuse](enum-reuse.md), [clangd](clangd.md).
- [Script maintenance](../scripts/README.md),
  [Rust tools and the LZHUF port](../tools/README.md).

Retail facts live in `config/retail`, build contracts in `config`, generated
state in `build`, and reusable compiler mechanisms in `docs/patterns`.
