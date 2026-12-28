# il-analyst (4th instance), M4.5e1f s1, step 1: the first slot where `requires` holds two read ranges (question 1917)

2026-12-27, 01:49Z to 01:55Z. No soundness finding. No counsel call, no other agent. No commit, stage, stash or checkout.

## Change (uncommitted, W)
- `src/vir/lower.cpp`, `call_atoms`, the lambda `least_here` only (from line 20101): after the three old conditions it counts
  the caller's `requires` sites (`atoms_of(*fn_.f)`, first `nreq`) whose fields meet `range_fields(x)`: a `ReadsRange` site
  by `site_fields` (string atom, element atom, whole global array are all this kind), a `Reads` site by the fields of its
  array parts only (`site_arrays` + `range_rleaves` of the part's element; one count per site). Two or more: false (first
  slot). Owned ranges and read cells do not count. Comment names question 1917 and time.
- `src/viper/selftest_cases108.inc`: one case `least_two_ranges_first_slot` (count 0 `inhale`, `permission` at the call,
  9U/5U). Placed before "a slot with nothing", so Part D's append at the end of `define_least_cases` does not meet it.
- `selftest.cpp`, `emit.cpp`, `lowered.h`: untouched by this step.

## One reading to know (not a stop)
The count is over SITES whose fields meet the lent range's field SET (the briefing's "count the sites whose fields meet
`range_fields(x)`"). Record 0081 item 3 says "two or more read ranges of the lent range's field". The two differ only for a
lent range with several leaf fields (a struct range) where two caller sites meet DIFFERENT fields of it: the code then takes
the first slot, a per-field count would take the least. Fail closed (today's false alarm), in no corpus program below. If
per field is wanted: a `std::map<std::string, int>` over `lent`, same size.

## Proofs (logs under il-analyst/i4/)
- Build, -Werror, under the lock: ok (build.log). `scripts/format.sh --check`: 169 files conform.
- Self-test: 5542 cases, 1717 rejections, 0 problems (st.out). Against the same binary before the edit (st-before, equal to
  il-analyst-T/st byte for byte): 2 cases changed (`rngd_two_reads_eat_entry`, `e2c3b3_loop_two_reads_eat_entry_fail`),
  2 files added (the new case). Both changed cases are byte-identical to base/st, .vpr and .map. Against base/st 9 old
  cases now differ (was 11).
- T-S: 24 of 24 emissions byte-identical to test-mutator/t-s/*/*.inhale.vpr (ts_cmp.log).
- New tests (as of 01:50Z) and V-A: 64 files, 124 emissions, 248 .vpr/.map files identical before and after
  (tests.list, before/, after/).
- `range_least_two_ranges_pin.c` (appeared after 01:50Z), test-mutator-c's need, need_bad, t1_two_ranges, t1p, g2_unk,
  g2p: in both modes, .vpr and .map byte-identical to base-wt's binary, 0 `inhale` (pairs/).
- Silicon, one run at a time (-j 1) through memrun: the new case and the two older ones: 3 passed, 0 failed (silicon.log).
- lint_viper.py (W's text at 01:54Z) over those 3: clean (lint.log).

## Not run
- Silicon on the other self-test cases and on any test program (their text did not change). Lint over the whole self-test.
- A verify of the pin or of need.c with Silicon (their text is the base's).

## Notes for others
- edg-backend: the VIR self-test now states 5542 cases.
- `git apply --check` of il-analyst-d/partd.patch on W after this step: clean.

## Step 1b (the coordinator's extension, 2026-12-27 01:56Z to 01:59Z)
`least_here` now returns false where the caller's `requires` holds two or more read ranges of the lent field set, OR one
such range and two or more `Reads` SITES with a cell of the set (a site with both an array part and a cell counts on each
side; several cells of one site count once). Cases added to cases108: `least_two_cells_first_slot` (0 `inhale`,
`permission`), `least_range_and_struct` and its `_smoke` (2 `inhale`; verified; `check`).
- -Werror build ok; format.sh --check 169 conform; self-test 5545 cases, 1717 rejections, 0 problems; against step 1's
  output (i4/st) only the three new cases (i4/st2).
- Silicon, one at a time through memrun: 3 passed; seconds 11.0, 3.8, 4.5 (whole run_tests.py call). Lint: 3 files clean.
- S/orch/s1, both modes: cell_need, own_need, struct_need, cell_wrong, own_wrong, struct_wrong keep 2 `inhale` (c23 text
  == the orchestrator's a1.vpr); two_cells_wrong is base-wt's .vpr and .map byte for byte, 0 `inhale` (i4/orch/).
- New tests and V-A 248 files identical to step 1's; T-S 24/24; the pin identical to base in both modes.
- partd.patch still passes `git apply --check`.
- Not run: Silicon on other programs (text unchanged); whole-self-test lint.

## Step 2: Part D, narrowed by question 1918 (B), in S/d2-wt (02:03Z to 02:28Z)
Change (partd2.patch, S/il-analyst-4/): partd.patch plus `owned_first` also requires `agg_t(*x.t)` (structure, row or
matrix: `agg_t` includes `is_row` and `is_matrix`); `leaf_text` goes by the same `agg_t` (returns the plain text first
for cells), so the two cannot drift apart. Self-test: cases30, 34, 69, 71 are r1's; 36, 37, 38 keep Part D's hunks;
43 keeps only the three `e2c3b2_struct_sep_*` indices (26U 12U; 29U 16U twice); chosen by which programs still change.
cases108: `orderd_struct_forward{,_one_more_fail}`; the guarded and two-owned pairs now over structures (12U 0U; 26U 6U);
new `orderd_cells_keep_order` (text check), `orderd_later_hidden_struct_fail` (one error),
`orderd_later_reported_cells_fail` (two errors) for Audit D's S1.
- Build -Werror, format.sh --check 169 conform; self-test 5554 cases, 1717 rejections, 0 problems (before the R1 case).
- Against r1's files: 167 old programs change (354 under Part D as planned), 9 new. unorderd.py: 161 restored byte for
  byte, 6 differ only in header lines, body and map equal after the inverse (3 expected row moved, 3 fewer errors);
  the other 5378 identical. In all 167 every moved row's receiver goes through `member(` (structure, row or matrix).
- Silicon, -j 1 through memrun: the 176 changed and new programs, 176 passed, 0 failed (02:15Z to 02:27Z,
  silicon.log). lint_viper.py over the 176: clean.
- Part D's C tests (d-wt), emitted with the narrowed binary against W's (dt-w/, dt-d/ under il-analyst/i4): these 12 do
  NOT change any more, so their Part D `expect:` edits must not be applied: heldgroup_lend_strcpy_into_range_param_over,
  matrix_depth3_row_pass_past, matrix_row_pass_past, ptr_spec_range_offset_neg_k_wrong, range_call_count_memory_long,
  range_call_fwd_one_more, range_call_null_positive, range_call_too_many, range_call_unconstrained,
  range_owning_literal_short, range_owning_param_short, struct_array_decay_past. The other 9 change. Not run in Silicon.

## Audit re-read R1 (both trees, 02:21Z to 02:28Z)
`least_here` ends `return ranges < 2 && cells < 2;` (comment in one line). Case `least_owned_range_two_cells_first_slot`
in both trees' cases108, same place. partd2.patch regenerated against W's new source (`git apply --check` on W: ok).
- W: -Werror, format.sh 169 conform; self-test 5546, 0 problems; only the new case is added, the 5545 others are
  byte-identical. New tests + V-A 248 files identical; T-S 24/24; the two-ranges pin identical to base. The new case:
  `permission`, 0 `inhale`, 1 passed in Silicon, lint clean.
- d2-wt: self-test 5555, 0 problems; against the step-2 output only the new case is added (no Silicon rerun needed for
  the others; the new case is byte-identical to W's).
- The emissions use the driver's `silicon_timeout` hook (a JVM killed at once); those of this step ran after the
  Silicon batch had ended.
