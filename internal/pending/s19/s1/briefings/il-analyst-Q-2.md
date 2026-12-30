# il-analyst-Q2, briefing 2 (Part B: answers to the design, then the draft in `$S/q-wt`)

Read `$S/briefings/common.md`, `$S/briefings/il-analyst-Q-1.md`, `$S/il-analyst-Q-report-1.md` (the design, accepted but for the points below) and the
places of `src/vir/lower.cpp` it names. Role `il-analyst-Q2`; state `$S/il-analyst-Q2-state.md`; next report `$S/il-analyst-Q2-report-1.md`. `$S/q-wt` is made and built (`$S/frozen/q`;
`git -C $S/q-wt status` needs `--ignore-submodules=all`). The lane: `$S/lane.md`. Drafting in `$S/q-wt` is allowed now; nothing lands before record 0086 is filed.

**Answers of the orchestrator**
1. **No edit inside `loop()`** (the plan says so; S20 and S21 edit it now). `split_invariant` leaves a `||` whole, and `!g ==> forall ..` is one line already. For a `?:` arm take the ONE
   invariant line `c ? (forall ..) : B` as it comes out of the lowering. **First thing to do:** run that form through Silicon by hand-written Viper for the arm pin
   (right, and the wrong twin: one error at the invariant), and one with the quantifier in the other arm, and one where the invariant is used after the loop. If it does not do, do not edit `loop()`: say what fails, and measure as the
   alternative that `Expr::Kind::Cond` (21697) under an annotation, with a quantifier in an arm, lowers to `(c ==> A) && (!c ==> B)`; that function is in nobody's column, so it needs my word first.
2. **`do_once` emits its statement rows** (`o.stmts` under the prior), for invariants and measures: approved for Part B, with its own must-fail test (`once_app.c`: `lifetime`, not exit 3) and a right twin.
   It is written into record 0086, because it changes existing Viper where the plan expected none: list every existing test and self-test file with a `do … while (0)` invariant or measure whose Viper changes.
   **Answer this as well, on the base (`$S/frozen/base`), before the edit: can a wrong annotation come out as "verified" there because the liveness row is dropped?** Try at least: a `pure` function that requires only
   `cerastes_live(p)`; `cerastes_reads_range(a, n)` with `n == 0`; a freed block; a dead block-scope array; each applied to a dangling pointer in the `do … while (0)` invariant, against the same line as a `check`.
   If one verifies, say so in the first line of your report, with the program.
3. **The four self-tests** (`fql_rej_check_under_or`, `fql_rej_check_in_cond_arm`, `fql_rej_invariant_under_or` in `selftest_cases32.inc`, `fqa_rej_do_once_invariant` in `selftest_cases113.inc`) pin positions that 2200 (a) opens, and are not in the plan's list of
   flips: the question is with the owner (2222). **Do not edit them;** draft the positive forms in `selftest_cases120.inc` and go on. `fq_rej_left_of_or`, `negq_rej_left`, `negq_rej_left_has_forall`, `negq_rej_arm`, `negq_rej_check` must stay green with their texts.
4. The `do … while (0)` pin: agreed (deleted by the plan's rule when Commit 2 is cut; Part B's tests hold the form).
5. **`pure_or.c`** (a quantifier under `||` or in an arm in a `pure` function's `requires`: exit 3): find out, in at most 20 minutes, whether any program of that form verifies on the base (applied from a body, from a `check`, from a
   contract; with a constant guard; never applied). If none can, it gets a refusal at its line and a pin with an M8 home (edg-backend builds it; name the encoder's place). If some verify, no refusal: give me the note for `internal/notes/m8.md`.
6. **E22's refusal** covers the three kinds of argument of question 2208 (a local array, a pointer parameter, a global array). For a pointer LOCAL argument (a heap block, `p = a`) measure on the base whether the form ever verifies in a `check`: if never,
   the same refusal covers it (same defect); if it does, it is left alone. Show for all kinds, with an index-free read `a[0]`, `a[r]` and `*a`, that no program of the refused shape verifies on the base today: a program that verified and is now refused is a STOP.

**Then the draft:** `lower.cpp`'s places and `selftest_cases120.inc` in `$S/q-wt`; the exact edit list for edg-backend's `encode.cpp` and `check.cpp` places as `$S/q-encode-check-edits.md` (function, line, rule, message text; the refused forms
that stay name M8 now instead of M4.8, and keep their tag and line). edg-backend writes those in the same worktree when its Step 0 is done. Hand back when your files build with the checker's and the encoder's places still open, or when a STOP comes up.
