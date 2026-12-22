# test-mutator-b (S11 session 1, the fast path): Part B's tests, pre-registered; then Part A's mutation lane and Part U

Read first `$S/briefings/common.md`; `$S/test-mutator-state.md`, `$S/test-mutator-report-3.md` and
`$S/test-mutator/prereg.md` (the house style and what exists); the plan §1 (V-B), §2 (19b), §4 (your bullet); record 0065
item 19 "Amended by S11", 19b; `internal/pending/s11/planning/spikes.md` spike 4 with `spike4/`; `tests/README.md`. Role
`test-mutator-b`: reports `$S/test-mutator-b-report-<k>.md`, state `$S/test-mutator-b-state.md`, scratch
`$S/test-mutator-b/`. You own `tests/`, the harness and `$S/tools/unit_switch.py` from now on (the first test-mutator is
retired). **You have no verifier run until the orchestrator gives you the slot**; `native-ok` builds and no-Silicon emission
are fine.

**What Part B gives back** (19b): a call in a loop that needs a block's token (a callee that takes and returns
`cerastes_owns_block`) while **another pointer root of the loop is null at its entry**. Today the guard of the token place
says `block_of(A) != block_of(O)` with no null test, `block_of(null)` is unconstrained, and the place is off falsely.

**Step 1 (now): about 12 files `tests/memory/heap_loop_null_root_*.c`**, both modes, twins under `negative/`,
pre-registered in `$S/test-mutator-b/prereg.md` before any run:
- positives: spike 4's three programs (`r1_param_beside_null_param`, `r2_local_beside_null_param`,
  `r2b_local_beside_null_local`) in the house style, and a `char` or array variant;
- twins, each failing at its own row for one cause: a false check after the loop; the borrowed block never freed (`leak`); a
  callee that keeps the block inside the loop (the back edge reports); two roots that are **one block and both non-null**
  (as before 19b: say what the base reports and that it stays).
Predicted on `$S/frozen/a1`: the positives fail with `permission` at the call; the twins as written or with that
`permission`. Report 1 when they are written, with what each needs run. Hand back: you are resumed with the slot.

**Later (not now):** each new file once on Part B's frozen binary; after Commit 1, its mutation lane (`viper_mutate.py`) and
Part U; the orchestrator briefs each.
