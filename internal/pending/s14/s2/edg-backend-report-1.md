# edg-backend report 1 (S14 session 2): Step A (baseline), Step B (driver), Step C (reader of CERASTES_KEEPS)

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14, S = W/build/s14/s2.

## Outcome
All three done. The "not built yet" refusal is gone. A loop with the clause is attached to the VIR loop and refused at the clause when `vir::kept_walk` does not name it. The driver reads the two marked rows of a K2 `fold` line. With the tree as of 14:17Z (my changes plus the others' in-progress ones), all 6,318 rejection runs give the baseline's exit status and output [R: `S/edg-backend/rej-cmp.py base/rej-out edg-backend/rej-mid`: "6318 compared, 0 differ"; the command-line first line is excluded]. A valid K2 program still ended at the lowering's own internal error ("a kept walk that this lowering does not build") at the time of the probes: il-analyst-L's part.

## Step A, baseline `base` (cac04e8c37)
- `W/build` was NOT a complete build of HEAD: 16 ninja steps ran (lowered, prelude, emit, vir, check, lower, the driver's selftest, links) [R: `S/w-build-head.log`]. Only `doc/` was modified in W then.
- `tools/baseline.sh base cac04e8c37 12`: self-test 5,367 lowering cases and 1,684 rejection cases, 0 problems (18 s); regeneration 16,516 files expected and written, 0 missing (268 s); rejections 6,318 runs, 8,783 lines (77 s); rejtexts 6,318 runs, exit set [2] (61 s). Ended 14:16:26Z [R: `S/base/steps.txt`, `S/base-logs/`]. Frozen: `S/frozen/base`, `S/base-wt`.

## Step B, driver
- `src/driver/report.cpp`: `parse_position_map` accepts exactly `assert.failed[insufficient.permission]`, `fold.failed[assertion.false]`, `fold.failed[insufficient.permission]`; every other bracket is a malformed id. `map_errors`: the different rows of one line and id must be one, or exactly two, both marked, with different reasons; Silicon's reason picks the row; a third reason, any other pair, or three rows is a driver failure. One marked row alone accepts only its reason. The failure text for a marked row now says `the reason "X" that the row checks`. `report.h` comment updated.
- `selftest.cpp`: `test_marked_pair` (the pair, a repeated row, third reasons, the refused pairs, the refused brackets, five real Silicon texts). `cerastes --selftest`: 1062 checks passed [R].
- `silicon_output.cpp` needed no change. Real texts of the pinned Silicon [R: `internal/pending/s14/planning/vpr/results.txt`; `S/edg-backend/silicon/pkg_noperm.out`]:
  - `fold` assertion: `fold.failed` / `assertion.false`; `fold` permission: `fold.failed` / `insufficient.permission`.
  - `package` assertion, `apply` assertion: `assertion.false`.
  - `package` permission (my variant: the step script's `apply` removed): `Packaging wand might fail. There might be insufficient permission to access PW_nodes__1(w_h)` = `package.failed` / `insufficient.permission`. On the unmarked `package` row this is a driver failure (exit 3), which is item 12's `internal`.
- The map's writer needs nothing more: `posmap.cpp` already writes `[reason]` for any non-empty `expected_reason`, and il-analyst-V's `emit.cpp` takes the two rows on a script `fold`. The lowering must set them (il-analyst-L). Cosmetic, not mine: `src/viper/posmap.h` lines 17 and 31 still say "marked range row".

## Step C, reader (`src/backend/encode.cpp`)
- `read_keeps` returns the clause; `encode_loop_clauses` hands it out; the three loop arms attach it (`Builder::with_keeps`) BEFORE `predicate_loop_ok`, so the predicate-loop rules see its locals.
- `walks_user_predicate` uses `vir::is_walkable_user_predicate` (one definition with `kept_walk`).
- `settle_keeps_loops` runs at the END of the program (beside `settle_predicate_loops`, after `add_static_local_atoms`), not per body: a callee's contract can still grow until then. A body that had a report is not judged.
- Refusal texts, all `unsupported_annotation` at the clause, `` `CERASTES_KEEPS` <what> (record 0077 item 1: M8) ``:

| KeptReject | `<what>` |
|---|---|
| assigned_in_condition | on a walk that assigns its walking pointer `n` in the loop's condition |
| assigned_in_inner_loop | on a walk that assigns its walking pointer `n` in a loop inside it |
| assignment | on a walk whose walking pointer `n` is assigned other than by `n = n->next`, directly or through a local of the body initialized with `n->next` |
| no_assignment | on a walk that never moves its walking pointer `n` |
| call | on a walk that calls a function which may free memory, or whose contract holds an instance of a predicate or hands over a node |
| node_store | on a walk that writes a link, or stores a pointer to a node into memory |
| written_fold | on a walk with a `fold` or an `unfold` other than `CERASTES_UNFOLD` of `P` over `n` or over a local of the loop's body, and `CERASTES_FOLD(P(n))` |
| jump | on a loop with a `goto` or a label, or in a function with a `goto` |
| inner_loop | on a walk that holds a loop with an instance, a `fold` or an `unfold` that is no walk of this kind itself |
| form, no_instance, instances, cursor, predicate, mutual, keeps_clause | today's "on a loop that is no walk over a user's predicate (...)" text |

  Every row but the last was produced by a probe [R: `S/edg-backend/probes2/gen.py`]; `do ... while` and two instances give the last text. Often another older refusal comes first (a pointer that is not a holder: record 0070 item 11).
- One ghost-type tightening: a maximal getter-free part whose type is a pointer to a function is refused (in VIR it is an `Int` with `is_fn`, so `is_int()` let it through; item 11 says "integer, `bool` or sequence type"; `dec::range_of` throws on it). il-analyst-V's `check.cpp` already says the same [R: check.cpp `keeps_part`].

## The two questions of the briefing
**(i) A getter that returns a callback** (record 0076 item 24). Its application's VIR type is K: `Kind::Int` with `int_type->is_fn`; Viper's `pg_<g>` is `Int` with no range conjunct, so `pgw_<g>` must be `Int` with none (il-analyst-L).
- Accepted by the reader: `g(n) == g(n)`, `g(n) == NULL` / `!= NULL`, `g(n) == 0`, `g(n) == f` / `!= f` (a designator), in `when` or `then`. The designator and the null constant are `Const`s and stand as literals (no ghost), as in Commit 2b.
- Refused: bare, `!g(n)`, as an arm of `?:`, under `cerastes_whole` (item 24's position rule); `cerastes_old_value(g(n))`; `g(n) == fp` with `fp` a local callback (the tightening above).
- [R: `S/edg-backend/probes/gen.py`]. A boolean getter-free part that mentions a callback (`fp != NULL`) is still a `bool` ghost.

**(ii) `cerastes_old(x)` and `cerastes_old_value`: neither is accepted in a clause in any form probed.**
- `cerastes_old(k)`: the two errors a loop invariant gives (`unsupported_expression` "a conversion to or from a pointer type", `unsupported_type` "const void *"). `S14 s1 keeps/keeps-forms.md` R1 says `cerastes_old(x)` reaches the accepted path: it does not (also before my change).
- `cerastes_old_value(g(n))`, `n` a local: "an argument of ... that is not a bare parameter". `cerastes_old_value(g(h))` (another parameter, or the cursor when the cursor is a parameter): "an operation on a getter's value that `CERASTES_KEEPS` does not take".

## Decisions for the orchestrator (recommendation first)
1. Callback getters in the clause: keep them accepted (item 11 names any getter with that `requires`; item 24 allows the application in a loop invariant), provided il-analyst-L lowers `pgw_` as `Int` and one must-verify and one must-fail test show it; else refuse such getters in the clause (M8). Audit F's brief should name it.
2. The function-pointer ghost refusal follows the rule's words; opening `g(n) == fp` would be a rule-text change. Recommend: leave refused.

## For the others
- test-mutator: `test_the_macros_that_are_not_built_are_refused` (`scripts/test_run_tests.py`, `NOT_BUILT`) now fails as meant; `pred_keeps_reject_not_built.c` (internal/pending) pins a text that is gone. The 40 committed `pred_keeps_reject_*` tests are unchanged (inside the 6,318).
- lint-owner / harness: the three valid brackets above; a line may hold two rows of one id only when both are marked with different reasons.

## Not run
No regeneration comparison of the current tree (others' changes are in flight); no `check.sh`; no `run_tests.py`; `internal/encoding.md` and `tools/cmpspike.py` (Step D) not started. A K2 loop that the predicate-loop rules refuse at its keyword may also get my refusal at the clause (two errors): not probed, not changed.

## Runs and rules
- Counsel calls: none.
- One direct Silicon run through `memrun`. The first `cerastes --selftest` ran WITHOUT `memrun` (it runs three tiny Silicon programs; I noticed after): a breach of common.md rule 3; the second run was through `memrun`.
- No processes left (no java/z3 of this worktree) [R: `ps`].
- Files changed: `src/driver/report.cpp`, `src/driver/report.h`, `src/driver/selftest.cpp`, `src/backend/encode.cpp` (clang-format run on these four only). Nothing committed or staged.
