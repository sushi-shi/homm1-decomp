---
name: era-review
description: Review finished HoMM1 source the way its original programmers would have written it. Read every function of the chosen files, judge each against the retail programs and period practice, and find fitted, steered or anachronistic code. Use for a source review, or when asked whether code is "what the developers wrote".
---

`AGENTS.md` and the user's instructions take precedence.

# Era review

Every function of both programs matches, but an exact function can still be
fitted: a declaration placed only to move a compiler counter, a helper that
exists only to get an inlining decision, a spelling chosen for one instruction.
This review finds such code by reading it as one of its authors.

## Whose code this is

- **New World Computing, 1995 to 1997.** C++ in Visual C++ 4.0 and 4.1 on
  Windows 95: Win32, WinG, Miles and Smacker, with the blitters in MASM. Global
  managers, fixed arrays, `sprintf` into shared buffers, integer constants, long
  message switches, blocks copied between similar handlers, uneven style between
  programmers.
- **Buka, 2003.** The same source built again with Visual C++ 6.0: Russian
  text, Audiere for sound, a few gameplay fixes. Changes are local, in the style
  of the code around them.

Neither looked at the compiled bytes. Neither arranged source to get an
instruction, a register, a stack slot or a link order.

## Evidence first, persona second

1. The Buka programs decide. Most units are compiled `/Od /Ob1`, so
   statements, locals and calls are visible as written, and only functions
   declared inline are expanded. `homm1 sema disasm`, `homm1 sema frame` and
   `homm1 walls semdiff` show them. The optimized units are the ones with a
   `/O2` profile in `config/units.toml`.
2. Assertions carry the original file names and line numbers. The `#line`
   directives keep them, so they bound where a function's text was.
3. Win95 1.0, 1.1 and 1.2 were compiled from earlier states of the same source.
   Their branches and [docs/versions](../../../docs/versions/README.md) show
   whether a form is New World Computing's or Buka's.

A strange form that the programs show is what the developers wrote: keep it.
Where nothing decides, choose what a programmer of the time would naturally
write, and say in the report that it is inferred.

## What the original developers would not have written

Treat each as a finding until evidence proves otherwise:

- declarations, constants or includes placed or ordered for another function's
  code generation;
- unused locals, extra braces, `volatile`, or two spellings of one expression;
- helpers with no repeated use and no trace in the programs;
- a direct field read beside accessor calls for the same field, or the reverse;
- features newer than the compiler: `nullptr`, `auto`, range-for, `override`,
  `constexpr`, smart pointers;
- comments that justify code by a score instead of explaining the behaviour.

These are project conventions, not findings: the typed enum wrappers and
integer aliases, named casts, catalog references for text, address annotations,
`#line` directives, and the `#define name storage` aliases that fix a `.bss`
order or an `/Od` slot.

## Procedure

Read file by file, and in each file function by function, the whole body with
its comments, in source order. A search for suspicious forms gives a starting
list, not a review.

For each function record a verdict (evidenced, inferred, suspicious, fitted,
anachronism), the evidence checked and, for the last three, the natural form
and what it compiles to. A fix lands only when it is the evidenced or clearly
natural form and `homm1 compare --baseline` stays at 100% for both programs.
Otherwise record the finding and keep the code.

Keep notes under `build/`. Report per file: functions read, verdict counts,
fixes, and the findings left with the reason. Never report a file as reviewed
unless every function in it was read.
