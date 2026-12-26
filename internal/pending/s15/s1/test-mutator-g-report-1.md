# test-mutator-g report 1: seven own_walk time limits (S15 session 1, close)

**Outcome:** done [R]. Seven files changed, two header lines each. Nothing committed, built or proved. No counsel calls.

| file (tests/long/memory/) | old | box c23 | box c++20 | new |
|---|---|---|---|---|
| negative/own_walk_in_walk_two_below.c | 960 | 1727 | 1546 | 3480 |
| negative/own_walk_tree_two_down.c | 780 | 1239 | 1089 | 2520 |
| negative/own_walk_child_payload_unset.c | 840 | 1121 | 958 | 2280 |
| negative/own_walk_inner_walk_return_two.c | 660 | 1028 | 967 | 2100 |
| own_walk_child_payload_set.c | 540 | 625 | 797 | 1620 |
| own_walk_return_in_inner_walk.c | 360 | 328 | 525 | 1080 |
| own_walk_in_walk_other_subtree.c | 360 | 363 | 322 | 780 |

Each new value is twice the slower mode, rounded up to a whole minute (asserted by the editing script); all are at most 3600 [R].

**Checks** [R]:
- `git diff --stat -- tests`: exactly the seven files, 14 insertions, 14 deletions.
- Every changed line starts `// timeout:` or holds "Long tier" (the filter for others printed nothing).
- Line counts at HEAD and now are equal: 36, 38, 38, 33, 37, 35, 34 (diff order).
- `run_tests.py --check-headers`: exit 0, "14297 of 14297 headers ok, 0 orphan golden files, 1 skipped" (tests/differential/verifast).
- `test_run_tests.py` RealTreeTests, RealHelperHeaderTests, RealTagCoverageTests, LongTimeoutHeaderTests, LongTierPlacementTests, LongTierUnitTests, LongTierRunTests, LongTierWiringTests: "Ran 61 tests in 22.901s, OK". The first three read the real tree; the rest cover the long-tier rules on synthetic files.
- `rt.parse_header` on the seven files returns the new limits.
- The seven tests themselves: not run (CI session, clang4).

**For your information** (nothing changed for these):
1. The box times are not lone times: four at a time, load 4 to 67 (the briefing's table). Contention should only lengthen them, so the limits err high [I]. The lines say "4 runs at a time".
2. For the last two table rows (return_in_inner_walk, in_walk_other_subtree) the figures are the largest of three samples plus 5 s, not the harness's seconds; the fixed wording does not say so.
3. own_walk_in_walk_two_below.c is at 3480 of the 3600 maximum: a slower-mode time above 1800 s would no longer fit record 0057 item 5.
4. In own_walk_return_in_inner_walk.c the kept ", its twin 303 s" is the twin's workstation time (its box time is 1028 s).
