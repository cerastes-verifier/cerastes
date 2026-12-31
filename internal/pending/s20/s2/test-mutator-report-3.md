# test-mutator report 3 (S20 session 2): the warnings, and the range form of the cap
Outcome: fixed; the harness (rt2.py, c4-wt env, frozen/e2) passes all changed and new files here. All [R]. No counsel calls. W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20.
Fixed: the array is now read in a `return` (same line, so no expect line moved) in the six of your list and in a seventh, negative/loop_below_three_members_wrong.c, which GCC 16 rejects as -Wunused-but-set-variable and the lane log does not show (negatives have no native-ok).
Seven files: `26 passed, 0 failed, 0 skipped, native-ok runs: clang 4, GCC 4, time scale 1` (build/s20/s2/test-mutator/rt2-six.log).
All loop_below files, the page example and forall_struct_loop_fill.c compile with gcc-16 and clang-21, C23 and g++/clang++ C++20, -Wall -Wextra -Werror -U__CERASTES__; no front-end warning in either mode.
New pair (2 elements): tests/memory/loop_below_range_four_members.c (verified) and tests/memory/negative/loop_below_range_four_members_false_alarm.c (check L41). From auditor-3/p/right_held.c, without its `ga[0].d = 9` (a store at another index would take `d` out and leave three int leaves).
Range pair: `12 passed, 0 failed, 0 skipped, native-ok runs: clang 2, GCC 2, time scale 1` (rt2-range.log). Seconds: positive 23.8 (c23), 26.3 (c++20); pin 24.9, 24.0, with other sessions running.
The pin VERIFIES on frozen/e1 (no cap; c23, 25 s); on e2 its li_ lines are for .v_long only. Headers: 16675 of 16675 ok.
