# lint-owner report 8 (M4.5e2 session 1: Part B's final lint on refs/tmp/e2-jb2 = 400b509811), 2026-12-02

Copy chosen (`cp -a` of lane work's `e2-jb2-regen` (7,784 files) and `e2-jb2-vir` (3,725 cases) into lane lint `build/e2-jb2/`, 340 MB; "JB2 COPIED" in the state file), and refs/tmp/e2-lint08 = e2-jb2 + my current
testdata and test file shipped (it differs from e2-jb2 in exactly my five part_a maps: 5 files, 23 lines; `git status --short` empty in the lane). `lint_viper.py` md5 aa1469078ea236105ae3cf3144f5f195 = the frozen base lint (unchanged since Step 0). Ran, 6 jobs.

| check | result |
|---|---|
| lintcmp frozen base vs lane lint, `e2-jb2-regen` (7,784 files) | 0 problem lines in base and new; 0 newly refused; 0 newly clean |
| same, `e2-jb2-vir` (3,725 cases) | 0 / 0; 0 newly refused; 0 newly clean |
| total | 11,509 files, nothing newly refused |
| plain `lint_viper.py` over the regeneration (MANIFEST tie) | "7784 files clean (run 20261202T213645Z-b6697f49)" (the two `ptr_step_owning_member` files of jb1 are there now) |
| plain `lint_viper.py` over `e2-jb2-vir/*.vpr` | "3725 files clean" |
| `test_lint_viper.py` at e2-lint08 | 1,490 tests OK (145.6 s) |
| `test_lint_mutate.py`, `test_lintcmp.py` | OK, OK |
Part B shapes the lint refuses: none. No rule written, nothing admitted beyond what reports 2 and 6 name (a missing row of items 2 to 6 is not noticed; the map message, category and an offset's sign are not judged); no amount, guard, kept-flag or offset-zero rule touched.
Lint state for the whole session (Parts A and B and both flips): `scripts/lint_viper.py` unchanged; my changes are `scripts/test_lint_viper.py` (class `PartAPointerArithmeticTests`, 8 tests), `scripts/testdata/part_a/` (18 files), and message-only edits of map goldens: Flips P 21 lines in 6 files and e2-il18's wording 23 lines in 5 files.
Nothing committed by me. Per the plan ("No lint change ends a session unread"), the lint round that reads every change to `scripts/lint_viper.py` since the previous round has nothing to read for lint_viper.py (no change); the test additions and the testdata edits are the only lint-side diff.
