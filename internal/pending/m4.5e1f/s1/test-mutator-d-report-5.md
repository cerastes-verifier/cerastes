# test-mutator-d, M4.5e1f s1: report 5 (Commit 1's mutation lane), 2026-12-27

Tree S/c1-wt, binary S/frozen/c1 (cmp-equal to c1-wt/build/cerastes). All 34 must-fail tests that 625f0fa821 added
under tests/memory/negative; nothing left out. W not touched; all files under S/test-mutator-d/mut/.

## Run
- Viper: mut/vpr (regen_vpr.py, Silicon off). c23 and c++20 differ only in how C spells a condition
  (`((e) ? 1 : 0) != 0`) and `struct W` against `W` (0 lines differ after folding that), so viper_mutate ran the first
  mode, c23, only.
- viper_mutate.py --jobs 2 (memrun, MEM_ONE=16G), rows `expected` (the default), --new-vs S/base/vpr: 03:07Z to 03:49Z.
  Outputs mut/results.jsonl, mut/owed.md, mut/run.log. 34 base runs at their `expect:` lines; 730 mutants, 0 invalid.

| class | mutants | killed | survived |
|---|---|---|---|
| assert-dropped | 249 | 30 | 219 |
| bound-widened | 296 | 2 | 294 |
| guard-true | 101 | 0 | 101 |
| conjunct-dropped | 46 | 0 | 46 |
| amount-raised | 36 | 0 | 36 |
| clause-dropped | 2 | 0 | 2 |

Survivors are the rule here, not a finding: an expected line holds many rows of one call, the driver counts one
`permission` per text and line, so dropping a row that is not the failing one changes nothing.

## What Commit 1 added, and what the lane says about it
- mut/vpr-base = the same 34 files emitted by S/frozen/base. Against it, c1 adds only `var lm__/lw__` (122, 162),
  122 `inhale` lines and amount bindings that read `lm__` (53 bindings replace a `perm(...)` one). **No check row is
  added or changed.** So no survivor is a row of Commit 1.
- The least share's use, killed: `assert none < t` at the lend in ALL 12 given-away twins (11 range_least_*_gone and
  range_call_reads_after_keep_gone), each `lost`. It is the one row that catches an element given away: with the least
  at `none` the marked rows `acc(.., t)` hold trivially, and dropping `none < t` loses the error.
- The marked rows behind the amount: survive. Under a least amount they follow from `none < t` and the statement's
  bound, so no must-fail can make one fail after a statement (equivalent; no twin is missing). Where no statement is
  written (range_least_two_ranges_pin) a marked row fails, and the same line still fails without it.
- Also killed: the 16 vacuity twins' false `check` (each mutant verifies: the path after the lend is live); one row
  each in call_keeps_owned_result_pin, range_const_array_after_keep_pin, range_least_twice_write; a second row in
  range_least_string_gone. No mutant killed in two_ranges_pin, write_through, loop_after_keep_pin (another check still
  reports at the line).

## The 23 "new" groups of owed.md
All from range_least_element_array_gone (`peek_elem(p, 1)`, an element atom whose leaf is an array). They are "new"
only because S/base/vpr holds no row of that shape; the base binary emits each of them for this test, unchanged.
Older gap (no must-fail test before had this shape), not Commit 1's: for M4.8's list. No draft under drafts-1m/.

## Not covered by this lane (viper_mutate never mutates an `inhale` or a binding)
- The statement and the amount's use of `lm`: only the lint's `least-*` classes (bare-inhale, between,
  binding-first-slot, bound-op, doubled, guard-dropped, guard-weak, inner-bound, in-wf, lm-assigned, lm-other,
  marked-row, reason, split, var-doubled, var-dropped, var-moved, witness-field, witness-op, witness-range).
- That a statement has a model (cuts no path): the smoke sweep, and the vacuity twins above. That `lm` is not too
  large or too small for a correct program: the positives. Neither the lint's battery nor the sweep was run here.
- Rows of the lend in the vacuity twins (not at an expected line, so not mutated under `--rows expected`).
