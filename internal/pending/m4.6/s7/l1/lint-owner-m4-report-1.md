# lint-owner-m4 report 1 (Question 657 lint rule ported to W/scripts)

Outcome: DONE, byte-identical to the audited copy.
- [R] Precheck: `git diff --quiet HEAD -- scripts` rc 0; no untracked files under scripts.
- [R] `patch -p1 --dry-run` of lint-owner-m3/phase3.diff: rc 0, no rejects; real apply rc 0; no .rej/.orig.
- [R] `diff -r -x __pycache__ $W/scripts $S/lint-owner-m3/tree3/scripts`: empty, rc 0.
- [R] Smoke (CERASTES_JOBS=1): test_lint_viper.py HeldSnapshotTests EntryArgsTests: 42 tests OK; test_lint_mutate.py HeldClassTests: 3 tests OK.
- Changed: scripts/lint_mutate.py, lint_viper.py, test_lint_mutate.py, test_lint_viper.py (modified); scripts/testdata/held_snapshots/ (new, untracked). Nothing else; audit should-fix items untouched. No processes left running.
