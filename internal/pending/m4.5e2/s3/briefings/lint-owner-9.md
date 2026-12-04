[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": the lint and its tools run locally, at most 4 jobs, under build/m4.5e2/lint-run.lock.]

Your role is lint-owner (instance 9). In THIS instance you EDIT NOTHING under scripts/: it is a measurement.
Never tests/, src/. Never `git checkout`, `git restore`, `git stash`; no `rm` with a wildcard; no `kill` by a
pattern; read the Viper only from the copies named below.

You continue from build/m4.5e2/lint-owner-state.md and build/m4.5e2/lint-owner-report-8.md (refs/tmp/e2-lint50 =
the worktree's scripts/; the six patch files under build/m4.5e2/lint/amount-patch/ and the one `for` loop that
applies them; the copy `m8/all2` with all six applied).

Since report 8 the checker changed twice more (no change to emitted Viper of accepted programs but: an
application of a quantified callee at an offset is rejected; a matrix row for a parameter the callee does not
name is accepted as at the base) and the tests changed. THE FINAL TREE's Viper:
- the tests': build/m4.5e2/lint/vpr-final-3/ (the third timed run's kept Viper with its MANIFEST, 220 `.vpr`),
  EXCEPT the two files of tests/memory/ptr_spec_apply_quantified_callee_row.c and
  tests/memory/negative/ptr_spec_apply_quantified_callee_row_wrong.c, whose FINAL Viper is in
  build/m4.5e2/lint/vpr-final-3-rerun/ (make ONE merged copy under build/m4.5e2/lint/m9/vpr-final-merged/: the
  220 files with those replaced, and say how you matched them and what the MANIFEST then needs);
- the self-test's: the il-analyst's final output build/e2s19-g/vir (4,081 cases, of refs/tmp/e2-il78): copy it
  to build/m4.5e2/lint/m9/vir-il78/ first.

Task 9:
 1. check.sh's two lint commands (read scripts/check.sh lines 98 and 117) over those two copies, (i) with the
    worktree's scripts/ as they are, (ii) with all six patch files applied on a FRESH copy of the worktree's
    scripts/ (build/m4.5e2/lint/m9/all3; say that the six still apply without rejects). For each: refused
    files and lines by line kind and refusing rule; the C tests and doc examples by name, must-verify or
    must-fail. THE EXPECTED RESULT OF (ii) IS 0 REFUSED IN BOTH: any remainder FIRST, described (one real
    line, the C shape, the rule) and NOT fixed.
 2. On `all3`: `python3 scripts/test_lint_viper.py`, `test_lint_mutate.py`, `test_lintcmp.py` (run from the
    copy, as your predecessor did).
 3. lintcmp of the worktree's lint against the frozen base (build/m4.5e2/lint/base-aeffe16c) over the old
    corpus (the local lane's build/e2s3-base/regen, read-only): 0 problem lines in each, 0 newly refused, 0
    gone (the old corpus must be untouched by the whole session's lint); and of `all3` against the base
    over the old corpus: the same.
Report 9 (build/m4.5e2/lint-owner-report-9.md): item 1 (ii) FIRST; then (i) as the list for the owner's
question 532 (the programs refused today, by rule); items 2 and 3; every run with its command, as "local".
A short instance: hand back when done.
