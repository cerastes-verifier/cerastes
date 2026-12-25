# test-mutator-d report 5 (S14 session 1): the pair in the tree, the `live_steps` repair

Both done; the repair was small. [R]
1. tests/memory/own_walk_return_inner_loop_advanced.c and tests/memory/negative/own_walk_return_inner_loop_advanced_post.c (uncommitted, for Commit 2). run_tests.py on $W/build (binary of 23:34 local Dec 24): 12 passed, 0 failed (both modes, native-ok clang and GCC). --check-headers: 13701 of 13701 ok, 0 orphan goldens, 1 directory skipped.
2. scripts/viper_mutate.py + scripts/test_viper_mutate.py (uncommitted): a step in a `return`'s landing now counts the advance up to each jump to that landing, not up to the step. A jump from before `w_p := v`, another label or no jump keeps the mutant.
   - test_viper_mutate.py: OK. Four weakened copies of the rule (the old rule; early jumps forgotten; `all` for `any`; any label taken for a return landing) each fail the new test.
   - On the lane's kept Viper: 448 -> 441 mutants. The 7 gone (5 step, 2 link row) had all survived; none that was killed, none added. So the lane reads: 441 mutants, 324 killed, 117 survivors.
Counsel calls: none. Processes: none of mine.
