# Soundness re-read QL2: the lint's fix round (re-read QL's blocking items) and the harness's process-group kill, scoped, 45 minutes

You are the soundness-auditor of cerastes M4.6 session 3. You read and probe; you never edit any repository file, and you
never call the advisor. **Write your full report to `build/m4.6/s3/auditor-ql2/report.md`** (scratch only under
`build/m4.6/s3/auditor-ql2/`), and hand back only the verdict line (PASS, or BLOCKING with the count), the blocking list and
the report's path. Read `build/m4.6/s3/briefings/common.md` for the rules every agent keeps. No Silicon is needed; if you
run any, under `setsid` or GNU `timeout`, and check `ps` for leftovers after it (the owner's rule).

**The audit worktree** `build/m4.6/s3/audit-q` is at `refs/tmp/m4.6-s3-ql2` (= the 597 lift's audited snapshot q3 + the
lint's fixes + the harness change). Run the lint and its tests there (`CERASTES_JOBS=1`).

**Part 1, the lint (the 597 lift's commit waits on it).** The re-read QL (`build/m4.6/s3/auditor-ql/report.md`; probes in
`build/m4.6/s3/auditor-ql/Q/`) found four shapes the lint admitted that make a wrong program verify: B1 the negated clause's
guard not pinned to `(!L)`; B2 and B4 a top-level `?:` in a quantifier's body read as its antecedent (B4 older: an assumed
`ensures` of a bodiless trusted method); B3 the antecedent `D` not pinned; and should-fix S7 (the `__wf` framing row not
required). The fixes: `git diff refs/tmp/m4.6-s3-ql1 refs/tmp/m4.6-s3-ql2 -- scripts/lint_viper.py scripts/test_lint_viper.py
scripts/testdata`, described in `build/m4.6/s3/lint-owner-3-report-1.md` (and lint-owner-2's state file
`build/m4.6/s3/lint-owner-2-state.md`). Decide: is each of B1 to B4 and S7 closed by positive identification (the QL probes
and your own variants refused); does any new check refuse what the encoder prints for an accepted program (the corpus runs:
0 refused over `build/m4.6/s3/base/vpr`, `q2/vpr`, `q3/selftest`); and the limits lint-owner-3 lists as left open (assert and
invariant rows carry `D && path`, so `D` is not pinned there; the `?` ban covers user quantifiers, not the `__wf` ghost
quantifiers): is either a shape the lint admits that makes a wrong program verify, today, for the project's own tests? The
lint guards against a lowering bug that Silicon cannot see; it is not run on a user's program.

**Part 2, the harness** (owner's request after the session crashed on orphaned z3 provers: "if you kill a run make sure that
you cleanup everything"). `git diff HEAD refs/tmp/m4.6-s3-ql2 -- scripts/run_tests.py scripts/viper_mutate.py` (in the m4.6
worktree; HEAD = `31ca9b27`): `run_in_group`, `kill_process_group`, `kill_process_tree`, `process_table`, the SIGTERM /
SIGINT / SIGHUP handlers in `__main__`, `run_silicon`, `run_tool`, `run_frontend`, stdin now `/dev/null`; the tests
`NothingLeftBehindTests` in `scripts/test_run_tests.py`; reports `build/m4.6/s3/test-mutator-8-report-1.md` and `-2.md`.
(The other new classes in `test_run_tests.py` belong to V1, V2 and the macro fix: not yours.) Decide: can the change lose or
truncate a tool's output, change its exit status as the harness reads it, or otherwise change a verdict (a test that should
fail passing); can a run still leave a child alive (a timeout, an exception, a signal, the harness killed with SIGKILL,
nested tool runs); can the kill reach a process the harness did not start.

Each blocking item: a program that the lint admits though the lowering got it wrong, for the project's own tests; or a harness
path where a failing test passes. Should-fix: the rest that matters.
