# Soundness re-read QL3: the bounded lint round after QL2, and the harness's process fixes, scoped, 35 minutes

You are the soundness-auditor of cerastes M4.6 session 3. You read and probe; you never edit any repository file, and you
never call the advisor. **Write your full report to `build/m4.6/s3/auditor-ql3/report.md`** (scratch only under
`build/m4.6/s3/auditor-ql3/`), and hand back only the verdict line (PASS, or BLOCKING with the count), the blocking list and
the report's path. Read `build/m4.6/s3/briefings/common.md`. No Silicon is needed; if you run any, under `setsid` or GNU
`timeout`, and check `ps` for leftovers (the owner's rule). Every lint with `CERASTES_JOBS=1`.

**The audit worktree** `build/m4.6/s3/audit-q`, checked out at `refs/tmp/m4.6-s3-ql3` (q3 + the lint after lint-owner-4 +
the harness after test-mutator-11 and -12).

**Part 1, the lint (the 597 lift's commit waits on it).** Re-read QL2 (`build/m4.6/s3/auditor-ql2/report.md`) found three
shapes the lint admits that would make a wrong program verify after a lowering bug: (1) a top-level `?:` in a positive
user-quantifier line's guard (older than this session; the base lint admits it too); (2) S7's `__wf` framing row found by
containment, and `hvq_` rows with no body-shape rule (on the 597 lift's own rule); (3) the antecedent of guarded
assert/invariant rows not held to its grouping (older). The orchestrator's scope for this round: item 2 fixed (the `hvq_`
body shape; the negated clause's framing consequent by equality if the corpus allows); items 1 and 3 only in their forms
measured at 0 refused (the guard one parenthesis; no top-level `?` in the antecedent), as riders; item 3's `&& false` form
not this round. The fix: `git diff refs/tmp/m4.6-s3-ql2 refs/tmp/m4.6-s3-ql3 -- scripts/lint_viper.py scripts/test_lint_viper.py
scripts/testdata`, described in `build/m4.6/s3/lint-owner-4-report-1.md`.
**Your bound** (so that the round converges): BLOCKING is (a) a regression against the base lint (`git show
31ca9b27:scripts/lint_viper.py`, the lint's oracle): a shape the base lint refused that this lint admits, or a row the encoder
prints that this lint refuses (the corpora: `build/m4.6/s3/m2/vpr`, the whole corpus with V1 and V2, `base/vpr`,
`q3/selftest`); or (b) a shape this lint admits on the 597 lift's own rows (the negated `ensures` clause of a `pf_` function,
its guard, its body, its `__wf` framing row) that makes a wrong program verify. Anything the base lint also admits is
should-fix: list it with a cost, do not block on it.

**Part 2, the harness.** `git diff refs/tmp/m4.6-s3-ql2 refs/tmp/m4.6-s3-ql3 -- scripts/run_tests.py scripts/viper_mutate.py
scripts/mutate.py scripts/regen_vpr.py scripts/rejections.py scripts/test_run_tests.py` (`install_stop_handlers` in every
caller's `__main__`; `kill_process_tree` over the session, group and descendants after a normal exit; the repeated sweep;
`NothingLeftBehindTests` without a `setsid` skip), described in `build/m4.6/s3/test-mutator-11-report-1.md` and
`test-mutator-12-report-2.md`. Decide: are QL2's should-fix 4, 5, 6 closed; can a change lose output or change a verdict (a
failing test passing); can the kill reach a process the harness did not start. (The other classes of `test_run_tests.py`
belong to V1, V2 and the macro fix: not yours.)
