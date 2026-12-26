# boxcheck run 1 of the combined full check: stopped on the coordinator's word, spoiled by the 120g container limit
All [R] unless marked [I].

- Commit 994d35924bf54655c45267594774710ff5db8b06, lane ~/cerastes-ci/base, container ci-check --init --memory 120g.
- Command: CERASTES_CI_PROFILE=ubuntu-26.04 CERASTES_JOBS=48 CERASTES_LONG=1 CERASTES_CHECK_KEEP_GOING=1 scripts/check.sh
- Start 22:55:39Z; stopped 23:49:11Z to 23:49:18Z (every process group in ci-check but docker-init and sleep infinity killed with SIGKILL; docker top confirmed nothing else left; no exit file).
- Boot id a1d25e47 throughout. Load (1-minute) 17 at the start, up to 231 during the long tier, 214 at the stop.
- Counts at the stop (in the log): PASS lines 19954 (of which native-ok clang 3717, GCC 3717), FAIL 14, SKIP lines 14. The stage lines: edg tree 22:55:39, vlibc tree 22:55:40, build 22:55:40, lint 22:55:44, edg configuration 22:56:37, harness self-test 22:56:45, tests 23:04:54 (stopped in it).
- memory.events at the stop: low 0, high 0, max 67827, oom 55, oom_kill 6, oom_group_kill 0 (all 0 before the start). memory.peak 128849022976 (= the limit). docker OOMKilled true.
- Log: build/ci-full-1.log in the lane, copy build/ci/s1/boxcheck/ci-full-1.log.

## The 14 failures (all in tests/long/memory)
- "Silicon was killed by a signal", 6 (the number equals oom_kill 6 [I: the same processes]): merge_sort_array.c [c23], merge_sort_array.c [c++20], negative/merge_sort_array_flip.c [c23], negative/merge_sort_array_wrong.c [c23], negative/own_walk_inner_walk_return_two.c [c23], own_walk_return_in_inner_walk.c [c23]
- "Silicon did not finish within N seconds (--timeout)", 8: negative/own_walk_child_payload_unset.c [c23] 840; negative/own_walk_in_walk_two_below.c [c23] 960, [c++20] 960; negative/own_walk_inner_walk_return_two.c [c++20] 660; negative/own_walk_tree_two_down.c [c23] 780, [c++20] 780; own_walk_child_payload_set.c [c23] 540; own_walk_in_walk_other_subtree.c [c23] 360

## The blocks in full, as in the log
```
FAIL  tests/long/memory/merge_sort_array.c [c23]
      cerastes verify failed (exit status 3, a tool failure; it fails whatever the test expects): cerastes: error: Silicon was killed by a signal
FAIL  tests/long/memory/merge_sort_array.c [c++20]
      cerastes verify failed (exit status 3, a tool failure; it fails whatever the test expects): cerastes: error: Silicon was killed by a signal
FAIL  tests/long/memory/negative/merge_sort_array_flip.c [c23]
      cerastes verify failed (exit status 3, a tool failure; it fails whatever the test expects): cerastes: error: Silicon was killed by a signal
FAIL  tests/long/memory/negative/merge_sort_array_wrong.c [c23]
      cerastes verify failed (exit status 3, a tool failure; it fails whatever the test expects): cerastes: error: Silicon was killed by a signal
FAIL  tests/long/memory/negative/own_walk_child_payload_unset.c [c23]
      cerastes verify failed (exit status 3, a tool failure; it fails whatever the test expects): cerastes: error: Silicon did not finish within 840 seconds (--timeout)
FAIL  tests/long/memory/negative/own_walk_in_walk_two_below.c [c23]
      cerastes verify failed (exit status 3, a tool failure; it fails whatever the test expects): cerastes: error: Silicon did not finish within 960 seconds (--timeout)
FAIL  tests/long/memory/negative/own_walk_in_walk_two_below.c [c++20]
      cerastes verify failed (exit status 3, a tool failure; it fails whatever the test expects): cerastes: error: Silicon did not finish within 960 seconds (--timeout)
FAIL  tests/long/memory/negative/own_walk_inner_walk_return_two.c [c23]
      cerastes verify failed (exit status 3, a tool failure; it fails whatever the test expects): cerastes: error: Silicon was killed by a signal
FAIL  tests/long/memory/negative/own_walk_inner_walk_return_two.c [c++20]
      cerastes verify failed (exit status 3, a tool failure; it fails whatever the test expects): cerastes: error: Silicon did not finish within 660 seconds (--timeout)
FAIL  tests/long/memory/negative/own_walk_tree_two_down.c [c23]
      cerastes verify failed (exit status 3, a tool failure; it fails whatever the test expects): cerastes: error: Silicon did not finish within 780 seconds (--timeout)
FAIL  tests/long/memory/negative/own_walk_tree_two_down.c [c++20]
      cerastes verify failed (exit status 3, a tool failure; it fails whatever the test expects): cerastes: error: Silicon did not finish within 780 seconds (--timeout)
FAIL  tests/long/memory/own_walk_child_payload_set.c [c23]
      cerastes verify failed (exit status 3, a tool failure; it fails whatever the test expects): cerastes: error: Silicon did not finish within 540 seconds (--timeout)
FAIL  tests/long/memory/own_walk_in_walk_other_subtree.c [c23]
      cerastes verify failed (exit status 3, a tool failure; it fails whatever the test expects): cerastes: error: Silicon did not finish within 360 seconds (--timeout)
FAIL  tests/long/memory/own_walk_return_in_inner_walk.c [c23]
      cerastes verify failed (exit status 3, a tool failure; it fails whatever the test expects): cerastes: error: Silicon was killed by a signal
```
