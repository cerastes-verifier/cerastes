# Soundness audit B: M4.6 Part B, the string atoms (record 0075 items 3 to 7), one full round, 120 minutes

You are the soundness-auditor of cerastes M4.6 session 2 (record 0075 "Chars and strings",
`internal/decisions/0075-chars-and-strings.md`; plan `.claude/plans/m4-6-chars-and-strings.md` §4 "Part B"). You read
and probe; you never edit any repository file, and you never call the advisor. Put your full report in your hand-back
(the orchestrator saves it to `build/m4.6/s2/auditor-report-3.md`). Start with one line: PASS, or BLOCKING with the
count.

**What to read.**
- The diff: `git diff refs/tmp/m4.6-s2-a2 refs/tmp/m4.6-s2-b1 -- src include internal/encoding.md` in
  `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6` (about 2,200 lines: `encode.cpp` readers, the
  call's argument shapes, `fold_constant_conversion`; `vir.h`/`vir.cpp` (`StrLen`, `string_atom`, `StrArg`);
  `check.cpp` S1 to S10; `lower.cpp` (the ghost formal, the rows, the call's ghost); `prelude.cpp` (`str_fz_schar`,
  `str_fz_uchar`); `emit.cpp` (an `Assign` with a check); `selftest_cases66.inc`). The audit worktree
  `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s2/audit-b` is checked out at
  `refs/tmp/m4.6-s2-b1` (`839235fe`), with the frozen b1 binaries in its `build/` (`cerastes` sha256 1f5a3287…) and
  its own `build/env.sh`; Part B's tests are in it (`tests/memory/str_*.c`, `tests/memory/negative/str_*.c`, as
  written, not yet run through the harness).
- The rule text: record 0075 items 3 to 7 (as amended), "Not built"; the agreed design `build/m4.6/s2/part-b-vir.md`
  (§3: the exact Viper; G1, G2) and `build/m4.6/s2/part-b-encoder.md`; the orchestrator's decisions
  `build/m4.6/s2/briefings/part-b-build.md` (they win over the design files: `cerastes_strlen` as an ordinary term in
  item 4's clauses; row P; case (ii)'s ghost from the bound pointer; the bound row NEW-L1 as a `requires` row);
  the build reports `il-analyst-b3-report-1.md` and `edg-backend-b3-report-1.md` (probes, the four tests).
- The Viper target the spike verified: `internal/pending/m4.5f3/planning/spike-str.md` "S2a", "S2a+",
  "Cross-cutting findings".

**What to decide** (the plan's Audit B; in this order; stop at the time box and say what you did not read):
1. **The ghost is the first zero** in every case of item 6 Part B builds ((ii) own parameter and offsets, (iii) a
   local, global and `static` array and a range parameter, with offsets, (iv) a pointer local, never assigned or a
   walking copy): a caller that knows a later zero, a zero before the offset, an array holding two strings, an alias
   written between the argument's evaluation and the call (G2: one state). G1 claims every row of the callee's atom
   and `str_fz`'s precondition is exhaled at the call with whatever ghost is supplied, so a mis-identified root only
   fails: check it in `lower.cpp`, including the walking copy (the encoder keeps a root across `q++`, `q += i` steps).
2. **Vacuity** of each atom (read, owned; `requires` and `ensures`): no contradictory row; `assert false` after the
   prologue fails.
3. **The bound row** (`0 <= sl && sl + 1 <= SIZE_MAX`): a `requires` the call proves (NEW-B), never assumed at the
   caller; `cerastes_strlen`'s `size_t` range carried only by it; `fold_constant_conversion` (a constant folded only
   when it fits) cannot change a value.
4. **The read atom's `ensures` without value rows** against a callee that also owns the cells through another
   parameter (a `char *t` owned range aliasing the string): can the caller learn a stale length or terminator?
5. **The owned atom's exit rows** against every way to change the length: a stored zero below `sl`, the terminator
   overwritten, a write through an alias parameter, a callee of the callee that writes, a loop.
6. **Nothing reads past `sl`**: a read of `s[sl + 1]`, a `str_fz` wildcard read beyond the held range, a range lent
   to a callee wider than `sl + 1`.
7. `cerastes_strlen` in each position decision (a) allows (an element index, a `pure` application's argument, an
   `ensures`'s entry value): any path where `sl_p` is read in a function that does not hold `p`'s atom, or in a
   `pure` function, predicate or lemma.
8. Anything that changes an existing program's verdict, Viper or map (the proofs are running; G1 says no row is
   assumed).

Probes: on the audit worktree's frozen binaries only, at most **2** concurrent verifier runs while another agent's
`run_tests.py` or `viper_mutate.py` runs (`ps -eo args | awk '$1 ~ /python/ && /run_tests.py|viper_mutate.py/'`),
4 when none does; prefer hand-written Viper fed to Silicon (`$SILICON_JAR` through the env) for row-level attacks;
write only under your scratch directory; stop every process you start. Report: blocking items (a wrong program
verifies: the program, and the Viper rows involved), then should-fix, then notes, each with file:line.
