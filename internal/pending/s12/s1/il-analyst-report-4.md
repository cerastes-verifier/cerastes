# il-analyst report 4: audit A finding 1 done (17:31 to 17:35Z, 2026-12-23)
Done: (a) each `S12Landing` states its exact line count (+1 in a vacuity twin); (b) every case with a result requires its `res ... :=` line inside a `while`, and any `res... :=` in a landing is refused; (c) `inhale`/`assume` in a landing is refused.
Changed: `src/viper/selftest_cases90.inc` only. [R] `format.sh --check` 147 conform; self-test 4928 cases, 0 problems; emitted texts identical to `st5` (`diff -rq st5 st6`); `VIR_CASES_MIN` still 4928.
[R] Binary: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s12/build/cerastes-vir-selftest` (built 17:33Z); nothing frozen. Outputs `il-analyst/st6/`.
[R] The auditor's mutants, on a port (`il-analyst/shape2.py`, log `shape2.log`), old rule -> new: single-row drop survivors 74/90 -> 0/90; structural survivors 15/56 -> 0/56 (early cut 7/8 -> 0/8, `inhale false` 8/8 -> 0/8).
Adjacent-row swaps still pass, 77/79 -> 77/79 (not asked: the rows are pinned by substrings, so most exchanges are unseen).
Not run: the C++ function on mutated text (port only); Silicon and lint again (texts unchanged). No process of mine is left.
