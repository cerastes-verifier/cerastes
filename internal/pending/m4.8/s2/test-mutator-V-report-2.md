# test-mutator-V, M4.8 session 2, instance 2: the rest of F18

**Verdict: both items done. No soundness finding: every wrong variant of the new loops is rejected. 7 new files in tests/memory (run_tests 30 passed, 0 failed, with the 2 older must-fail files re-run). The three groups of item 2 are killed by twins. One mutation run is NOT done: 144 mutants of one new file (command below). No src/ change, no existing expect line or file edited, no commit, no counsel call.**

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8 ; S = W/build/m4.8/s2

## 1. The second half of F18 (i): an element read through a written atom that the loop moves
Probes in S/v/f18b/ (W/build/cerastes).
| program | outcome |
|---|---|
| counsel's: two locals, q moved, `owns(*q) && q->v[0] == 2` (m2; both modes) | **verified** (record 0064's predicted false `permission` does not show) |
| the same with a wrong value in either local, or a write in the body (w1-w4; both modes) | rejected: invariant-preserved / invariant-entry |
| two malloc'd structs, q moved, same invariant (h1; both modes) | **false alarm**: permission x3 at the invariant ("reads `q->v[0]`, which this loop does not hold", and "enters without owning `q->a`", "`q->v`") |
| h1 without the atom (way0; c23) | false alarm: the one permission row of the read |
| h1's atom without any read (h3; c23) | still permission (entry and back edge): the atom alone fails over allocated blocks |
| through `int *q = p->v` moved between the two (way1; c23) | permission too: no way out this way |
| no read in the invariant, read after the loop (way2; c23) | verified; with a wrong value: postcondition |

Seen beside it, NOT pinned (not F18: the scalar control fails alike): two struct PARAMETERS with one atom `owns(*q)`, or two swapped atoms, give `permission` "an iteration of this loop ends without owning ..." (p1, p2, p4, p5). With `owns(*p) && owns(*r)` named it verifies (p3). The swapped form looks like the pinned liveness-amount alarm (negative/loop_written_moved_owns_false_alarm.c); that this is its cause is not checked.

## New files (W/tests/memory/)
| file | expects |
|---|---|
| loop_written_moved_atom_array_read.c | verified, native-ok |
| negative/loop_written_moved_atom_array_read_wrong.c | invariant-preserved L22, invariant-entry L38, invariant-preserved L54 |
| heap_struct_array_member_moved_read.c (way out) | verified, native-ok |
| negative/heap_struct_array_member_moved_read_wrong.c | postcondition L39 |
| negative/heap_struct_array_member_moved_read_false_alarm.c (pin, M8, question 2209) | permission L32 x3, L59 |
| negative/heap_struct_array_member_inv_read_bound_wrong.c | invariant-entry L24, L43 |
| negative/ptr_local_loop_reassigned_array_check_wrong.c | check L18 |

Expect line numbers I first wrote wrong were set from the source before each file's first run; no category or line changed after a run. One code fix after a first run: check_wrong warned "pk set but never used" (`last = i;` became `last = i * pk[0];`).

## 2. V164, V361 (bound-widened), V97: killed, none needed a named class
Put in new files, because a function added to the old files would have moved their expect lines.
- V164 and V361: `0 <= i` was needed by no obligation; the two functions of ..._bound_wrong.c start `i` at -1, so only that bound fails. Their mutants change the report ("lost"), and the groups (same row shapes) leave the unkilled list.
- V97: ..._check_wrong.c has a `check` of the same row shape that is false (element 0); dropping the row verifies it.

## Mutation (classes and --new-vs as instance 1; S/v2/)
- surv (the 2 new twins, the 2 older must-fail files, moved_read_wrong): 72 mutants, 21 groups, 11 unkilled = 10 old + **1 new**: clause-dropped `!(0 < 0 || len(member(p,0)) < 0)`, instance 1's V162 row (C cannot reach it).
- fa (the pin): 42 mutants, 32 groups, 28 unkilled = 14 old + **14 new** (S/v2/fa.owed.md): 4 bound-widened on the true invariant's `0 <= i` and its guard, 6 clause-dropped and 1 conjunct-dropped on the same invariant rows, 1 conjunct-dropped and 2 assert-dropped on the atom's separation asserts. No twin added. Reason by reading only: the pin's own permission rows of the same invariant are what it reports, and the mutated rows are true in that program. **Not shown by hand** (2212 asks for it for a named class), and the true-bound ones may not fit "shadowed pair": a variant with `i = -1` would probably kill those, not tried.
- **NOT RUN:** negative/loop_written_moved_atom_array_read_wrong.c, 144 mutants. A first combined run was stopped by me (stopours.sh, my own group) after about 30 minutes at 71 of this file's mutants, with load average near 49: no result was kept, since the tool writes at the end. Estimated 50 to 70 minutes at that load, so it is yours to start:
  `W/build/m4.8/s2/v2/mutate_some.sh wa tests/memory/negative/loop_written_moved_atom_array_read_wrong.c`
  (2 jobs through memrun; uses S/v2/vpr as it is; writes S/v2/wa.{log,jsonl,owed.md}; "exit N" ends wa.log).

## Checks
- S/v/runtests2.sh (run_tests.py -j 2 through memrun, list S/v/newfiles2.txt: 9 files): 30 passed, 0 failed, native-ok clang and GCC.
- --check-headers: 16791 ok. lint_viper.py over S/v2/vpr: 18 files clean.
- Not run: run_contracts.py (no new verified file has a `main`), check.sh, clang4.
- No process of mine left; the stopped run's /tmp/viper_mutate.247980 (3.9 MB) removed.
