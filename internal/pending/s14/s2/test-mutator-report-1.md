# test-mutator report 1 (S14 session 2): Part F tests, harness, port

## Outcome
The Part F tests and the port stand in tests/ and every one reports exactly what its header says, both modes [R: `test-mutator/all.check` 124/124, `rp` 10/10, `rt.log`/`rt2.log`], on the binary copied from `build/cerastes` at 14:29Z. No existing `expect:` line or golden changed. Nothing staged or committed.

## Files (all new unless said)
- **Commit 3:** `tests/memory/pred_walk_*` and `tests/memory/negative/pred_walk_*` (61 files), `tests/memory/own_walk_{cond_flag,callback}.c` and `negative/own_walk_{cond_flag_null,callback_null}.c` (K1); changed: `scripts/test_run_tests.py`, `scripts/viper_mutate.py`, `scripts/test_viper_mutate.py`.
- **Commit 4:** `tests/memory/verifast/push_all.c`, `tests/memory/negative/push_all_{get_count_wrong_result,no_bound,no_keeps,wrong_count}.c`.
- Sources: `build/s14/s2/test-mutator/F/gen.py`, `P/twins.py`.

## What the first runs changed (question 160: new tests' own lines; each header says so)
- `count_node_consumed`: two `leak` rows at the brace (the ordinary row beside the script `fold`'s).
- `break_open`: `permission` + `postcondition` at the `return`, not `leak` at the loop; `nested_break_open`: `leak` + `permission` at the OUTER brace. K2's own row is reached where the cursor's instance is consumed behind the walk: `pred_walk_drop_rest`, `pred_walk_nested_drop` (both `leak` at the walk's brace).
- `limit_second_from_cursor`: `permission`, not `invariant-entry`.

## Findings for the orchestrator (recommendation first)
1. **False `leak`, fail closed** [R: `probes/shape_same_ok.c`, `vprk/shape_same_ok.vpr.map` line 264]. A walk inside a walk of the SAME list whose two clauses have one shape (both `(count <= MAX - x, whole == x + count)`): the inner walk's row `w_r ==> perm(W(w_c, w_h, w_g)) == none` at the outer back edge can meet the OUTER loop's wand (args can coincide: null, head, same ghosts). A correct program is rejected. Pinned: `pred_walk_limit_same_shape.c`. Recommend: keep as a listed limit (M8), name it in record 0077 and to Audit F; a fix is il-analyst-L's.
2. **Record 0077 item 9 / 1410 is too wide for K2** [R: `pred_walk_nested_same.c` verifies]. A walk inside a walk of the same user-predicate list verifies when the inner clause carries the count and the outer measure is the count; `termination` is what K1's instance measure gives (with K2 and nothing carried: `invariant-preserved` + `termination`, `pred_walk_limit_same_list.c`). Record text owed; Audit F should look at it.
3. **Item 7's sentence "item 6's row reports it at the loop"** does not describe a `break` with the node open where the `ensures` needs the list: the `return`'s rows fail first (fails closed). Wording only.
4. **A freed pointer cannot reach a ghost** [R: `r2/pred_walk_count_clause_freed.*.txt`]: record 0070 item 11 refuses the loop (`unsupported_statement`) before; no twin. Its line differs by mode (c23: the `while`; C++20: the invariant), older than S14.
5. Smaller, all fail closed: a `bool` getter whose body is a `?:` is C++ only (in C it gives `int`): `pred_walk_getter_bool.cpp`; a getter returning a pointer to a structure does not exist, so "returns a pointer" means a callback getter; under `cerastes_whole` it is refused (edg-backend's table).

## Harness
- `viper_mutate.py`: `MARKED_IDS` = the three brackets, every other refused; `map_errors` as the driver (identical rows once; two marked rows by Silicon's reason; any other pair a problem, where it took the union before). Walk classes: K2's wand sides, give-back guard, `package (`, and `w_g := w_n` skipped before a jump's `w_c := v`. Run on real K2 Viper (b1, b2, a nested program): walks, give-backs, steps and link rows found, none unmutated. Self-tests: 100 OK, with a Silicon run over a K2 walk in which every walk mutant is killed.
- `run_tests.py`: **no change**: it reads no id column of a map [R: its only map use is the file field, `vpr_problems`]; `package.failed`/`apply.failed`/`wand.not.found` are in its tables already.
- `NOT_BUILT` and `test_the_macros_that_are_not_built_are_refused` removed; `PROGRAM` holds a K2 walk with both macros; `TwoReadings*` 9 OK.

## Refusal and pin coverage
Each KeptReject text of edg-backend's table has a pin (`pred_walk_reject_{assign,call,cond_assign,free,fold,goto,inner_assign,inner_loop,no_assignment,store_link}`; texts read [R: `fe8`, `fe9`]); `pred_walk_reject_old.c` pins `cerastes_old` (two errors). The 40 committed `pred_keeps_reject_*` give identical output on the new build in both modes [R: `reject-before` vs `reject-after`]; none rested on the "not built" text. `pred_keeps_reject_not_built.c` is now the positive `pred_walk_count.c`.

## Part P
- VeriFast on a copy of the original (`~/Documents/verifast/bin/verifast`): `-c -disable_overflow_check` (testsuite.mysh:451) `0 errors found (87 statements verified)`; `-c` alone: `Potential arithmetic overflow ... (i + 1) <= INT_MAX` at (98,10-12).
- Port: all seven functions; `while (n->next != 0)` is `for (;;)` with `break` (dereference in a K2 condition is not built); 12 s a run. The page/`differential.md` row is the orchestrator's.

## Runs
- `run_contracts.py --sweep` over the 5 new programs with `main`: level 1 5 same at -O0/-O2; level 2 all 5 "refused: does not build with the opt-in" (`a value parameter used in a postcondition must be const`); 0 stopped or different.
- Longest new test about 16 s; none for the long tier.
- **Not run:** `viper_mutate.py` lane over the new must-fail tests (due after Commit 3); `test_run_tests.py` whole; `check.sh`; the lint over these tests' Viper.
- Counsel calls: none. No process left. One slip: a `--keep-vpr` probe wrote `shape_same_ok.vpr{,.map}` into the worktree root; moved to `test-mutator/vprk/`.
- My context is past 300k tokens: a later task needs a fresh instance (state: `test-mutator-state.md`).
