# test-mutator-d state: DONE (reports 1 to 5); handover for session 2 (S = build/s14/s1, D = S/test-mutator-d)
## Mine, uncommitted, for Commit 2
- tests/memory/own_walk_return_inner_loop_advanced.c, tests/memory/negative/own_walk_return_inner_loop_advanced_post.c
- tests/memory/negative/own_walk_for_step_null.c (comment, line 5); the 40 tests/memory/negative/pred_keeps_reject_*.c (copied in by the orchestrator)
- scripts/viper_mutate.py, scripts/test_viper_mutate.py (landing steps)
## For Part F (session 2)
- S/test-mutator/KEEPS/tests/memory/negative/pred_keeps_reject_not_built.c: NOT in the tree (its refusal text names Part F). Part F turns the form into a positive: the orchestrator's or owner's word.
- pred_keeps_reject_old_getter.c: refused by record 0070 item 9, whose text says "in a loop invariant" for an expression in the clause (wording only).
- Audit CB note 5 (clause dropped where no body is read) has no test.
## Owed by the walk mutation lane (D report 4)
- Not mutated: the 7 long-tier walk tests (tool's 300 s Silicon limit); Commit 2's cursor-in-condition set (tests/memory{,/negative}/own_walk_cond_*, _for_*, _reject_cond_*); K2 walks (not built).
- No program reaches the block rows of the step's fold; step liveness, item 6's shape rows and give-back held/liveness rows rest on tests/viper-smoke/memory/s14_*.vpr.
- The give-back's "block freed" (`tok`) row decides the message only.
## How to run the lane again
- D/lane/run.sh (frozen k2, copies in D/lane/t, list.txt; regeneration step: scripts/regen_vpr.py --out D/lane/vpr --cerastes <frozen> --only $(cat list.txt)); about 62 min at 4 jobs. Then D/analyze.py (by class and place), D/failing_rows.py, D/classify.py, D/rowdrop.py. Paths are fixed to this session's directory.
## Processes: none.
