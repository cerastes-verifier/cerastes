# test-mutator-g, second task: six of the seven limits once more (S15 session 1, the close)
Same worktree, same rules as `test-mutator-7.md` (headers only, no line added or removed, no `expect:` line, no `cd`, commit nothing). `s15` stands at c6b9265ebf, your first change.
**Why.** The seven files ran once more on clang4 with your limits: all pass, but most runs took a little more than half of their limit, and record 0057 item 5 asks for at least twice the measured time. The larger of the two server runs counts now.
| file (under tests/long/memory/) | new `timeout:` | time for the "Long tier" line |
|---|---|---|
| negative/own_walk_in_walk_two_below.c | 3600 | 1833 s in c23 |
| negative/own_walk_tree_two_down.c | 2640 | 1310 s in c23 |
| negative/own_walk_child_payload_unset.c | 2460 | 1207 s in c23 |
| negative/own_walk_inner_walk_return_two.c | 2280 | 1136 s in c++20 |
| own_walk_child_payload_set.c | 1740 | 844 s in c23 |
| own_walk_in_walk_other_subtree.c | 840 | 418 s in c23 |
`own_walk_return_in_inner_walk.c` stays as it is (1080). In the "Long tier" line replace only the clang4 time and its mode; in `own_walk_in_walk_two_below.c` also add, straight after "(2026-12-26)", ", the limit is the harness's maximum": twice its time would be 3666.
**Prove.** `git diff --stat` lists exactly the six files, each with 2 lines out and 2 in; `python3 scripts/run_tests.py --check-headers` clean; the same harness classes as before. Do not run the six tests.
**Report** to `build/s15/s1/test-mutator-g-report-2.md` and hand back.
