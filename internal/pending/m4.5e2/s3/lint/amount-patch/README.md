# The three lint productions of question 532, as patches (M4.5e2 session 3; NOT applied; the owner's decision)

These six files admit a range atom at an offset in three OLDER, reserved rules of `scripts/lint_viper.py`:
the amount rule (`amount.patch`, `amount-twins.patch`), the two kept-fact interval rules (`keepfact.patch`,
`keepfact-twins.patch`) and the application guard `app_guard_quantifier_problem` (`appguard.patch`,
`appguard-twins.patch`). Each `-twins` file holds the tests and the real fixtures of its rule.

They apply, together and in this order, to the lint of the ref `refs/tmp/e2-lint50` (= `scripts/` in the
whole-worktree snapshot `refs/tmp/e2-wt09`; `scripts/lint_viper.py` md5 `83e29d5a801b5dd9519c329675e2460e`),
from the worktree's root:

    for f in amount amount-twins keepfact keepfact-twins appguard appguard-twins; do
      patch -p1 --no-backup-if-mismatch < internal/pending/m4.5e2/s3/lint/amount-patch/$f.patch
    done

Then: `python3 scripts/test_lint_viper.py` (1,613 tests on the proved copy), `test_lint_mutate.py` (59),
`test_lintcmp.py` (12). With all six applied, the full check's two lint commands are clean on the final tree
of the session (220 test files; 4,079 self-test files: `../all3-a.txt`, `../all3-b.txt`); unpatched they are
not (`../plain-a.txt`: 20 problems; `../plain-b.txt`: 23).

The proofs of each production (the gating proof, the mutants, lintcmp over the old corpus) are in
`../../lint-owner-report-4.md` (amount), `-7.md` (kept fact; the amount patch re-based), `-8.md` (application
guard; all six together), `-9.md` (the last measurement). Read before applying: the application-guard patch's
call-site gate is NOT shown by the old corpus to decide anything, and it reads the atoms of the next method
call anywhere later in the body (report 8, "Admission I must flag"). No auditor has read these patches or the
session's lint rules: that read is the first audit of the session that applies them.
