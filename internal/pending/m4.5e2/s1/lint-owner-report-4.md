# lint-owner report 4 (M4.5e2 session 1, Part A's joined proof on refs/tmp/e2-j2), 2026-12-02

Lane lint at refs/tmp/e2-j2 (7480628821), `git status --short` empty after the ship; `scripts/lint_viper.py` md5 aa1469078ea236105ae3cf3144f5f195 (= the frozen base lint recreated from `git archive b9a35f5c`,
and = e2-j1's; the lint is unchanged since Step 0). Copy chosen over regeneration (335 MB, `cp -a` from lane work's `e2-j2-regen` and `e2-j2-vir` into lane lint `build/e2-j2/`; "J2 COPIED" in the state file).
Disk was no longer short (260 GB free). 6 jobs, outside the window, one run at a time.

## Results (all ran)
| check | result |
|---|---|
| `lintcmp.py --base build/lint-base-b9a35f5c --new .` over `e2-j2-regen` (7,708 files: 7,643 baseline + 65 new) | base 0 problem lines, new 0, new-not-in-base 0, gone 0, newly refused 0, newly clean 0 |
| the same over `e2-j2-vir` (3,695 lowering cases) | base 0, new 0, new-not-in-base 0, gone 0, newly refused 0, newly clean 0 |
| total | 11,403 files; no file newly refused, 0 lines newly refused, 0 newly clean (as before the two lints are the same file; this is the lint's verdict) |
| plain `lint_viper.py build/e2-j2/e2-j2-regen` (with its MANIFEST tie) | "7708 files clean (run 20261202T200243Z-bf8d51c4)" |
| plain `lint_viper.py build/e2-j2/e2-j2-vir/*.vpr` (as check.sh) | "3695 files clean" |
| `test_lint_viper.py` at e2-j2 | 1,490 tests OK (149.8 s) |
| `test_lint_mutate.py`, `test_lintcmp.py` | OK, OK |
The three e2a_a2c copy cases of report 3 are gone from the lowering cases (read in e2-j2's `selftest_cases40.inc` line 1182: now the rejection case `e2a_a2c_copy_source_by_difference_refused` and the others
removed "until sub-step A2d"), so the vir corpus has 0 problem lines, as expected. The destination-by-difference cases stay lowering cases and lint clean.
The whole run (plain regen lint, plain vir lint, the three self-tests) took 580 s.

## Part A's lint position (final for this session's Part A)
- No rule written, nothing admitted; no amount, guard, kept-flag or offset-zero rule touched. My additions: class `PartAPointerArithmeticTests` (8 tests) and `scripts/testdata/part_a/` (18 files), both in e2-j2.
- Admissions by name (unchanged from report 2): a row missing altogether (the one-object `pointer-comparison`, `overflow`, `lifetime`, `out-of-bounds` rows of items 2 to 5) is not noticed by the lint (pinned by
  `test_listed_admission_*`); the map's category and message and an offset's sign are not judged. The optional body rule for `p - q` rows (report 2, section 3) is not built.
- Listed shape the lint refuses and no test holds: none now (the copy shape is rejected upstream by e2-il14/e2-edg10).

## Pending
Flips P: the lint check on edg-backend-2's flip snapshot (self-test `.vpr` byte-identical, maps differ only in the clause, lintcmp) and the `scripts/testdata/lint_step/*.vpr.map` message update from real
`cerastes verify` output; Part B text when a B snapshot exists. Waiting for the snapshot's name.
