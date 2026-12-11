# Audit G3 (M4.5f3 session 3): second re-read of the preprocessor-channel fix, 30 minutes

You are the soundness-auditor (read-only). **Never call the `advisor` tool** (the owner's Fable budget is nearly spent
this week; this audit runs on Opus by the owner's choice). Write nothing but notes and probes under
`build/m4.5f3/s3/audit-g3/` of the session worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`
and your report `build/m4.5f3/s3/auditor-report-6.md` (as well as handing it back). Machine share: at most 2 verifier
runs. Stop every process you start. Time box: 30 minutes; lead with the verdict.

**What you read:** the second round's diff `git diff refs/tmp/f3-s3-snap-g2 refs/tmp/f3-s3-snap-g3 -- src internal`
(commit `12579b44`, checked out in the audit worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit`
with its frozen binaries `g3` in `build/`; `. build/env.sh` there); the first round's diff for context
(`git diff refs/tmp/f3-s3-snap-g1 refs/tmp/f3-s3-snap-g2 -- src`); record 0074 item 18's paragraph "The preprocessor
channel" as rewritten (its "As built" and "Open" text: check every claim); Audit G2's report
`build/m4.5f3/s3/auditor-report-4.md` and its probes `build/m4.5f3/s3/audit-g2/` (`v.sh <abs-file> <c23|c++20> [driver
args]`: rerun every one); the implementer's `build/m4.5f3/s3/edg-backend-p-report-2.md` (its attack script, 60 cases,
and fuzz).

**The question:** are Audit G2's three blocking findings and its BOM finding closed, and does the round's widening
(every macro of the IL in the taint closure, one own-file predicate, the piece pool over the replacement lists of the
macros the program names, transitively) leave any route by which `__COUNTER__` or `_Pragma` reaches the front end from
an annotation's argument without a refusal: a macro the program does not name directly but reaches through another's
expansion, a piece handed over by a function-like macro's argument, `__VA_OPT__`, a macro redefined between uses
(the closure reads which definition?), `#undef` then `#define` of a system macro's name in an own file, a macro whose
definition the IL's list does not keep (a pushed/popped one), `defined(...)`, `__has_include`, include guards? Does it
newly refuse a program it should not (spot-check: regenerate a few hundred existing tests' outcomes? the implementer
reports no change across the corpus: read how). Lead with the verdict (blocking / should-fix / notes), mark each claim
[R] or [I], and give each finding a program.
