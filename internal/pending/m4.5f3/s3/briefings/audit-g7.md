# Audit G7 (M4.5f3 session 3): re-read of what Commit 5 took after the last re-reads, 30 minutes

You are the soundness-auditor (read-only). **Never call the `advisor` tool** (the owner's Fable budget is nearly spent
this week; this audit runs on Opus by the owner's choice). Write nothing but notes and probes under
`build/m4.5f3/s3/audit-g7/` of the session worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`
and your report `build/m4.5f3/s3/auditor-report-10.md` (as well as handing it back). At most 2 verifier runs. Stop every
process you start. Time box: 30 minutes; lead with the verdict.

**Why:** Commit 5 (`4813b112`) took three changes after their last audit: the preprocessor rule's sixth round (Audit G6's
F1: character-literal content read like raw strings), the lint's fix of Audit GL2's should-fix (cell rows compared with
grouping kept; residue words on a word boundary), and the harness's `-D` in `// verify-options:` (function-like
macros included). The owner's rule for this item (Q-s3-8) is that what a re-read now finds is recorded open, with no
further code round in this session: rank your findings by reachability and say which a later round should take.

**What you read** (in the audit worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit`,
checked out at `4813b112`, its `build/` holding the frozen `g7` binaries, which are Commit 5's; `. build/env.sh` there):
`git diff refs/tmp/f3-s3-snap-g6 4813b112 -- src` (the sixth round; Audit G6's report
`build/m4.5f3/s3/auditor-report-9.md`, its probes `build/m4.5f3/s3/audit-g6/`, the implementer's
`build/m4.5f3/s3/edg-backend-p5-report-2.md`); `git diff refs/tmp/f3-s3-snap-gl2 4813b112 -- scripts/lint_viper.py`
(Audit GL2's report `build/m4.5f3/s3/auditor-report-5.md`, the fix's report `build/m4.5f3/s3/lint-owner-report-4.md`);
`git diff refs/tmp/f3-s3-snap-gl2 4813b112 -- scripts/run_tests.py scripts/test_run_tests.py tests/README.md` (the `-D`
option: can a test header now pass something to the driver that changes what a test means, e.g. `-D__CERASTES__`
spelled otherwise, a macro that redefines a cerastes name, or an option that is not `-D`?); record 0074 item 18's
paragraph as filed in `4813b112`.

**The question:** does any of the three changes open a route (a wrong program that verifies, Viper the lint admits that
the encoder never writes, a test header that changes a test's meaning), and is each claim of item 18's paragraph about
the sixth round true? Lead with the verdict (blocking / should-fix / notes), mark each claim [R] or [I], and give each
finding a program or a file.
