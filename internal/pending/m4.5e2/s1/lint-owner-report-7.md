# lint-owner report 7 (M4.5e2 session 1: part_a maps to e2-il18's text), 2026-12-02

Shipped refs/tmp/e2-a03 (54578a0aa3) to lane lint (`git status --short` empty), `build lint --fast` (48 s), then in lane lint (6 jobs): the VIR self-test into `build/e2-a03-vir` (3,725 cases) and
`regen_vpr.py --only tests/memory/ptr_arith_sub.c tests/memory/ptr_arith_order.c` into `build/e2-a03-regen` (4 files, both modes).
For each of the five fixtures of `scripts/testdata/part_a/` that hold the old bound-row words I compared the old fixture with the real output: **the `.vpr` is byte-identical in all five**, the map has the same number of lines,
and every changed line differs only in its message field, the old line with " beyond one past the end of " replaced by " before the start or beyond one past the end of " (script, 0 lines not explained):
| fixture | source of the new map | lines changed |
|---|---|---|
| real_c_ptr_arith_sub | regen c23 of tests/memory/ptr_arith_sub.c | 5 |
| real_c_ptr_arith_order | regen c23 of tests/memory/ptr_arith_order.c | 12 |
| e2a_a3_sub_param_before_fail | VIR self-test case | 1 |
| e2a_a3_add_sub_walk | VIR self-test case | 4 |
| e2a_a3_add_param_one_past_ok | VIR self-test case | 1 |
(23 lines in 5 files; the other three part_a fixtures, `e2a_a4_*`, are unchanged: 0 lines.) The maps are copied back to the Mac worktree (`git diff --stat`: 5 files, 23 insertions, 23 deletions).
Ran after the update: `test_lint_viper.py` **1,490 tests OK** (147.9 s); plain `lint_viper.py build/e2-a03-vir/*.vpr`: "3725 files clean"; lintcmp frozen base vs lane lint over the 4 regen files and the 3,725 VIR cases: 0 problem lines in both, 0 newly refused.
The lint reads none of the message (as before), so the update changes no verdict.

Waiting for Part B's recomposed joined tree (e2-jb2: not yet in the worktree's refs at 22:35 UTC) for the final Part B lint (lintcmp, plain lint, test_lint_viper). Lane lint is at e2-a03 plus the five edited maps; `build/e2-jb1` was removed (disk).
