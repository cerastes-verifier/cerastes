# Audit G2 (M4.5f3 session 3): re-read of the preprocessor-channel fix, 30 minutes

You are the soundness-auditor (read-only). **Never call the `advisor` tool** (the owner's Fable budget is nearly spent
this week; this audit runs on Opus by the owner's choice). Write nothing but notes and probes under
`build/m4.5f3/s3/audit-g2/` of the session worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`
and your report `build/m4.5f3/s3/auditor-report-4.md` (as well as handing it back). Machine share: at most 2 verifier
runs. Stop every process you start. Time box: 30 minutes; lead with the verdict.

**What you read:** the fix's diff `git diff refs/tmp/f3-s3-snap-g1 refs/tmp/f3-s3-snap-g2 -- src internal` (commit
`6c95ed26`, checked out in the audit worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit`
with its frozen binaries `g2` in `build/`; `. build/env.sh` there): `src/backend/pp_scan.cpp`, `pp_scan.h`,
`annotation_checks.cpp` (section R4d, `check_preprocessor_operators`), `diagnostics.def`, `CMakeLists.txt`; record
0074 item 18's paragraph "The preprocessor channel" (the rule the owner chose and its as-built widenings); Audit G's
finding 1 (`build/m4.5f3/s3/auditor-report-2.md`) and its probes `build/m4.5f3/s3/audit-g/m0*`; the implementer's report
`build/m4.5f3/s3/edg-backend-p-report-1.md` (its 48-case attack script `build/m4.5f3/s3/edg-backend-p/attack.py`, a
differential fuzz against the stock front end's `-E`, the system-header sweep).

**The question:** can a program still make cerastes's preprocessing of an annotation's argument change the program
it reads and not the one another compiler builds? Attack the scan: a `__COUNTER__` or `_Pragma` that reaches the
front end without the token in any own file (pasting the scan's widening misses, a system macro outside the closure,
a macro defined on the command line (the driver's `-D`: refused?), `#include` of a file by a computed or macro name, a
file the scan reads differently from EDG: trigraphs, UCNs in identifiers (`_Pragma`?), a BOM, `\r`-only line
ends, a `??/` splice, `#line`, `#embed`, a header included twice under different paths, a file EDG marks system by a
pragma or a `--sys_include` that the scan's "own file" test misses; and another stateful channel than these two
(`__INCLUDE_LEVEL__`, `__LINE__` and `#line`, `__TIMESTAMP__`, `__has_include` with side effects, `#pragma` directives
inside a macro argument, which every compiler processes at collection). Is "system header" decided the same way the
rest of the back end decides it, in both modes? Does every refusal end the run with no verdict, in every mode? Lead
with the verdict (blocking / should-fix / notes), mark each claim [R] or [I], and give each finding a program.
