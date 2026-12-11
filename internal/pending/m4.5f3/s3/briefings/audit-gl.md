# Audit GL (M4.5f3 session 3): Part G's lint rules, 45 minutes

You are the soundness-auditor (read-only). **Never call the `advisor` tool** (the owner's Fable budget is nearly spent
this week; this audit runs on Opus by the owner's choice). Write nothing but your notes and probes under
`build/m4.5f3/s3/audit-gl/` of the session worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`
and your report `build/m4.5f3/s3/auditor-report-3.md` (as well as handing it back). Machine share: at most 2 `java`
processes at a time (each `lint_viper.py` run starts one for its token check); no Silicon. Stop every process you
start. Time box: 45 minutes; lead with the verdict.

**What you read:** the snapshot `refs/tmp/f3-s3-snap-gl` (commit `640a3eee`) in the worktree
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit-gl` (run the lint from there:
`python3 scripts/lint_viper.py ...`; `third_party/` and `build/tools` are symlinks to the session worktree's), the diff
`git diff refs/tmp/f3-s3-snap-g1 640a3eee -- scripts/` (rules G1 to G4 in `scripts/lint_viper.py`, the tests
`GhostLocalTests` in `scripts/test_lint_viper.py`, the fixtures `scripts/testdata/part_g/`), the base lint at Commit 4
(`git show 6cbd327f:scripts/lint_viper.py`: your oracle), record 0074 item 19 and record 0067 (the lint's rules: the
lint is a second net under the encoder, by positive identification: it must refuse any Viper the encoder never writes
that could make a wrong program verify). The lint-owner's report `build/m4.5f3/s3/lint-owner-report-1.md` (the rules,
its differential, its mutation battery, its findings 1 to 5) and the emitted shapes it was built from:
`build/m4.5f3/s3/il-analyst/examples/` and `build/m4.5f3/s3/il-analyst/st4/ghost_*` (the VIR self-test's Part G
outputs), `build/m4.5f3/s3/il-analyst-report-2.md` ("Exact Viper shapes").

**The question:** write hand-made Viper, in the emitted style, that passes the new rules while holding a `Seq[Int]`
local, an assignment to one, an `sq_in` invariant or an item-17 getter unit that the encoder never writes and that
could hide a failure or assume something false: a `Seq[Int]` local assigned an `inhale`d or havocked value, assigned
inside a `__wf` method or a predicate body, used to smuggle a value into code (a real local, a heap write, a call
argument); an `sq_in` invariant with the wrong bounds, on a local the loop does not assign, standing twice or mapped to
a text other than the automatic one; a guarded getter unit whose `perm(...) > none` guard is not the held row's
instance, whose held row is missing, sits after the statement, or is on another predicate; a guard that is not
`> none` (`>= none`, `== write`); a getter unit in a contract or invariant where only `assert`/assignment was meant;
two units on one line. Did any older rule weaken (the base lint as oracle on the base's Viper:
`build/m4.5f3/s3/base/vpr` and `base/selftest`; the lint-owner reports 0 newly refused and only the new shapes newly
admitted: spot-check it)? Are the mutants it calls equivalent really equivalent?

Lead with the verdict (blocking / should-fix / notes), mark each claim [R] or [I], and give each finding a Viper file
that shows it (under `build/m4.5f3/s3/audit-gl/`).
