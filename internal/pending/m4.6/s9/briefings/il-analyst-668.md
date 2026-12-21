# il-analyst-668 (M4.6 session 9): design of question 668 (a parameter's place lent to a callee beside a held group)

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s9`). Role `il-analyst-668`: report
`$S/il-analyst-668-report-<k>.md`, state `$S/il-analyst-668-state.md`, scratch `$S/il-analyst-668/`. **Machine share: 2
verifier runs.** Probes through `$S/frozen/base/` (wait for its README); no build in `$W/build` by you in this phase.

**Phase 1 is design only: you edit nothing under `$W/src`, `$W/scripts`, `$W/tests`.** Another il-analyst is building
question 663's rule in `src/vir/check.cpp` now; you will implement in the lowering only after the orchestrator cuts
663's snapshot and writes `$S/go-668.md`.

**The problem (fail closed: exit 3, "internal check ... cerastes bug", never a wrong proof).** Question 657's fix
(record 0075 item 9, the paragraph "Amended in session 7"; commit `f7524d0b`; its design
`$W/internal/pending/m4.6/s7/l1/design-l1.md`, its implementation report `il-analyst-l1-report-1.md` and `-2.md`, Audit
L1's report `auditor-l1-report-1.md` and the lint audit `auditor-l1l-report-1.md` in the same directory) made a
loop's snapshot of a formal's or the entry's place subtract the share of each carried held group (a literal's or a
read-only global's: two literals may share storage, so nothing says the place's block differs from the group's). The
same double count remains where a **parameter's place is lent to a callee** beside a held group: "the lent amount's
cap counts the literal's share" (the record's listed limit). Cases:
- Audit D2 (`$W/internal/pending/m4.6/s8/audits/d2/cell_beside_lit.c`): a function that reads a literal and lends an
  `owns(*p)` place of its own parameter to a callee that gives it back: an `int` cell and a `const char *` cell, no
  loop; `lit_back.c:39`: a function that only calls a literal holder.
- Audit A2 (`$W/internal/pending/m4.6/s8/audits/a2-probes/rows.c`, `rows.out`): `char (*m)[4]` under `owns_range(m, n)`,
  `strcpy(m[0], "abc")`: "Silicon's own check of the precondition of `strcpy` ... insufficient permission to access
  `lvloc(block_of(t__3)).lv`".
- Record 0075 item 9's parenthesis: "a `char` cell, with or without a loop; an `owns(*p)` or `reads(*p)` cell or an
  `owns_range` in a loop ... `reads_range` and `argv` lends verify".

**Deliver `$S/668/design-668.md`** (mkdir it), with [R]/[I] marks:
1. Where the lent amount and its cap are written (`lower.cpp` lines), the Viper of each failing case, and why the cap
   counts the group's share (the model where the place's block is the group's block).
2. The fix, in the form of 657's (a subtracted term per carried group, in the order of the groups' rows, or what the
   lend needs instead), its exact Viper text, and **the soundness argument**: the callee is lent no more than the
   caller holds of the place in every model, a negative amount is ill-formed (fail closed), and nothing is created.
3. **Byte identity**: every lend that verifies today (`reads_range`, a string argument, an `argv` lend, a lend with no
   held group, a local, heap or global place) keeps its Viper byte for byte. If the fix cannot keep that, say so first:
   it is a stop rule (an existing program's Viper changes) that goes to the owner.
4. **Expectation changes**: grep the suite for pins of this limit (tests whose `expect:` is the internal error or exit
   3 for this cause, comments naming question 657's lent limit) and check the twelve `mb_beside_*` self-test cases
   (`src/viper/selftest_cases72.inc`) and question 657's 52 tests (`tests/memory/main_args_loop_*`, `heldgroup_loop_*`
   and their negatives): list every one whose verdict or Viper would change.
5. Scope: build exactly the forms of D2, A2 and item 9's parenthesis (a formal's cell, `owns_range` and rows place lent
   to a callee beside a group, with or without a loop); any other form found stays as it behaves, pinned, M8. Say
   whether the loaded-pointer and global-pointer places of 657's listed limit come along for free or stay.
6. **The lint** (record 0067; question 657 needed `lint_held_snapshots`, decision 0038 item 9): whether the new form
   needs a lint rule and which, so the orchestrator can brief the lint-owner.
7. The tests to write (must-verify and must-fail, invariant 2), including **real-alias twins**: `p` really points
   into the literal or `const` array, the callee keeps or writes the cell, the callee also holds the group; and the
   self-test cases (a new `selftest_cases74.inc`).
8. The record text (an amendment of record 0075 item 9's session 7 paragraph) in the record's own style.

Report 1 when the design is written, and hand back. Do not edit `src/` until `$S/go-668.md` exists.
