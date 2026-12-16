# M4.6 session 2, Part B: what every Part B agent shares (read after `common.md`)

**Part B: the string atoms** (record 0075 items 3 to 7 and 18; the plan's §4 "Part B"). `cerastes_string(s)` and
`cerastes_owns_string(s)` on a pointer parameter, the term `cerastes_strlen(s)`, the ghost formal `sl_<p>`, the
encoder-supplied ghost at a call (item 6), the prelude blocks `str_fz_schar` / `str_fz_uchar` (item 7), the lint's
string rules (item 18). Record 0075 (`internal/decisions/0075-chars-and-strings.md`) wins over the plan.

**What Part B builds of item 6, and what it refuses until a later part lands** (the plan's §1, "Inside the row": a
form a later part builds is refused until its part lands, with a message naming it):
- Built: (ii) the caller's own string parameter, `p + i`, `&p[i]`; (iii) a named array (a local, global or `static`
  local array variable; a member array is a string inside a structure, which stays refused: M8, the owner
  2026-12-14) and a range parameter of the caller's contract, with or without an
  offset; (iv) a pointer local that record 0065 item 13 ties to one of those, or one initialized from one of them and
  never assigned.
- Refused until its part, naming it (tag `string`, text naming "record 0075 item N (M4.6)"): (i) a string literal
  (Part C, item 8); (iii) a read-only block, a `const` array (Part C, items 8 and 11) and the owner of a counted
  heap block of characters (Part H, item 16).
- Refused for good (M8, tag `string`): every other argument ("cerastes cannot tell which buffer holds this string")
  and the M8 list of record 0075 "Not built" (a string behind a pointer in memory, an atom on anything but a
  parameter, an atom in an `ensures` the `requires` does not hold, a string whose length changes, an atom in a `pure`
  function, a predicate or a lemma).

**The Viper target:** `internal/pending/m4.5f3/planning/spike-str.md` sections "S2a", "S2a+" and "Cross-cutting
findings"; the S61 (a) fixtures and report (`internal/pending/m4.6/s1/il-analyst-s61-report-1.md` §(a);
`internal/pending/m4.6/s1/s61/fixtures/s61_a_*`, `s61/str_fz.vpr`, `s61/str_fz_uchar.vpr`; their generators
`s61/gen_a*.py`, `gen_all.sh`). The fixtures are hand-emitted, without 0061 item 6's class rows and with a separate
`assert exists` and the name `str_fz`: the record's final text (item 6 (iii): the row is `str_fz`'s own precondition,
map id `application.precondition`; item 7: one block per cell field) wins over them. The lint's plan for the emitted
text is `internal/pending/m4.6/s1/lint-owner-report-1.md` §5 (B1 to B7) and §6.

**The interface between the agents** (each file in `build/m4.6/s2/`):
- `part-b-vir.md`, written by the il-analyst first: the VIR additions (nodes, fields, flags) that carry a string
  atom on a parameter (read or owned), the term `cerastes_strlen(p)`, and a call's string argument with its item-6
  case and operands; what `check.cpp` checks of each; the emitted Viper of each (exact text, map ids and texts). The
  edg-backend builds the encoder against it; the lint-owner writes its rules against it. A change after it is
  agreed goes through the orchestrator.
- `part-b-encoder.md`, written by the edg-backend first: the `<cerastes.h>` spellings (C and C++), the readers, every
  refusal of items 3, 4 and 6 with its tag, line and text, and how each argument shape of item 6 is identified in
  the IL (positive identification; 0065 item 13's place for (iv)).

**Order.** Read and design now; write the two interface files; **no edit under `src/` or `include/` before the
orchestrator's message that Commit 1 (Part A) is cut** (Part A's files are being audited and committed from the same
tree). The lint-owner's files (`scripts/lint_viper.py`, `scripts/viper_tokens/`, their tests) and the test-mutator's
new files (`tests/memory/str_*.c`, `tests/memory/negative/str_*.c`) are not Part A's and may be written at once.
The edg-backend and the il-analyst agree the interface through the orchestrator (write the question into your
report or state file and hand back if it blocks you).

**Machine shares in Part B:** test-mutator 5, il-analyst 3, edg-backend 1, lint-owner 1 (every lint with
`CERASTES_JOBS=1`), the auditor 4 only while no `run_tests.py` or `viper_mutate.py` runs. One `run_tests.py`
runner in the session (the test-mutator's). Builds only through `flock build/m4.6/build.lock cmake --build
build/cmake`; no test run on a build a queued fix will replace (the orchestrator freezes `build/m4.6/s2/frozen/b<n>/`).

**Audit B** (120 minutes, one full round) will attack: the ghost is the first zero in every case of item 6 (a
caller that knows a later zero, a zero before the offset, an array holding two strings, an alias written between the
argument's evaluation and the call); vacuity of each atom; the bound row; the read atom's `ensures` without value
rows against a callee that also owns the cells through another parameter; the owned atom's exit rows against every
way to change the length; nothing reads past `sl`. **Audit BL** (60 minutes): hand-written Viper that passes item
18's rules with an `exists`, a second `str_fz` or a ghost the encoder never writes. Build so that each holds.
