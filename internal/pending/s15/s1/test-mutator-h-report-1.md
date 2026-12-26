# test-mutator-h report 1: six own_walk time limits once more (S15 session 1, close)

**Outcome:** done [R]. Six files changed, two header lines each, on top of c6b9265ebf. Nothing committed, built or proved. No counsel calls.

| file (tests/long/memory/) | old | new | time in the "Long tier" line (clang4) |
|---|---|---|---|
| negative/own_walk_in_walk_two_below.c | 3480 | 3600 | 1833 s in c23, plus ", the limit is the harness's maximum" |
| negative/own_walk_tree_two_down.c | 2520 | 2640 | 1310 s in c23 |
| negative/own_walk_child_payload_unset.c | 2280 | 2460 | 1207 s in c23 |
| negative/own_walk_inner_walk_return_two.c | 2100 | 2280 | 1136 s in c++20 |
| own_walk_child_payload_set.c | 1620 | 1740 | 844 s in c23 |
| own_walk_in_walk_other_subtree.c | 780 | 840 | 418 s in c23 |

own_walk_return_in_inner_walk.c is unchanged (1080).

**Checks** [R] (edit script: build/s15/s1/test-mutator-h/edit.py, which asserts new = min(twice the time rounded up to a minute, 3600) and one match per replaced string):
- `git -C W diff --stat -- tests`: exactly the six files, 12 insertions, 12 deletions; numstat 2/2 each.
- `git diff -U0` filtered for changed lines that neither start `// timeout:` nor hold "Long tier": nothing.
- Line counts at HEAD and now are equal: 36, 38, 38, 33, 37, 35 (diff order).
- `python3 scripts/run_tests.py --check-headers`: exit 0, "14297 of 14297 headers ok, 0 orphan golden files, 1 skipped" (tests/differential/verifast).
- `python3 scripts/test_run_tests.py RealTreeTests RealHelperHeaderTests RealTagCoverageTests LongTimeoutHeaderTests LongTierPlacementTests LongTierUnitTests LongTierRunTests LongTierWiringTests`: "Ran 61 tests in 22.867s, OK".
- `run_tests.parse_header` on the six files returns the new limits.
- The six tests themselves: not run.

**One fact for the record:** own_walk_in_walk_two_below.c has a limit below twice its measured time (3600 against 2 x 1833 = 3666), so record 0057 item 5 is not met for that one file; the line says the limit is the harness's maximum. A slower run of it has no room left to grow the limit.
