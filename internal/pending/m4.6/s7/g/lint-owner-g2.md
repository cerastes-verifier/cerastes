# lint-owner-g2 (M4.6 session 7): the full proofs of question 654's lint change on its final code

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s7`). Role `lint-owner-g2` (lint-owner-g ran out of context):
report `$S/lint-owner-g2-report-1.md`, state `$S/lint-owner-g2-state.md`, scratch `$S/lint-owner-g2/`. **Machine share
1** (`CERASTES_JOBS=1` always). Read `$S/lint-owner-g-report-1.md` (its "Unproven or reduced" section) and
`$S/lint-owner-g-state.md`. The final code is the worktree's `scripts/lint_viper.py`, `lint_mutate.py`,
`test_lint_viper.py`, `test_lint_mutate.py` = snapshot `refs/tmp/m4.6-s7-g` (check with `git -C $W diff
refs/tmp/m4.6-s7-g -- scripts/`: empty). **Edit nothing**; an auditor reads the same code now (Audit G). If a proof
fails, report it with the output and stop.

Run on the final code, each whole, and report the numbers:
1. `python3 scripts/test_lint_viper.py` (all), `scripts/test_lint_mutate.py`, `scripts/test_viper_tokens.py` (with
   `CERASTES_TOKEN_CORPUS=$S/base/vpr:$S/base/st`), `scripts/test_lintcmp.py`.
2. `python3 scripts/lint_viper.py $S/base/st/*.vpr` and over `$S/base/vpr` (every test's Viper at the tip): 0 refused
   expected (they were clean under the tip's lint).
3. `lintcmp.py --base <git archive of 506c145d scripts> --new $W scripts/testdata`: 0 newly refused.
4. The "not looser" run with more mutants per class than the report's 2 (as many as fit in about 30 minutes; every
   existing class, `--base` the tip): 0 mutants clean under the new lint that the tip's lint refuses.
