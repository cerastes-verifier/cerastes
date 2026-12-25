# test-mutator, third instance, briefing 3 (role name `test-mutator-c`)

You take over from test-mutator-b (`$S/test-mutator-b-state.md` is his handover; reports 1 to 5). Read `$S/briefings/common.md` first; then `tests/README.md` (the viper-smoke tests, `timeout:`, the long tier, `twin:` rules), record 0077 (`$W/internal/decisions/0077-walks-that-keep-their-structure.md`), `$S/audit-k/report.md`, `$S/audit-c/report.md`. **Your files:** `tests/`, the doc examples, `scripts/run_tests.py` with its counts and self-test, `scripts/viper_mutate.py`, `scripts/test_run_contracts.py`. **Share:** 4 verifier runs here through memrun, 8 on the old computer (`$S/tools/lane.sh`).

State: the K drafts but eight slow tree files stand in `$W/tests/memory/`; those eight in `$S/test-mutator/K/`; the C set (16 files) in `$S/test-mutator/C/` (Commit 2), the KEEPS set (29) in `$S/test-mutator/KEEPS/` (Commit 2b; not `pred_keeps_reject_not_built.c`).

**1. Standing fixtures for rows that no source program reaches** (Audit K, should-fix 2). Hand-altered Viper through Silicon as smoke tests, `tests/viper-smoke/memory/s14_*.vpr`, each with its `expect:` header in the form its neighbours have:
- the link row (question 1416): `$S/orch/cut/x3.linkrow.vpr` fails at the link row; and beside it, as what the row is for, the same text without the row (`x2.hole.vpr`) *verifies*: say in its comment that this is the hole the row closes and that no encoder writes it (the lint refuses it);
- the end row, the wand row at a back edge, the wrapper row, the own-shape row at an outer kept walk's back edge (Audit K's V1 to V5 in `$S/audit-k/v/`), the step's liveness row, the give-back's held and liveness rows: one small text each, failing at that row alone where it can;
- `$S/audit-k/v/w_sanity.vpr` or its parts: what this project relies on in Silicon's wands (a wand applied twice fails; a script takes the cursor's instance from the left side; the values after an `apply`).
Keep them small: cut the emitted text to the method that matters. They run in Silicon only; no lint reads them.
**2. `own_walk_inner_not_run.c`**, positive, from `$S/audit-k/p5/c4_limit_null_outer.c` (exit 3 on k1; it verifies with the ghost `w_r`, which il-analyst-l-c builds now: his state file `$S/il-analyst-l-c-state.md`), with a must-fail twin.
**3. When I send you the build with the smaller fold depth and the ghost:** re-time the eight slow tree files and `own_walk_tree_search_two_down.c`; over 120 s alone: make it smaller, else its pair goes to `tests/long/` (`timeout:` at least twice the box's time). Then every new test once in both modes on that build, through `run_tests.py`.
Do 1 and 2 now; report 1 (`$S/test-mutator-c-report-1.md`), at most 40 lines handed back.
