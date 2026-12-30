# lint-owner report 2 (S20 session 2): audit DL's should-fix, checked against e2

**Outcome: fixed and clean. No decision needed.** `below_ghost_problems` now calls `viper_loops(src, d, blank_ok=True)` (scripts/lint_viper.py:17590).
Patch `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20/build/s20/s2/lint-owner/3l-final.patch` (replaces the first; against HEAD 8c3676888e, scripts/ only; `git apply --check` passes). Ref `refs/tmp/s20-s2-l2` = 19e0be7d6d. [R]

## Added
- `scripts/testdata/below/strlit_in_loop.{c,vpr,vpr.map}` (audit DL's smallest program, emitted by e2 in C23) and its line in the README.
- `BelowGhostTests`: the text among the real ones, and `test_a_loop_whose_literal_rows_are_blanked_is_still_the_loop_of_its_ghost` (clean; own `li <= i` dropped or weakened is refused).
- `BelowClassTests`: the text among the files (1 ghost, 1 row), and a new assertion that the real lint takes every file before it mutates. Without it the class test passed with the fix removed: lint_mutate skips a file the lint refuses and exits 0, and its "all clean" line also comes from the blind run.
- With the fix removed: 2 failures in BelowGhostTests, 1 in BelowClassTests [R].

## Checks [R] (logs in /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20/build/s20/s2/lint-owner/)
| check | result |
|---|---|
| testdata/below: the 4 earlier .c files re-emitted by e2 | .vpr and .map byte for byte the stored ones |
| the four programs of audit DL (strlit_in_loop, const_table, dowhile, lit_nest), both modes, e2 | 8 clean, all with `li_` |
| e2 self-test files with `li_` ($S/e2/st, finished 14:59:57Z) | 14 clean |
| the 80 test texts and 18 program texts of report 1 (e1; e1 and e2 identical on tests), with the new lint | clean |
| `below-*` over the 8 and the 14, all mutants | 190, none clean |
| test_lint_viper: BelowGhostTests ReadTriggerValuesRowTests ArrayQuantifierTests LoopRowPresenceTests LoopPlaceTests | 65 OK |
| test_lint_mutate: BelowClassTests RdtrigClassTests LoopClassTests (memrun, CERASTES_JOBS=1) | 10 OK |
| the two whole suites, the whole-corpus lint | not run (the orchestrator's) |

## Note
The lint does not check the owner's cap of three members of one scalar type: a fourth bounded row is an invariant Silicon proves, so it costs time only.

Counsel calls: none. Processes: none of mine left. Worktree `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20/build/s20/s2/l-wt` stays for your cleanup.
