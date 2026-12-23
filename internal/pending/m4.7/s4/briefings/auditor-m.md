# Audit M (M4.7 session 4): the merge of `main` into the branch, 25 minutes

You are the soundness-auditor (read-only; never call the `advisor` tool). Rules: `$S/briefings/common.md` (`W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7`, `S=$W/build/m4.7/s4`). Write only probes under `$S/audit-m/` and your report `$S/auditor-report-1.md` (hand back its path, the verdict, the blocking list). At most 2 processes at a time, `nice -n 10`, one Silicon run at a time (`timeout 300`).

The object: the merge commit named at the end of this file. Its parents: the branch `m4.7` (`ea9af945`: function pointers, Parts A, X and B, record 0076) and `main` (`ff30f999`: M4.6 sessions 10 and 11, which only refuse more texts; S11, record 0065 item 19 "As built": the null test of a structure pointer and cell chains in loops, which changes emitted Viper). Git merged `src/vir/lower.cpp`, `src/backend/encode.cpp`,
`src/backend/annotation_checks.cpp`, `src/viper/selftest.cpp`, `scripts/lint_viper.py`, `scripts/run_tests.py` without a conflict; the self-test files, the lint's tests and `tests/README.md` were resolved by hand (reports `$S/il-analyst-report-1.md`, `$S/lint-owner-report-1.md`, `$S/test-mutator-report-1.md`).

1. **Every function body that both sides changed** (find them by the two diffs against the merge base `git merge-base ea9af945 ff30f999`): is the merged body right, or does one side's edit rest on something that the other changed? In `lower.cpp` above all: S11's loop places, null tests and cell chains against this row's covers (`cov_of`, `may_cover`), the dispatcher (`in_dispatcher()`), the `static` locals' atoms (`less_kept_statics`), `is_fn` values.
2. **A rule of one side that meets a form only the other has**: S11's null test and cell chain in a loop of a function that calls through a pointer, holds a `static` local's implicit atom, or is a dispatcher's implementer; M4.6's text refusals against a contract on a typedef. Two or three programs, correct and wrong, through the merged binary.
3. **The lint**: a rule of either side that lost its base (a list, a regular expression, a class both extended).
Not your task: the regeneration (it runs beside you), the content of either side (both were audited).
Report: verdict first (blocking / should-fix / notes), [R] or [I] on each claim, what you did not reach.

**The object:** `b0b4fb58` (parents `ea9af945` and `ff30f999`; merge base: `git merge-base ea9af945 ff30f999`). Its worktree `$S/base1-wt`, the frozen binaries `$S/frozen/base1/` (ready when its README exists; `. $S/base1-wt/build/env.sh`); this row's side before the merge: `$S/base0-wt`, `$S/frozen/base0/`. `$W` is being edited for Part C: do not read `src/` there and do not use its binaries.
