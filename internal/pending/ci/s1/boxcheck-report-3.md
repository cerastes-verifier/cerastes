# boxcheck report 3: the combined full check, run 3 (reached its end). NOT green.
All [R] unless marked [I].

## Result
- Verdict line, verbatim: check.sh: NOT green: the check: 12 test run(s) reached the Silicon time limit in the tests stage, 1 passed alone and 11 did not; every later stage was green; the run alone ended with status 1
- Last line of check.sh: check.sh: long tier: ran (CERASTES_LONG=1)   (then the recipe's stamp END [05:35:19])
- Exit status 1. Start 2026-12-26T00:04:48Z, end 05:35:19Z (5 h 30 min). 24 jobs, 160g, never raised. Commit 994d35924bf54655c45267594774710ff5db8b06. Boot id a1d25e47 at start and end.
- oom_kill difference 0 (11 before, 11 after); memory.events max and oom counters also unchanged (98464, 71), so the limit was not touched [I from the counters]. Largest memory.current seen (10 s samples): 93281607680 bytes (86.9 GiB) at 00:20:32Z.
- Load (1-minute) at the polls: 1.4 to 220.
- Last tests/long result printed: 00:50:56Z (152 result lines under tests/long).
- Log copy on the workstation: build/ci/s1/boxcheck/ci-full-3.log; extract for the repository: build/ci/s1/full-check.txt.

## Stage lines (UTC)
==== edg tree  [00:04:48]
==== vlibc tree  [00:04:49]
==== build  [00:04:49]
==== lint  [00:04:53]
==== edg configuration  [00:05:56]
==== harness self-test  [00:06:04]
==== tests  [00:16:13]
==== viper lint  [02:24:41]
==== vir self-test  [02:29:55]
==== token table  [03:05:30]
==== walker oracle  [03:06:48]
==== run-time contracts  [03:07:03]
==== docs  [03:07:06]
==== the tests lost to the time limit, alone  [03:07:20]

Every stage after the tests stage is green: viper lint 17226 files clean; VIR self-test 5497 lowering cases, 1717 rejection cases, 0 problems, then 5497 passed, 0 failed, lint 5497 files clean; token table OK (1 test); walker oracle 136 goldens, 1924 facts, 0 failed; run-time contracts 102 passed, 0 failed; docs 32 html files, 652 code blocks, 0 problems; EDG and vlibc trees clean.
Before the tests stage: lint OK (168 files conform, 14297 of 14297 headers, 1 skipped), edg configuration OK, harness self-test OK (run_selftests: 15 suites, 6123 tests in 627 units, 610 s at 24 jobs; every suite 0 failures, 0 errors).

## Tests stage
- Summary line: 41096 passed, 12 failed, 13 skipped, native-ok runs: clang 7896, GCC 7896
- Under tests/long: PASS 140 (58 native-ok), FAIL 12, SKIP 0. Elsewhere: PASS 40956, FAIL 0, SKIP 13 (tests/differential/verifast and 12 macOS-only files).
- All 12 failures are "Silicon did not finish within N seconds", all in the seven own_walk files of tests/long/memory. No other kind of failure in the whole run.

## Keep-going: what was lost, what passed alone
- Lost (12 runs): the 12 FAIL blocks below. Run alone (-j 1) were their 7 files, both modes, 14 runs: "18 passed, 12 failed, 0 skipped, native-ok runs: clang 6, GCC 6" (the 18 count native-ok and 4 canaries).
- 1 of the 12 lost runs passed alone: own_walk_in_walk_other_subtree.c [c23]. 11 did not. In addition own_walk_child_payload_unset.c [c++20], which had passed in the tests stage, reached its limit alone.

## The lone runs
| test (tests/long/memory/) | mode | // timeout | lone run seconds | lone result | tests stage (24 jobs) |
|---|---|---|---|---|---|
| negative/own_walk_child_payload_unset.c | c23 | 840 | 839 | FAIL (limit) | FAIL (limit) |
| negative/own_walk_child_payload_unset.c | c++20 | 840 | 836 | FAIL (limit) | PASS |
| negative/own_walk_in_walk_two_below.c | c23 | 960 | 956 | FAIL (limit) | FAIL (limit) |
| negative/own_walk_in_walk_two_below.c | c++20 | 960 | 956 | FAIL (limit) | FAIL (limit) |
| negative/own_walk_inner_walk_return_two.c | c23 | 660 | 665 | FAIL (limit) | FAIL (limit) |
| negative/own_walk_inner_walk_return_two.c | c++20 | 660 | 658 | FAIL (limit) | FAIL (limit) |
| negative/own_walk_tree_two_down.c | c23 | 780 | 779 | FAIL (limit) | FAIL (limit) |
| negative/own_walk_tree_two_down.c | c++20 | 780 | 780 | FAIL (limit) | FAIL (limit) |
| own_walk_child_payload_set.c | c23 | 540 | 539 | FAIL (limit) | FAIL (limit) |
| own_walk_child_payload_set.c | c++20 | 540 | 539 | FAIL (limit) | FAIL (limit) |
| own_walk_in_walk_other_subtree.c | c23 | 360 | 248 | PASS | FAIL (limit) |
| own_walk_in_walk_other_subtree.c | c++20 | 360 | 317 | PASS | PASS |
| own_walk_return_in_inner_walk.c | c23 | 360 | 360 | FAIL (limit) | FAIL (limit) |
| own_walk_return_in_inner_walk.c | c++20 | 360 | 357 | FAIL (limit) | FAIL (limit) |

Seconds: from a 5 s sampler on the server of the running `cerastes verify` process's elapsed time (last value seen, so up to about 5 s short; the FAIL rows equal their limit).

Note [I]: the lone runs reached their limits also when the box was nearly idle (tree_two_down c++20 780 of 780 s at load about 10 to 27; child_payload_set c23 539 of 540 s at load 5 to 20), so load from others does not explain them.

## The 12 FAIL blocks of the tests stage, in full
```
FAIL  tests/long/memory/negative/own_walk_child_payload_unset.c [c23]
      cerastes verify failed (exit status 3, a tool failure; it fails whatever the test expects): cerastes: error: Silicon did not finish within 840 seconds (--timeout)
FAIL  tests/long/memory/negative/own_walk_in_walk_two_below.c [c23]
      cerastes verify failed (exit status 3, a tool failure; it fails whatever the test expects): cerastes: error: Silicon did not finish within 960 seconds (--timeout)
FAIL  tests/long/memory/negative/own_walk_in_walk_two_below.c [c++20]
      cerastes verify failed (exit status 3, a tool failure; it fails whatever the test expects): cerastes: error: Silicon did not finish within 960 seconds (--timeout)
FAIL  tests/long/memory/negative/own_walk_inner_walk_return_two.c [c23]
      cerastes verify failed (exit status 3, a tool failure; it fails whatever the test expects): cerastes: error: Silicon did not finish within 660 seconds (--timeout)
FAIL  tests/long/memory/negative/own_walk_inner_walk_return_two.c [c++20]
      cerastes verify failed (exit status 3, a tool failure; it fails whatever the test expects): cerastes: error: Silicon did not finish within 660 seconds (--timeout)
FAIL  tests/long/memory/negative/own_walk_tree_two_down.c [c23]
      cerastes verify failed (exit status 3, a tool failure; it fails whatever the test expects): cerastes: error: Silicon did not finish within 780 seconds (--timeout)
FAIL  tests/long/memory/negative/own_walk_tree_two_down.c [c++20]
      cerastes verify failed (exit status 3, a tool failure; it fails whatever the test expects): cerastes: error: Silicon did not finish within 780 seconds (--timeout)
FAIL  tests/long/memory/own_walk_child_payload_set.c [c23]
      cerastes verify failed (exit status 3, a tool failure; it fails whatever the test expects): cerastes: error: Silicon did not finish within 540 seconds (--timeout)
FAIL  tests/long/memory/own_walk_child_payload_set.c [c++20]
      cerastes verify failed (exit status 3, a tool failure; it fails whatever the test expects): cerastes: error: Silicon did not finish within 540 seconds (--timeout)
FAIL  tests/long/memory/own_walk_in_walk_other_subtree.c [c23]
      cerastes verify failed (exit status 3, a tool failure; it fails whatever the test expects): cerastes: error: Silicon did not finish within 360 seconds (--timeout)
FAIL  tests/long/memory/own_walk_return_in_inner_walk.c [c23]
      cerastes verify failed (exit status 3, a tool failure; it fails whatever the test expects): cerastes: error: Silicon did not finish within 360 seconds (--timeout)
FAIL  tests/long/memory/own_walk_return_in_inner_walk.c [c++20]
      cerastes verify failed (exit status 3, a tool failure; it fails whatever the test expects): cerastes: error: Silicon did not finish within 360 seconds (--timeout)
```
The lone stage's 12 FAIL blocks have the same wording (full output: build/ci/s1/full-check.txt).

## Also
- The count of spoiled starts: run 1 (boxcheck-run1.md), run 2 (boxcheck-run2.md).
- Correction to a reason given for 24 jobs: the JVM's default MaxHeapSize in ci-check at 160g was 32178700288 (30 GiB), not a quarter of the limit (40 GiB): the ergonomic cap, measured with java -XX:+PrintFlagsFinal. The decision is not affected.
- Not cleaned: lane, ci-check, build/check-alone, logs, refs/tmp/ci-box, my server-side scripts under the lane's build/ (ci-mem.sh, ci-alone.sh, ci-raise.sh, ci-scale.sh); the first three have ended.
