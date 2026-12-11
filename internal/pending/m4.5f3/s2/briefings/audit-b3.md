# Audit B3 (M4.5f3 session 2): the scoped re-read of the lint's fixes after Audit B2, 30 minutes

You are the soundness-auditor (read-only). Never call the `advisor` tool. Write only your probes under
`build/m4.5f3/s2/audit-b3/` of the session worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`
and your report `build/m4.5f3/s2/auditor-report-7.md` (and hand it back). The lint is Python: no verifier run is
needed; if you run one, at most 2, none while a `run_tests.py` is active. Stop every process you start.

**Read:** Audit B2's report `build/m4.5f3/s2/auditor-report-3.md` (Part 2, issues 1 to 3) and its mutants
`build/m4.5f3/s2/audit-b2/` (`lint/m/`, `w/`, `corp/`, `lint/bd.py`); the fix diff `git diff
b7dd6690f6dd358dce749ee8b942cc861195b293 4f20915fbf03974528080eee71abc967b1488677 -- scripts` (`refs/tmp/f3-b3l` to
`refs/tmp/f3-b3l2`: `scripts/lint_viper.py`, `scripts/test_lint_viper.py`, 15 new fixtures); the lint-owner's
`build/m4.5f3/s2/lint-owner-report-3.md` (its final gate may still be running when you start: read its state
`build/m4.5f3/s2/lint-owner-state.md`). The base lint: `git show 7deedf9e:scripts/lint_viper.py`.

**The questions:** (1) issue 1: does the `__wf` framing-row count again require one row per occurrence, as the base lint
did, with the one exception (the guard copy of a `pure` application's `sq_in(X, lo, hi) ? pf(X) : d`) identified
positively and no wider: rerun your `w1d.drop2` and the seven `wd.out` deletions, and your differential `bd.py` over
the base's Viper (0 accepted that the base refuses); (2) issue 2: is a clause's length compared with a non-negative
integer constant only; (3) issue 3: is each newly admitted getter-value shape exactly what the encoder writes (your
`corp/` real files: which are still refused), with no bracket, operator or value the encoder never writes slipping
through; (4) did any old refusal weaken anywhere else in the diff. Lead with the verdict (blocking / should-fix /
notes), mark each claim [R] or [I].
