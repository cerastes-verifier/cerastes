# Commit E (question 1421): what is left after Audit E ($S/audit-e/report.md: nothing blocking)

**Lowering (il-analyst-l-c, after Commit 3 is cut):** apply `$S/il-analyst-l-b/q1421-after-part-f.patch` to `$W` (then `git add -N src/viper/selftest_cases104.inc`); self-test cases for Audit E's should-fix 1: the rest of the list dropped behind `h` (`p/d2_rest_dropped.c`), a second node folded (`d1`), the tree form (`d8`), each failing with `leak` behind the exchange; raise the floors.
**Tests (test-mutator):** `$S/test-mutator-b/E/tests/` (39 files, `DELETE.txt`), plus from Audit E: `p/d2_rest_dropped.c` and `p/d8_tree_right_replaced.c` as must-fail tests with category `leak`; should-fix 2's three shapes: `p4/y1_*` (two open nodes, the site over the third) with the tree form `p4/y4_*`, `p/b2_*` (a holder and its first node), `p/b5_result_alias*`; each once in both modes on the joint build.
**Lint (lint-owner-b):** briefing 2; `$S/edg-backend-c/encoding-e.patch` re-read against it.
**Proof:** `unopen.py` of the joint build's regeneration against Commit 3's; the 47 changed must-fail tests by category and line; the joined self-test.
**Then:** Viper of Commit 4's files on E's build against f3's; rerun those that differ.
