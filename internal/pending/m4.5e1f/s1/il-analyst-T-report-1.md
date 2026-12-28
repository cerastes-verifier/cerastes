# il-analyst-T, M4.5e1f s1, Part A: the self-test cases (report 1, 2026-12-27T00:21Z)

No soundness finding. No smoke probe unreported. No expectation changed outside the four flips. Counsel calls: none.
No run of mine is left.

## Files (W; uncommitted)
- src/viper/selftest_cases108.inc (new, `git add -N` done): `define_least_cases()`, 44 lowering cases `least_*`.
- src/viper/selftest.cpp: the `#include` line and the `define_least_cases();` call.
- src/viper/selftest_cases30.inc: `rngc_reads_meet_kept` verifies; `rngc_reads_meet_kept_local` -> `lifetime` at the
  function's closing brace (fail_only 3U, 0U: the value row of `a`), comment says why.
- src/viper/selftest_cases37.inc: `e1e2e_rrcall_u_meet_kept_fail`, `..._u2_...` -> `lifetime` at the closing brace
  (fail_only 4U, 1U: the value row of `u.m`), comment and description say why.
- src/viper/selftest_cases43.inc: the description of `e2c3b5_kept_two_reads_meet_ok` (it is the old line 4857;
  text only).

## The 44 cases
- 20 verifying, each with `<name>_smoke` (check(false) after the lend; `_both_arms_smoke` has one in each arm):
  least_scalars, offset, chars, struct, member_array, rows, matrix, reads_parts, guarded, element_array, string,
  predicate (T-S's 12); two_atoms_same, two_atoms_meet, both_arms, loop_body, through_pointer (text check: the
  dispatcher method has no `inhale`), no_keeping_call (0 statements), literal_lend (0), holder (text check: the
  statements stand before the dividend, and that before the capped amount).
- 4 must-fail: least_walk_first_slot (0 statements; marked row, fail_only 9U, 5U), least_const_array_first_slot
  and least_const_pointer_local_first_slot (0; same row), least_element_gone (2; the row `none < amount`, 9U, 3U).
- Every case's text check counts the `inhale` lines and the `var lm__<n>` declarations. No case drops a marked row.
- The walk case builds what il-analyst-report-2 could not write as C: a keeping call and a range lend inside a kept
  walk (VIR; the block is malloc'd in a branch, since a walk function takes no range atom in its contract, record
  0069 item 4, and no local array, 0070 item 11). Its count 0 covers `Fn::in_walk` (no read-only group there).

## Checks
- Self-test with text checks, on lower.cpp of 18:54 local: 5541 cases, 1717 rejections, 0 problems
  (il-analyst-T/st.out).
- Against base/st: none gone; 88 files added (the 44, .vpr and .map); 11 cases changed = t-a.md 6: the four flips,
  and e2c3b2_reads_cell_inside_ok, e2c3b2_reads_two_ranges_ok, e2c3b3_loop_two_reads_eat_entry_fail,
  e2c3b5_kept_outside_ok, e2c3b5_kept_two_reads_meet_ok, mb_range_lit_consume, rngd_two_reads_eat_entry (their
  expect lines less the line numbers, and map columns 2+, are equal).
- Silicon, the 44 + 11, one at a time (-j 1) through memrun: 55 passed, 0 failed, 0 skipped
  (il-analyst-T/silicon-run1.log, list silicon-files.txt; 00:11Z to 00:19Z).
- lint_viper.py (lint-owner's rule as of 00:16Z) over those 55: 55 files clean (lint-55.log).
- Token table over those 55 (test_the_corpus_of_the_table): every leaf is in the table. The test itself exits 1 on
  so small a corpus by its second assertion ("a table entry the corpus never uses", 14 entries) (tokens-55.log).
- scripts/format.sh --check: 169 files conform.

## For others
- edg-backend: the VIR self-test now states 5541 cases (check.sh VIR_CASES_MIN is 5497).

## Not run
- Lint and token test over the whole self-test directory (the other 5486 cases are byte-identical to base/st).
- A mutation run that shows each verifying `least_*` case failing without its statement (unleast + Silicon): not in
  the plan's section 7. T-S showed it for the twelve shapes' C forms, not for these VIR programs.
