# soundness-auditor (Opus), round Q3: the re-read of the two fixes in question 2140 (time box 40 minutes)

Read S/briefings/common.md (S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1); S/auditor-report-q2.md; record 0011's last section in /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/decisions/0011-verify-driver.md; S/edg-backend-A-report-5.md.
**Scope: the diff between round Q2's snapshot and now:** `git -C /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library diff refs/tmp/cxxlib-s1-q2140 refs/tmp/cxxlib-s1-q2140b -- src`. Drivers: S/frozen/q2140b-p/cerastes (part P's vlibc: what lands) and
S/frozen/q2140b/cerastes (the pinned vlibc).
1. Is the third reading now the erased one in every respect (the compiler's macros, no cerastes attribute), and is it compared with the erased reading, not the annotated? Q2's
   er, er2, er3 again, and variants: a header that tests something which differs between the annotated and the erased reading in the other direction.
2. The list of files that only the third reading opens: how is a file identified (name, canonical path, bytes), and is there a file that it opens and that is taken for one the
   run opened? Hard links, links, the same bytes at another place whose own includes differ, a file opened only for a guard, one that the front end skips by its include history,
   an empty file.
3. The command line's refusals (stdarg.h, stdc-predef.h, a file, `=`): can a directory be reached in another spelling?
4. Does anything that Q2 found held no longer hold?
Stated or open, not to report again: record 0011's "Not closed", questions 2142, 2143.
2 verifier runs at a time, through S/tools/memrun. Scratch: S/audit-q3/. You edit nothing. The report in the hand-back: the verdict first, at most 35 lines.
