# test-mutator-5, report 1 (S21 session 1): the last tests of Commit 2

## Outcome
10 test files added under build/s21/s1/cm2src/tests/memory (4 verified, 4 twins, 2 false-alarm pins). These and the 5 waiting
files give their expect lines in c23 and c++20 on p4: 30 runs, 30 as expected. No expect line was changed after a run.
--check-headers: 16704 of 16704 ok, 0 orphan goldens. run_tests.py with Silicon: not run. Lane (o10): not used (load 84 to 97);
everything ran here on p4, one run at a time through S/tools/memrun.

## Table (files under tests/memory/, prefix owning_field_loop_ left out; seconds)
| file | expect | c23 | c++20 |
|---|---|---|---|
| dead_free_member_null.c | verified | ok 19.3 | ok 15.4 |
| negative/dead_free_member_set_leak.c | leak@44 | ok 21.1 | ok 21.9 |
| dead_use_parent_null.c | verified | ok 14.0 | ok 13.0 |
| negative/dead_use_parent_set_leak.c | leak@45 | ok 22.8 | ok 21.7 |
| dead_free_member_null_invariant.c | verified | ok 18.7 | ok 17.6 |
| negative/dead_free_member_invariant_set_leak.c | leak@48 | ok 17.7 | ok 20.3 |
| field_flag.c | verified | ok 18.4 | ok 20.5 |
| negative/field_flag_set_leak.c | leak@44 | ok 23.2 | ok 23.5 |
| negative/dead_refill_member_false_alarm.c (2308) | leak@41 | ok 18.6 | ok 19.6 |
| negative/member_shared_name_false_alarm.c (2308) | leak@48 invalid-free@49 | ok 17.4 | ok 17.5 |
| other_array_elem.c (waited) | verified | ok 19.8 | ok 22.0 |
| callee_fills_member.c (waited) | verified | ok 24.3 | ok 25.5 |
| negative/other_array_elem_leak.c (waited) | leak@41 | ok 32.6 | ok 28.1 |
| other_struct_member.c (waited) | verified | ok 29.3 | ok 27.7 |
| negative/other_struct_member_leak.c (waited) | leak@49 | ok 44.8 | ok 46.5 |

## Differences from the briefing
- One extra file, negative/dead_free_member_invariant_set_leak.c: a positive under tests/memory/ must be named by a twin, so the
  invariant test needed one. The invariant says `a.b->x != NULL`, the member is set, and the block is lost.
- negative/dead_use_parent_set_leak.c has `i == 0 || a.b == NULL`, which its positive does not. It keeps the `free` after the
  loop dead, so there is one `leak` row. The variant without it was not run.
- The invariant test's Pins line no longer names the dropped false-alarm draft. Its "the base refuses this invariant" is
  test-mutator-4's measurement; not re-run.

## For the orchestrator
1. Record 0087 item 2 "Limit" says the two shapes are "a false `leak` at its end". Shape (B) also gives a second row,
   `invalid-free` at the later `free(p)` of the other name (both modes). I expected it before the run and the pin states it.
   The record text does not name it.
2. "It could verify before record 0087" in the two pins rests on il-analyst-O4's base runs; I did not run the base.
3. Record 0056 (cm2src, lines 23, 184, 186) still names pins that Commit 2 removes (chain_cell_write_false_alarm,
   chain_null_owner_false_alarm). The record text is not mine.
4. native-ok: the harness check was not run. All 10 new files pass -fsyntax-only with gcc 15 (c2x, c++20) and clang-21 (c23).

## Files (S/test-mutator-5/)
- list.txt: 90 test files that Commit 2 adds or changes; equal to the diff of cm2src/tests against HEAD (89 added, 1 changed).
- list-removed.txt: the 3 pins Commit 2 removes or renames.
- list-2308.txt: the 2 limit pins (owner still to be asked).
- new.txt: my 10. res/: logs and timings.
No counsel call. No process of mine is left.
