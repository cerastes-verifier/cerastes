# Audit GL2 (M4.5f3 session 3): re-read of the lint's Part G fixes, 30 minutes

You are the soundness-auditor (read-only). **Never call the `advisor` tool** (the owner's Fable budget is nearly spent
this week; this audit runs on Opus by the owner's choice). Write nothing but notes and probes under
`build/m4.5f3/s3/audit-gl2/` of the session worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`
and your report `build/m4.5f3/s3/auditor-report-5.md` (as well as handing it back). At most 2 `java` processes at a
time (each lint run starts one); no Silicon. Stop every process you start. Time box: 30 minutes; lead with the verdict.

**What you read:** `git diff refs/tmp/f3-s3-snap-gl refs/tmp/f3-s3-snap-gl2 -- scripts` (commit `2d82139c`, checked out
in `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit-gl`; run the lint from there); the
lint-owner's report `build/m4.5f3/s3/lint-owner-report-3.md` (four items: a `pf_` application in a ghost value with its
callee's `requires` rows; a cell read `loc(block_of(X), offset_of(X) + I).v_<t>` tied to its two rows; your round's
blocking finding (a getter unit under `old`) and should-fix (G2 by spacing); the `seen` twin) and `-report-2.md` (the
emitted shapes from the C tests that forced items 1 and 2: `build/m4.5f3/s3/g1/run2/vpr/`, e.g. the `ghost_seq_pure_value`,
`ghost_init_*`, `ghost_loop_prefix` files); your own previous report `build/m4.5f3/s3/auditor-report-3.md` and its probes
`build/m4.5f3/s3/audit-gl/` (rerun them: each must still be refused or clean as you judged). The base lint at Commit 4
(`git show 6cbd327f:scripts/lint_viper.py`) is the oracle.

**The question:** do the two widenings (items 1 and 2) admit hand-made Viper the encoder never writes that could hide
a failure: a `pf_` application whose `requires` row is missing, weaker, after the statement, over other arguments, or
reads memory; a callee that is not `pure` or reads the heap; a cell read with no rows, rows over another cell, rows
after it, a `Ref`/`Perm` field, a nested `loc`; the same shapes in a real local's assignment or a `check`'s assertion
(where the older rules must still decide); and did `lint_pf_applications`'s new skip widen any line outside a ghost
local's assignment? Are your round's two findings closed? Lead with the verdict (blocking / should-fix / notes), mark
each claim [R] or [I], and give each finding a Viper file.
