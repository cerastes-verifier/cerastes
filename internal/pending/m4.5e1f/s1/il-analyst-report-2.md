# il-analyst, instance 2: Part A (the least at calls), sub-steps 1 to 3 (M4.5e1f s1, 2026-12-27T00:00Z)

W = the worktree; S = W/build/m4.5e1f/s1; A = S/il-analyst. Counsel calls: none. Nothing left running.
No soundness problem found while building.

## Built (files: `src/vir/lowered.h`, `src/viper/emit.cpp`, `src/vir/lower.cpp`; line numbers in il-analyst-state.md)
1. `LStmt::Kind::Least` and `least()` in emit.cpp, the only printer of `inhale`. Parts in `args` {C, R, RANGE}
   (read by `poison_in`, `lstmts_mention`), names in `name`/`targets`/`field`.
   It refuses (`Emitted::problems`): a missing part; an inner bound below 1; a number already used in the method; a
   range that is not `(X <= k) && (k < U)` with X = `offset_of(B)` or `(offset_of(B) + T)` and U = `(X + C)`, or the
   copy form `0 <= k < C`, C the guard's own term; a receiver that is not `loc(block_of(B), k)` under
   `loc(member(R, m), 0|j|l)` steps with each inner binder once, j inside l, B the range's block.
2. `keeps_share`, `fn_keeps` (item 2), `Fn::uneven`; `Fn::in_walk` set round the `loop(s, out)` call in `stmt()`
   (nothing in `loop()` edited); `Fn::nleast`.
3. `may_be_read_only` (T-A's bullet), `least_here`, `least_share`, `lead` moved in by `bind`, the two uses in "4.",
   and an internal error (`no_lead`) if a statement is left without its binding.
No new code within 40 lines of an S15 hunk (old-side line numbers checked against `git diff main s15`).

## What the printer was fed (`A/least_unit.cpp`, a throwaway program linked to the two libraries)
Accepted with 0 problems: offset_of, offset, copy form, rows, matrix.
One problem each: inner bound 0; inner bound -1; repeated number; guard over another count; two lower bounds; upper
bound not lower + count; copy form over another count; lower bound 1; `<=` for `<`; receiver over another block;
receiver without the inner binder; binders swapped; no witness names.

## Proofs
- Build: `cmake --build` exit 0, no warnings (A/build4.log). format.sh: my three files conform; at 23:59Z
  `format.sh --check` lists only `src/viper/selftest_cases30.inc` (il-analyst-T's).
- Self-test after sub-steps 1 and 2: 0 problems, byte-identical to `S/base/st` (5497 files).
- After sub-step 3 (before il-analyst-T's edits were built in): 5497 cases, 1717 rejections, 0 problems; 11 files
  differ from base: rngc_reads_meet_kept, rngc_reads_meet_kept_local, e1e2e_rrcall_u_meet_kept_fail,
  e1e2e_rrcall_u2_meet_kept_fail (the four flips) and e2c3b2_reads_cell_inside_ok, e2c3b2_reads_two_ranges_ok,
  e2c3b5_kept_two_reads_meet_ok, e2c3b5_kept_outside_ok, rngd_two_reads_eat_entry,
  e2c3b3_loop_two_reads_eat_entry_fail, mb_range_lit_consume (text only): exactly t-a.md 6.
  `tools/unleast.py`: identical 5486, restored 11, failed 0. `lint_viper.py` (lint-owner's working tree): 11 clean.
  `ro_call_after_keep`, `ro_holder_keeps`: unchanged (read-only base keeps the first slot).
- T-S: all 24 emissions (12 shapes, both modes; Silicon at timeout zero) byte-identical to
  `S/test-mutator/t-s/<shape>/<shape>.<mode>.inhale.vpr` (`A/ts_cmp.sh`, A/ts).
- test-mutator's new tests, emitted (A/tests, A/tests.log): 92 emissions; all have `inhale` but
  `negative/range_least_write_through.c` (an owned lend only: correct).
- Contexts (A/ctx/walk.c): a loop body in an uneven function has the statement; a `static const` array and a pointer
  local tied to it keep the first slot; a parameter lent in the same function takes the statement; the dispatcher
  methods have none. A local (not static) const array takes the statement (no read-only block).

## Not run
- Silicon on anything (the four flips' verdicts, the new tests): not my step.
- A program with a keeping call inside a kept walk: I could not write one that the front end accepts (no range atom
  beside a predicate instance, no array member in a walked node). The `in_walk` flag rests on reading only.
- The corpus regeneration and V-A against T-K's list: edg-backend's proof.

## For the orchestrator
**The corpus lint will refuse the `range_least_element_array*` tests (3 files), pre-existing.** An element atom
`reads(p[i])` over a structure with an array member fails `lint_viper.py`'s `forall` shape rule on its contract and
marked rows: HEAD's lint refuses the frozen base's `t-s/element_array` emission (23 problems, no statement in it); the
working tree's lint refuses it too (16); my emissions of the three tests get 20 per file and mode, all on `forall`
rows, none on the statement (A/tests_lint.txt). check.sh lints `build/vpr`, so it would be red. Owner of a fix:
lint-owner (a rule for a shape main already emits), or test-mutator changes the test; the plan assigns neither.
All other 86 emissions of the new tests lint clean.

## S2 (Audit A's should-fix 2), 2026-12-27T01:18Z

`src/viper/emit.cpp` only; `lower.cpp` and `lowered.h` not edited.  Now refused by `least()` (each a `p.problem`):
- names (`least_names`): `name` is `lm__<n>`, `<n>` canonical (`0` or `[1-9][0-9]*`), the witnesses exactly
  `lw__<n>`, `lwj__<n>`, `lwl__<n>` in that order; `<n>` new in the method (as before);
- numbers (`least_positive`): an inner bound is `[1-9][0-9]*`; a literal count the same;
- operands (`least_local`): a count, offset or block local is not `k`, `j`, `l` and starts with none of `lm__`,
  `lw__`, `lwj__`, `lwl__` (the copy form's receiver block too).
Fed (`il-analyst/least_unit.cpp`, output `il-analyst/least_unit.out`): 62 cases; the seven well-formed ones (the five
of before, number 10, inner bound 10) give 0 problems, every other exactly one, each from the check meant for it.
Proofs: build exit 0 with no warning (`build5.log`); `format.sh --check` 169 files conform; self-test 5541 cases,
1717 rejections, 0 problems, byte-identical to `S/il-analyst-T/st` (11082 files, no difference); the T-S emissions
24 of 24 identical (`ts_cmp2.log`); `lint_viper.py` on the 44 `least_*` self-test files: clean.  No legal emission
is refused.  Not run: Silicon.
