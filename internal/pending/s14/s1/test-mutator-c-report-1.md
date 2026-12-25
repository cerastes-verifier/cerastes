# test-mutator-c, report 1 (S14 session 1): points 1 and 2 of briefing 3, and the walk classes of viper_mutate.py

**Outcome: all three done. 12 Viper fixtures pass, the inner-not-run pair is as expected on the ghost build, 91 mutation self-tests OK. The walk lane is prepared, NOT run.**
[R] = run or read by me this session; [I] = inferred. `W` = the worktree, `S` = W/build/s14/s1.

## 1. Fixtures, `tests/viper-smoke/memory/s14_*.vpr` (new, uncommitted) [R: `run_tests.py -j 4`, 12 passed]
Generator: `S/test-mutator-c/gen_smoke.py` (emitted Viper of three small walks from frozen/c1, cut to one method, one insertion each; `S/test-mutator-c/emit/`). Each fails at its row alone.
| file (`s14_` ...) | expects | row |
|---|---|---|
| `walk` | verified | the unaltered text the `walk_*_fail` ones alter |
| `walk_step_liveness_fail` | assert L264 | the step's liveness row of `w_p` |
| `walk_giveback_held_fail` / `..._liveness_fail` | assert L309 / L312 | the give-back's held and liveness rows |
| `walk_own_back_edge_fail` | assert L272 | the walk's own-shape row at its back edge |
| `walk_wrapper_row_fail` | assert L273 | wrapper row |
| `walk_end_row_fail` | assert L353 | wand row at the function's end |
| `walk_loop_back_edge_fail` | assert L332 | wand backstop at an enclosing loop's back edge |
| `walk_outer_own_shape_fail` (757 lines) | assert L610 | own-shape row at an outer kept walk's back edge |
| `link_row_fail`, `link_hole` | assert L183; verified | question 1416 (x3 and x2 of `S/orch/cut`, cut to `nodes_cut`); `link_hole` says it is the hole |
| `wand_reliance_fail` | `apply:wand.not.found` L20, assert L52 | applied twice; the script takes the left side's unit (positive assert); values behind `apply` |
The altered lines are not things an encoder writes (said in each). The rows are c1's text: they test Silicon, not the current encoder. Token-layout test over viper-smoke OK; `--check-headers` 13626 of 13626 [R].

## 2. `tests/memory/own_walk_inner_not_run.c` + `negative/own_walk_inner_not_run_unguarded.c` (new)
- On il-analyst-l-c's side-tree build (copied; its Viper holds `w_r_`): positive verified in c23 and c++20 (12 s); twin `null-dereference` at L21 only, both modes [R].
- On frozen/c1 the positive exits 3 (`internal check: the kept part of this loop's walk`) [R]: **commit it only with the ghost.** (`W/build` also lacks it.) [I]

## 3. `scripts/viper_mutate.py`: five classes for a kept walk (the coordinator's item; Audit KL S1)
`walk-giveback-dropped`, `walk-giveback-moved`, `walk-step-dropped`, `walk-linkrow-dropped`, `walk-wc-dropped`; self-test `scripts/test_viper_mutate.py`, 91 OK with real Silicon [R].
- Positive identification (`walk_shapes`): give-back = an `if` whose guard holds `perm(W(w_c_N, w_h_N)) > none` over one `PW_`, ending in `apply` and `unfold PW_(w_h_N)`; step = `if (x != w_p_N) {` holding `package acc(PW_`; link row = `assert (w_p_N != null) && (` in a step; wc = `w_c_N := x` right behind a step and before a `goto`. A walk with no give-back or step found is named on stderr (none on the 86 walk tests [R]). **K2's give-back is not matched** (its guard and wand differ): Part F must extend it; the stderr note will say so. [I]
- A `verified` test is now a case, for the walk classes only and only where its Viper holds a walk; a mutant that still verifies is its survivor. No link-row mutant for it.
- Equivalent mutants are not generated: a step no advance precedes (a `return` before the advance: guard false), a `break`'s `w_c :=` (the label states it again), a move past `x := <literal or name>` the block does not mention. Found by the spot check below [R].
- `--summary` lists every surviving walk mutant by test: read those lines, not only the (class, shape) groups of `--owed`, which one killing test hides.
- "Moved" past a row that does not read the list is equivalent and will survive [I]; so Silicon cannot see Audit KL's B1 (a give-back between leak rows): that stays the lint's.
- Spot check (2 tests: `own_walk_return`, `own_walk_two_before_return`, not the lane) [R]: give-back dropped 4/4, moved 4/4, step 3/3 killed; survivors the back-edge link row and the `return`'s `w_c` of the negative, whose path already fails at its link row [I].

## The lane (after Commit 1; not run)
`bash S/test-mutator-c/lane/run.sh` (regenerates the Viper of `tests/memory{,/negative}/own_walk_*.c` with `regen_vpr.py`, then the five classes, 4 jobs, memrun; results in `lane/walk-mutants.{jsonl,summary,err}`). Today 351 mutants over 86 tests with Viper (6 rejected tests skipped) [R: `--count-only`]. Silicon stops at 300 s a run: slow tree walks come out `invalid`, not survivors. Needs `W/build` of Commit 1 (with the ghost), else `inner_not_run` is "base differs".

## Not run
`test_run_tests.py` and `run_selftests.py` (they rebuild `build/`; `run_tests.py` itself is unchanged). The lane. Point 3 of the briefing (waits for the orchestrator's build).

## Counsel calls: none. Processes: none of mine left [R: ps].
