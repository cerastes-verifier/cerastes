# test-mutator-b report 2 (S14 session 2): question 1424's tests, Audit F's tests and fixtures, the Part F mutation lane (prepared, not started)

## 1. Question 1424 (done)
`tests/memory/negative/pred_walk_reject_keeps_{divide,remainder,shift,index,take,drop}.c`: edg-backend-b's six drafts, one header line changed (now "Pre-registered from question 1424 ... before this file's first run"). One refused term each, `twin:` exists; each gives exactly one error at its `expect:` line in c23 and c++20 [R: `test-mutator-b/rej.sh`]; `run_tests.py` 12 passed [R: `rt4.log`], on `build/cerastes` 71476ae1.

## 2. Audit F's tests (done)
- [R] a. `pred_walk_contents.c` and `negative/pred_walk_contents_order.c` now read `int v = n->value;` and use `v`; both still give their expects (the `expect:` line did not move: the clause stands above the loop).
- [R] b. New, on today's build (71476ae1), c23 and c++20 as expected (`C3/run.sh`, `C3/check.py`):
  `pred_walk_ghost_stays_put.c` (e2) + `negative/pred_walk_ghost_stays_put_fact.c` (the `else` package, `invariant-preserved` at the clause, ONE error);
  `pred_walk_reopened_empty.c` + `negative/pred_walk_drop_empty.c` (l3: K2's leak row the only report);
  `pred_walk_contents_written_length.c` (x3) + `negative/pred_walk_contents_written.c` (x2, `postcondition`);
  `pred_walk_nested_rest.c` (n8) + `negative/pred_walk_nested_rest_post.c`.
- **Differences from your wording:** e1 as the audit wrote it gives three errors (an invariant, the clause, the `ensures`); my twin is e2 with `&& j == 0` in the second condition, which fails at the `else` package alone. l3's positive twin is new (the cursor's empty instance opened and folded again). n8 and k1 got a postcondition twin.
- [R] `pred_walk_clause_negated_guards.c` (k1) + `negative/pred_walk_clause_negated_guards_post.c`: on 71476ae1 both exit 3 ("Quantified arguments can only be used directly", as Audit F says); on il-analyst-l-c's build (`il-analyst-l-c/bin/cerastes`, f7a13310) verified / `postcondition @ L44` (the line predicted before the run), both modes, and the positive's Viper lints clean there. All 14 files of point b and the contents pair were rerun on that build: 28 runs, 0 differ.
- [R] c. Fixtures `tests/viper-smoke/memory/s14f_walk{,_own_back_edge_fail,_end_row_fail,_wrapper_row_fail,_giveback_liveness_fail}.vpr`: the encoder's Viper of `pred_walk_break.c` cut to the walk's method (two ghosts, a `break`), each altered one failing at one row; `run_tests.py` 5 passed (`rt5.log`). Generator: `test-mutator-b/fx/mk.py`. No step-liveness fixture: K2 has no such row (Audit F finding 4, listed with its reason).
- [R] `--check-headers` 13979 ok; `lint_viper.py` over the lane's Viper (all `pred_walk_*` and the four `own_walk_{cond_flag,callback}` tests, 124 files, before the build of the fix) clean.

## 3. Mutation lane (prepared, NOT started)
- `test-mutator-b/lane/run.sh <dir with cerastes and cerastes-fe> [classes]`: freezes the binaries, rebuilds the list (`list.py`), regenerates (`regen.sh`, no Silicon), `viper_mutate.py` (walk classes, 6 jobs, `MEM_ONE=34G memrun`), session 1's `failing_rows.py`/`analyze.py`/`classify.py`/`rowdrop.py`, then `k2drop.py` (new, your point d).
- List now: 64 tests (24 verified, 40 error), 17 rejected left out.
- **Mutants: 294 walk mutants** [R: `--count-only`; was 256 before Audit F's tests] **and 237 of `k2drop.py`**: the `else` package dropped 85, the `w_g := w_n` of one update site dropped 85, the give-back's condition row(s) dropped 67. **About 530 mutants; 25 to 35 minutes at 6 jobs** [I: about 730 Silicon runs of 10 to 18 s].
- The two marked rows: they are two map rows of one `fold` statement, so there is nothing to drop in the Viper; `k2drop.py` names the tests whose base run reports through each (`fold.failed[assertion.false]`, `[insufficient.permission]`), or `NO TEST`.
- Not in the count: the row classes `--rows expected` (about 400 more, about 20 minutes); say if wanted.
- `viper_mutate.py` itself is unchanged (no new self-test owed).

## Counsel, processes
No counsel calls. One stop on your word at 15:13Z to 15:17Z: my running c++20 pass was killed with its JVMs (only processes of my own) and rerun after the restore; nothing else of mine read `$W/tests` or `$W/scripts` in that window. No process of mine is left.
