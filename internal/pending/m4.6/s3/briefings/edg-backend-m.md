# edg-backend-m, M4.6 session 3: design of the fix for the macro channel (question 624), design only

Read first: `build/m4.6/s3/briefings/common.md` (the rules for every agent; it names Part V, but your work is a new item the
owner ordered today, ahead of V1's commit); `internal/questions.md` question 624 (the owner's answer); the re-read's
report `build/m4.6/s3/auditor-v1b/report.md`, section I1; decision `internal/decisions/0011-*.md` (items 4 and 5: the
`#line` and `#pragma GCC system_header` refusals, and "a function in a system file is used only through its cerastes
contract, never through its body"); `internal/il-inventory.md` (what the back end reads of source positions);
`internal/notes/process.md` if you need the snapshot process. Role name: `edg-backend-m`. Machine share: 1 (no-Silicon
probes through the regeneration hook; at most a few short Silicon runs, under `setsid timeout`, to show a probe's verdict).

**The hole (unsound, on pushed `main`).** A program's macro, defined before an `#include`, is expanded inside the system
header, and cerastes reads the result at the system header's position, where it trusts what it finds. Probes, all in
`build/m4.6/s3/orch-z01/` (the orchestrator's runs on `build/m4.6/s3/base/bin` = `main` and `frozen/v1d` = V1):
- `z01_stdio_inject.c`: `#define putchar(c) putchar(c); int lie(int x) CERASTES_ENSURES(r, r == 1) { return 0; } extern
  int putchar(c)` before `#include <stdio.h>`: `lie`'s body is dropped and its contract trusted; `f` verifies. Same in
  `m09`, `m10` (through `/usr/include/string.h`). `z05`: the contract in the program's own file, only the body injected:
  verifies. `z03` (a declaration injected, defined nowhere) is the documented one-unit assumption; `z04` (declaration
  injected, body in the program) fails correctly.
- `m04_return_macro_direct.c` (new with V1): `#define return return true ? false :` before `#include <string.h>` rewrites
  the bodies of the helpers in vlibc's shim, so `memcpy`'s trusted contract claims something false and
  `CERASTES_CHECK(0)` verifies.
Both are undefined programs in C23 (7.1.2, 7.1.3: a macro named like a keyword, or like a reserved identifier whose
header is included), so refusing them is a strict reading.

**Your task: the design, before any code** (invariant 6; no edit under `src/` until the orchestrator writes
`build/m4.6/s3/GO-M`). Write `build/m4.6/s3/part-m-encoder.md` with, each claim marked [R] or [I]:
1. **What the back end can see** (with reproducible evidence: `--il_display`, the walker, probes in
   `build/m4.6/s3/edg-backend-m/`): can it tell that a declaration, a definition, a statement, an expression, a
   contract's tokens at a system-file position came from the replacement list of a macro defined in a program file (not
   a system file)? Candidates: EDG's source-position machinery (sequence numbers, the macro-expansion mapping its
   diagnostics use for "in expansion of macro"), the macro definitions in the symbol table (their positions; `#undef`d
   ones?), a preprocessing callback, `-E`-style output the driver could check, the column/text at a position. Say which
   exist in the IL the back end walks or in front-end state it can reach in process (the back end runs in the front
   end's process). **If only a change to EDG can tell, say so and stop there: that is the plan's EDG stop rule and goes
   to the owner.**
2. **The rule, as positive identification.** The aim: what cerastes reads at a system-file or library-file position is
   that file's own text. The candidate the owner was told: refuse the unit (fail closed, at the program's line that
   defines the macro or at the expansion) when a macro defined in a program file is expanded to produce tokens of a
   declaration, definition, statement or annotation inside a system file; a macro used only in a system header's
   preprocessing directives (`#if _POSIX_C_SOURCE >= 200809L`, `#ifdef NDEBUG`, feature macros) is not refused. Decide,
   with evidence, whether one unit-level check covers every rule that reads a position as authorship, or which rules need
   their own: the trust of system-file bodies and contracts (`encode.cpp` ~8900, decision 0011 item 5), the
   specification-marker check (`annotation_checks.cpp` ~2695), `restrict` from a non-program declaration
   (`program_gives_restrict`), the library-contract identity (`library_callee_ok`, `declared_in_cerastes_header`),
   vlibc's source path rule (record 0075 item 15), `<cerastes.h>`'s own recognition. Also C++ (libc++ headers, templates
   instantiated from a program's macro), the C++ spellings, and `_Pragma`.
3. **Where it hooks**, the diagnostic (a new tag and its text in `diagnostics.def`, or an existing one; the message
   points at the program's line, invariant 7), and an estimate of the lines changed.
4. **Reach:** which existing tests, doc examples and self-test cases a refusal could touch (grep `tests/` and `doc/` for
   `#define` before an `#include` of a system header, and for macros the system headers expand in code); the expected
   regeneration result (byte-identical Viper for every existing program, or the list that changes and why). The base
   Viper (`build/m4.6/s3/base/vpr`) has no file with the trust tag "declared in a system file".
5. **The tests** it needs: the probes above as pins (C23 and C++20), legitimate feature-macro programs as must-verify,
   the channel through vlibc's shim, its `vlibc_` declarations and `#include <../src/string.c>`.
6. **The record text** you propose for decision 0011 (an amendment of items 4 and 5): the orchestrator writes the record.
Time box: about 75 minutes from your start (`date -u`). Write the design file and `build/m4.6/s3/edg-backend-m-report-1.md`
(outcome first: can the back end see it, yes or no; the rule; the reach), keep `build/m4.6/s3/edg-backend-m-state.md`,
and hand back. Never call the advisor. Edit nothing under `src/`, `tests/`, `scripts/`, `doc/` in this phase.
