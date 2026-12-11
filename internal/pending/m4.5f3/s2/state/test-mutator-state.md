# test-mutator state (M4.5f3 session 2, Part B), 2026-12-11 (after report 2)
Done: report 1 (the 9 whole-function files); report 2: item 10's 6 files in tests/ (tests/memory/pred_seq_pair_two_nulls.c, negative/pred_seq_pair_{equal_not_null,one_instance,check_in_loop,check_after_loop,three_instances}.c), the retired tests/memory/negative/pred_loop_pair_two_nulls.c removed with rm (not git rm); 43 drafts under build/m4.5f3/s2/test-mutator/drafts/memory/ (list: part-b-tests.md §D).
Generators (one-shot, never re-run; edit files by hand): build/m4.5f3/s2/test-mutator/gen3.py, gen_pair.py, gen_rest.py.
Next: on the orchestrator's go + frozen build: run_tests.py -j 5 (timed, date -u) over the 9 + 6 files; apply the findings to the drafts; then `build/m4.5f3/s2/test-mutator/mv_drafts.sh` (moves drafts into tests/) on the orchestrator's word; second run; corrections only by hand with the reason in the header (question 160); then viper_mutate (own --vpr-dir test-mutator/mut/, <= 5 workers) + boundary checks when told.
Pins' tags/lines (drafts pred_seq_reject_*) are guesses: replace from the edg-backend's relay before moving.
Files changed in tests/: 15 new files + 1 removed (F3). Processes started: none.

## Update after report 3 (2026-12-11 02:20 UTC)
First run done on b1 (run1.out): findings in report 3 (A: counted-pair leak rows, STOP for F3's pred_loop_pair_back_edge.c; B: 9 il-analyst case defects). Four of my tests corrected by hand (nodes_get_sum_no_add, pair_equal_not_null, pair_one_instance, seq_sum_no_guard), all green. Open: pair_two_nulls.c and pair_check_after_loop.c wait for the lowering fix (A). Next on the orchestrator's word: apply report 3 §D to the drafts, mv_drafts.sh, --check-headers, second run. Runner invocations used: 1 + 4 reruns. No process running.

## Update after report 4 (2026-12-11)
Drafts revised (getter checks -> helper calls with `precondition` twins; unequal clause rewritten; pins tagged cerastes-*), moved into tests/ (mv_drafts.sh; drafts dir now empty); check-headers 8846 ok; front-end pass (silicon_timeout hook, scratch/fe2) clean in both modes. New pins: pred_seq_reject_clause_unequal_of.c, pred_seq_reject_check_getter.c. Next: second run on b2 on the orchestrator's word (63 Part B files + F3's 4); then viper_mutate (own --vpr-dir mut/, <= 5 workers) + boundary checks when told. No process running.
Addendum 2026-12-11: pred_seq_reject_check_getter.c Pins line: home Part G (item 17). OPEN: re-expect pred_seq_reject_clause_unequal_of.c (and add a `_concat` pin) when the orchestrator relays the edg-backend's tag/line (expected: `rejected cerastes-sequence`, home M8). Second run waits for b2.
Report 6: clause pins re-expected (sequence @ L28), pred_seq_reject_clause_concat.c added; 64 Part B files. Next: second run on b2.
Report 7: second run on b2 done (229 pass, 10 fail: F3 back_edge two permission errors = tool finding; 5 test mistakes corrected, rerun green). 65 Part B files. Next: viper_mutate + boundary checks when told.
Report 8: pred_seq_pair_third_null_carried.c added (leak @ L65), not run; next: run on b3 (all Part B + F3 4 + selftest seqb on b3).
Report 9: run on b3 done: 242 pass, 1 fail (il-analyst case seqb_pair_alias... duplicate expect). Part B complete (66). Next: viper_mutate + boundary checks when told.
Report 10: viper_mutate on 46 tests (611 mutants), boundary hand checks, 2 new distinct-case leak twins (not run_tests-run). 68 Part B files. Next: formal run of the 2 new twins on the orchestrator's go.
