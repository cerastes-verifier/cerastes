# test-mutator-3 report 5: mutation over Part 2's must-fail tests; hand mutants of the positives; the bool/pointer pair

Outcome: 526 mutants of 34 must-fail tests, 95 killed, 431 survive, 0 invalid, 0 base-differs. No mutant sits on a row Part 2 added or changed. 8 NEW (class, row shape) groups are unkilled; all 8 are rows the frozen base emits identically for the same file (reasons below), so I propose no twin. Hand mutants: every added kept-value row dropped makes its positive fail except one row of one positive; the widened guard set back survives in two of the six named positives, and is caught by six others.
Marks: [R] read in output produced this session, [I] inferred.

## 1. The bool/pointer pair (orchestrator's message) - for Commit 2
`tests/memory/loop_keep_bool_pointer.c` (verified, native-ok) and `tests/memory/negative/loop_keep_bool_pointer_wrong.c` (check @ L38, L56; its invariant also states `s.a[1]` is `&t.m[0]` or `&t.m[1]`, so that the error is at the check and not at the dereference).
[R] `rt2.py` on frozen/c2 (`test-mutator/r11.log`): 12 passed, 0 failed, both modes, native-ok clang 2 / GCC 2. Times: positive 9.1 s (c23), 8.0 s (c++20); twin 10.5 s, 9.3 s. `--check-headers tests/memory`: 10498 of 10498.
[R] frozen/base on the positive, both modes (`r11-base-*.out`): false alarm (check L37; null-dereference and permission L53, check L54).

## 2. The mutation run [R]
`viper_mutate.py` (c2cut-wt's scripts and tests; Viper regenerated with frozen/c2, `test-mutator/mut-p2/vpr`) in the lane container cerastes-s20, 2 jobs throughout (auditor-report-4 never appeared), one tool run a test, 05:03Z to about 06:15Z (`mut-p2/progress.log`, `progress2.log`: every test rc=0). 33 tests of the cut plus the new twin of section 1.

| class | mutants | killed | survivors |
|---|---|---|---|
| assert-dropped | 176 | 34 | 142 |
| exhale-dropped | 213 | 0 | 213 |
| bound-widened | 106 | 48 | 58 |
| guard-true | 18 | 11 | 7 |
| conjunct-dropped | 10 | 1 | 9 |
| clause-dropped | 3 | 1 | 2 |

[R] `mut-p2/analyze.py`: every mutated Viper line is also a line of the frozen base's Viper of the same file and mode (0 mutants on a new or changed line), as expected: the added rows are automatic loop invariants with category `internal`, which the tool does not mutate.
[R] `--new-vs` the base corpus (`S/base/vpr`): 100 groups, 69 unkilled: 8 NEW, 61 old (`mut-p2/owed.md`, `owed.log`).

The 8 new groups:
| group(s) | test, rows | reason no twin is owed by this part |
|---|---|---|
| 7: assert-dropped, guard-true (assert, invariant), clause-dropped, bound-widened x3 | negative/loop_keep_predicate_call_written_wrong.c, V177 and V190-V192 | the definedness rows of the user's invariant `.. && s.a[2] == 3` (index bound, read permission of `s.a[2]`); the twin breaks the value (V192's dropped clause is killed), not the bound or the read. Base emits the same lines [R]; the shape is new only because no corpus test has this form [I] |
| 1: exhale-dropped | negative/loop_keep_bool_pointer_wrong.c, V167 | the scope-exit exhale of the `bool` member `s.g`; no exhale-dropped mutant is killed here (0 of 213); new only for the `bool` leaf [I] |

## 3. Hand mutants (c23, direct Silicon here, one at a time under memrun; `mut-p2/hand.py`, `hand.sh`, `hand.tsv`, `hand2.tsv`)
"added rows" = the kept-value `forall` invariants base lacks; "guards" = widened scalar guards set back to `none < kv && kv < write`. The diff base/c2 of each positive is exactly these two shapes [R].

| positive | added rows dropped | guards set back |
|---|---|---|
| struct_array_loop_cell_store | 1 error | none there |
| struct_array_loop_store | 1 error | **VERIFIES** (2 guards, each alone and both) |
| range_struct_loop_keep | 1 error | none there |
| matrix_depth3_loop_reach_keep | 1 error | none there |
| loop_keep_two_params | none there | each alone 1 error, both 2 |
| loop_keep_static_locals | 1 error | **VERIFIES** (1 guard) |
| loop_keep_bool_pointer | row 1: 1 error, row 2: 3, both: 4 | none there |
| beyond the six: | | |
| doc loop_keeps_members | 1 error | 1 error |
| loop_keep_call_arguments | 4 errors (all 5 rows together) | none there |
| loop_keep_global_elem | 1 error | none there |
| loop_keep_held_global_local | **VERIFIES** | 1 error |
| loop_keep_member_steps | 1 error | 2 errors |
| loop_keep_named_objects | 2 errors | 1 error |
| loop_keep_value_param | none there | 2 errors |
| loop_keep_bare_pointer, _param_member_local_store, _predicate_call | no added row, no widened guard (they pin items 4, 5 and "Not built") | |

The three VERIFIES are redundant for those programs' claims, not holes: struct_array_loop_store claims `s.a[2]` only (its guards are on `s.n`, `t.n`), static_locals claims the element `s.a[1]`, held_global_local claims `s.m` (its added row keeps `ga[k].y`, which it does not claim). Each shape is killed by another positive above. No test change is needed; if one is wanted, the cheapest is a claim on `s.n` in struct_array_loop_store (`CERASTES_CHECK(s.a[2] == 3 && s.n == 5)`, [I], not run).

## Not run
The hand mutants in C++20; per-row drops for the eight "beyond" programs (all rows at once only). Counsel calls: none. Processes: none of mine left, here or in the lane (`docker top`: 0 with mut-p2).

## 4. The held global array (orchestrator's gap, question 2262's second half) - for Commit 2L
New, untracked: `tests/memory/loop_keep_held_global_range.c` (`f(k)` holds `ga` by `owns(ga)`, the loop writes `s.n` of a local `struct S`, claims `ga[k].y == 7` in a `check` and in `ensures`; verified, native-ok) and `tests/memory/negative/loop_keep_held_global_range_wrong.c` (the loop writes `ga[k].y`; check @ L32; the postcondition is not reported after the failed `check`).
- `cerastes_owns_range(ga, 3)` could NOT be used: [R] rejected `cerastes-unsupported_annotation` ("of something other than a pointer parameter ... a global ... M8"; decision 0037), so the holding is `owns(ga)`. The kept row is the range `[offset_of(ga), offset_of(ga) + 3)`.
- [R] `rt2.py` on frozen/c2 (`test-mutator/r12.log`): 12 passed, 0 failed, both modes, native-ok clang 2 / GCC 2; positive 6.7 s (c23), 6.4 s (c++20), twin 7.2 s, 6.7 s. `--check-headers tests/memory`: 10500 of 10500.
- [R] frozen/base on the positive, both modes (`r12-base-*.out`): a false alarm, check L32.
- [R] Hand mutant (c23): the two added rows (`ga[k].x`, `ga[k].y`) dropped together: 1 Silicon error, so the positive fails without them (`mut-p2/hand3.tsv`). The one widened guard there (`s.m`) was not mutated.
