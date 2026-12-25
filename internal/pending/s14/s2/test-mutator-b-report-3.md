# test-mutator-b report 3 (S14 session 2): Audit F's second part, the Commit E drafts, the lane's state (after report-2.md)

## 1. The step's `else` package (done)
- My e2 form is removed (both files): its ghost `0 <= j` never changes, as Audit F says; it pinned nothing else.
- [R] `tests/memory/pred_walk_ghost_stays_put.c` (p/e3.c) verified; `negative/pred_walk_ghost_stays_put_fact.c` (back edge: e3 with `&& j == 0` in the second condition, one error, line 39; e1 as written has two further errors), `..._jump.c` (p/e4.c: TWO `invariant-preserved` rows at line 43, the old wand's condition and the new fact; `ensures` weakened so nothing else fails), `..._null.c` (p/e6.c, one error, line 38; `ensures` shortened). c23 and c++20.
- [R] Altered Viper (`assert false` first inside the inner `if` of the step's `else`, c23, `C3/else/run.sh`): all four REACH the block (jump: the `break`'s block, not the back edge's, where the cursor moves).
- [R] With `k2drop.py`'s "else package dropped" (`C3/else/drop.py`): each of the four is killed (positive: a new `leak`; the three twins lose their `invariant-preserved`). One survivor: the back-edge block of the jump test, which it never reaches.

## 2. cb6 and j6d (done)
`pred_walk_callback_beside.c` + `negative/pred_walk_callback_beside_replaced.c` (`postcondition`); `pred_walk_if_return.c` (p/j6.c) + `negative/pred_walk_if_return_dropped.c` (p/j6d.c, `leak` at line 49). No committed test had the form (a walk under an `if` with a `return` behind it).
[R] 16 runs of points 1 and 2 match on il-analyst-l-c's build (f7a13310); Viper of all Part F tests (138 files) lints clean; `--check-headers` 13985 ok. Audit F's note 7 (the move in the `for` step) got no test from me.

## 3. Commit E's set, under `test-mutator-b/E/tests/` (NOT in `$W/tests`)
- 39 files (`memory/`, `memory/negative/`) and `E/tests/DELETE.txt` (the pin). il-analyst-l-b's 21 (his latest: `[[maybe_unused]]`), his `twin-exempt:` lines replaced by real twins, and 18 of mine: a `_wrong_value` twin for each positive he had exempted (the exchange gives cells and no value: `postcondition`), a freed head, a reassigned parameter pair, a kept walk with the result and over a tree, a `return` in a walk, a second-node result, and the two committed mends (`_unfold`, `_list`: comment lines only; `_unfold` now has a must-fail twin, `_list`'s exemption names the new path). The pin is `memory/own_walk_block_site_contract.c` (`verified`); no other committed `expect:` line changes. The 18 are optional beyond the twin rule (drop with their twins' exemptions if too many).
- Every `Pins:` line names 0071 item 6. Note: `_unfold` itself had no `twin:` line; the line naming it was the pin's.
- [R] `run_tests.py` over the set in a mirrored tree (`E/sim`, binaries `frozen/e1`): **150 passed, 0 failed**, native-ok clang 34 and GCC 34 (`E/rt.log`). The wrapper `E/sim_run.py` switches off the harness's two EDG stamp checks for that mirrored tree only.
- After moving them in: delete the pin, run `run_tests.py` on the set and `--check-headers`.

## 4. Mutation lane: ready, NOT started
`test-mutator-b/lane/run.sh <dir with cerastes and cerastes-fe>`. [R] On today's tests: 70 tests (26 verified, 44 error), **326 walk mutants + 264 of `k2drop.py`** (else 93, ghost update 93, condition row 78); [I] 30 to 40 minutes at 6 jobs. Results in `lane/`: `walk-mutants.{jsonl,summary,err}`, `analysis.txt`, `classify.txt`, `rowdrop.txt`, `k2drop.txt` (killers, survivors, the two marked rows). `viper_mutate.py` is unchanged. My context is large: a fresh instance can start and read it (session 1's `test-mutator-d-report-4.md` says how).

## Counsel, processes
No counsel calls. No process of mine is left.
