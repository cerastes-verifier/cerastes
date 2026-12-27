# test-mutator-g: seven time limits (S15 session 1, the close)
You edit test headers only, in the worktree W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15 (no `cd`: absolute paths, `git -C`). Read `build/s15/s1/briefings/common.md` first.
**Why.** The joint full check (994d35924b, clang4, 24 jobs) lost 12 runs of seven S14 tests, `tests/long/memory/**/own_walk_*`, to their own `// timeout:`. S14 set the limits from times on this workstation; record 0057 item 5 wants at least twice the time measured alone on the quiet x86-64 box, rounded up to a whole minute, one value per file for both modes (the slower mode counts). The table of the box's times is below.
**Do.** In each of the seven files change the value of `// timeout:` and, in the "Long tier" comment line beside it, the time: say the box's lone time and the date (`2026-12-26`) and keep the rest of the line. **Nothing else:** no `expect:` line, no program line, no line added or removed (line numbers are expectations). If a value would pass 3600 (the harness's maximum), stop and report.
**Prove.** `git -C W diff --stat -- tests` lists exactly the seven files; every changed line starts with `// timeout:` or holds "Long tier"; the line count of each file is unchanged; `python3 scripts/run_tests.py --check-headers` is clean; the classes of `scripts/test_run_tests.py` that read long tests' headers pass (name them). Do not run the seven tests: the CI session runs them on clang4.
**Report** to `build/s15/s1/test-mutator-g-report-1.md` and hand back: the table old limit, box time per mode, new limit; the outputs of the checks. Commit nothing.
**Times:** (filled in at spawn)
Measured on clang4 on 2026-12-26 (four at a time, load 4 to 67; the harness's seconds, or for the last two files the largest sample of three runs plus 5 s):
| file (under tests/long/memory/) | c23 | c++20 | new `timeout:` |
|---|---|---|---|
| negative/own_walk_in_walk_two_below.c | 1727 | 1546 | 3480 |
| negative/own_walk_tree_two_down.c | 1239 | 1089 | 2520 |
| negative/own_walk_child_payload_unset.c | 1121 | 958 | 2280 |
| negative/own_walk_inner_walk_return_two.c | 1028 | 967 | 2100 |
| own_walk_child_payload_set.c | 625 | 797 | 1620 |
| own_walk_return_in_inner_walk.c | 328 | 525 | 1080 |
| own_walk_in_walk_other_subtree.c | 363 | 322 | 780 |
Wording for the "Long tier" line: keep "Long tier (S14, question 1420 not taken): " and what follows the time; replace "<n> s in c23 on this machine, 4 runs at a time" by "<slower mode's s> s in <mode> on clang4, 4 runs at a time (2026-12-26); <n> s in c23 on the workstation". The branch `s15` stands at 994d35924b now (the joined tree). The binary in `W/build` is older than its sources: do not rebuild; `--check-headers` and the harness classes need none (if a class does, name it and leave it).
