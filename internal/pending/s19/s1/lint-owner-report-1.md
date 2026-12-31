# lint-owner, S19 session 1, report 1

## Outcome
The lint of items 1 to 5 is written and its two suites pass. The lint over Part A's regenerated Viper is NOT clean.
(W = .claude/worktrees/s19, S = W/build/s19/s1, T = S/lint-tools.)

| lint over S/c2-regen (19893 files) | findings | files |
|---|---|---|
| W's lint as it stands | 3823 | 492 |
| with the drafted patch T/sep-string.patch (not applied) | 2722 | 116, each with `var lm__` |

W's lint by kind: 1718 least names, 903 string argument, 502 "`Perm` local is assigned", 444 quantifier shape, 210 separation rows,
46 "read behind a statement". With the patch: 1718, 12, 502, 444, 0, 46.

## Two things only you can decide
1. **Apply T/sep-string.patch** (two functions outside S19's column, in no row's column; I did not touch them).
   - `lint_instance_lists`: the whole row of 0076 item 16 stands before the separation rows. Item 11 names this rule; it must pass over an
     amount's assignment. Example: pair22_cross_separation.vpr:208, `amt__1 := ..` stands between.
   - `_string_call_problem`: its "temporary" is `t__` only, so `mn__1 := ..` between the ghost length and the call is refused.
     Example: fnptr_str_buffer_no_zero.vpr:217.
   - It brings two tests (each with a refused wrong line; both fail without the patch). Commands:
     `git -C W apply T/sep-string.patch` and `cp T/fixtures-sep-string/* W/scripts/testdata/amounts/`.
2. **Least statements** (all 2722 that remain). Example: S/c2-regen's and S/c2-st's `e1e2e_rrcall_u2_meet_kept_fail` (c2-st lines 245 to 271).
   Base binds the whole minimum in one line right after the statements. The lowering now writes `mn__1` ABOVE them, then `var lm__0`,
   `inhale`, ..., then `mn__2 := (mn__1 < lm__0) ? mn__1 : lm__0`, `mn__3 := ..`, `t__8 := mn__4 / 3`. `lint_least` (0081 item 7) wants every
   `lm__` of the group in the one binding line. The other kinds follow from that refusal (the statements stay in the view, so their `inhale`
   and `forall` are read as ordinary lines and `lm__` has no value). Choices:
   - (a) `lint_least` reads the binding as the run of `mn__` steps after the group and follows the amount through the chain to the call
     (`_least_rows`). Unowned function; it gates `inhale` (default deny), so it wants an audit.
   - (b) the lowering writes the minimum over the least names as one binding line. The lint stays; whether item 11 ("one step of a minimum
     over .. a least local") allows it is the record's question.
   I recommend (a) if the record's one-local-per-step is meant for least names too.

## What the lint does now
- Looks through `t__`/`amt__`/`mn__` locals only, assigned once, and judges the value. Any other local is no leaf.
- New `lint_call_amounts`: assigned once; not read above; not taken by a second call; nothing that may change a permission between the
  assignment and its first reader; no `inhale`/`exhale` from there to the call; every step of a minimum is read.
- `_row_before` passes over an amount's assignment.
- The four lend-frame names, as you said, with accept and refuse tests.
- `lint_mutate.py`: 14 `amt-` classes (at the FRONT of `CLASSES`: `LendClassTests` pins the lend classes last).

## Where I read the record more widely (please check)
- Item 1's "between the assignment and the call stand rows, other such assignments and empty branches" is not true of the lowering:
  other arguments' calls and writes stand between an amount's rows and its own call (`f(x) + g(y)`). The lint refuses only `inhale`/`exhale`
  there. Fail-closed as I read it: the call's own `exhale` checks the amount. A wrong call or write placed there is not refused.
- `perm(lvloc(block_of(E)).lv)` with E an address term (a `static` local, a member), not only a variable, for those temporaries.
- A guard of a named amount may read the heap (never a permission): `amt__4 := ((!(v_p__0.v_ptr_int == null)) ? .. : write) / 3`.

## Evidence
| what | result |
|---|---|
| test_lint_viper.py (every class) | 3654 run, 0 failures (T/psuite3.log: 3895 with mutate, its 1 failure was in mutate, fixed) |
| test_lint_mutate.py (every class, after that fix) | 241 run, 0 failures (T/psuite4.log) |
| run_tests.py --check-headers | 16591 ok |
| testdata + viper-smoke, base lint against final | 27786 -> 27774, 0 new; the 12 gone are written-out minima in s33_b/s33_c smoke files |
| base Viper (19893), base and new lint | both clean (T/full-*-base.txt). New run is older than the last four edits: they relax, or narrow only what is new over base |
| time, -j1, same 259 files side by side | base 304 s user, new 310 s (+2 %), same 261 problems (T/t-*.time) |

The suites ran through T/psuite.py (a pool by class), not run_selftests.py, which rebuilds build/.

## Not run, and limits
- The whole-tree run at CERASTES_JOBS=1 (about 85 min): `CERASTES_JOBS=1 python3 W/scripts/lint_viper.py S/c2-regen`. I used -j8.
- lint_mutate's mutants over the regenerated tree (only over the six fixtures).
- A minimum that leaves out ALL leaves of one cell is not detected (as before: the call's `exhale` reports it).

## Files (uncommitted)
W/scripts/{lint_viper,lint_mutate,test_lint_viper,test_lint_mutate}.py; W/scripts/testdata/amounts/ (new, 12 files, needs `git add`).
counsel calls: none.
