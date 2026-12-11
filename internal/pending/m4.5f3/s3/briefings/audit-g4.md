# Audit G4 (M4.5f3 session 3): third re-read of the preprocessor-channel fix, 30 minutes

You are the soundness-auditor (read-only). **Never call the `advisor` tool** (the owner's Fable budget is nearly spent
this week; this audit runs on Opus by the owner's choice). Write nothing but notes and probes under
`build/m4.5f3/s3/audit-g4/` of the session worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`
and your report `build/m4.5f3/s3/auditor-report-7.md` (as well as handing it back). Machine share: at most 2 verifier
runs. Stop every process you start. Time box: 30 minutes; lead with the verdict.

**What you read:** the third round's diff `git diff refs/tmp/f3-s3-snap-g3 refs/tmp/f3-s3-snap-g4 -- src internal`
(commit `295e4382`, checked out in the audit worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit`
with the frozen binaries `g4b` in `build/` (g4 rebuilt after a comment-only edit; its regeneration is identical to
g4's); `. build/env.sh` there); record 0074 item 18's paragraph "The preprocessor channel" as now filed (its "As built",
"Open" and "By design" text: check every claim, the fixpoint's in particular); Audit G3's report
`build/m4.5f3/s3/auditor-report-6.md` and probes `build/m4.5f3/s3/audit-g3/` (rerun every one), and Audit G2's
`build/m4.5f3/s3/audit-g2/` probes; the implementer's `build/m4.5f3/s3/edg-backend-p3-report-1.md` (attack script, 76
cases; fuzz including `fuzz/fuzz_names.py`).

**The question:** is the class closed: does any way of forming an identifier the fixpoint does not model still carry
`__COUNTER__`, `_Pragma` or a tainted macro into the expansion of an annotation's argument (a pp-number pasted
with an identifier: `1##x`? a token from `__FILE__`/`__LINE__`/`__DATE__`, `__func__`? a header name or `#include` of a
file that defines a macro (is every file the front end reads an own file or in the IL's list)? `#define` of a macro
inside a ghost or annotation argument (a directive inside a macro argument)? `__VA_OPT__`? alternative tokens `%:%:`?
a macro defined in a header included only inside an annotation's argument?); is the fixpoint's piece rule right (a
token of a reachable macro's replacement list that is itself a macro parameter of an enclosing function-like macro;
`#` and `##` interplay); and does the rule refuse no program it should not (the implementer reports no corpus change:
read how)? Lead with the verdict (blocking / should-fix / notes), mark each claim [R] or [I], and give each finding a
program.
