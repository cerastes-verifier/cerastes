# For every auditor of M4.8 session 1
W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8, S = W/build/m4.8/s1. You cannot write in the repository; your probes and your report go under
the folder your brief names (S/audit-<x>/), report S/audit-<x>/report.md; hand back its path, the verdict and the blocking list.
Never `cd`; never `kill` (S/tools/stopours.sh); nothing large in /tmp. Verifier runs: on the clang4 lane by S/lane.md (4 jobs by day, more from 21:00 to 05:00
UTC by load), or at most 1 small run at a time here through S/tools/memrun. A run killed by a limit is "not measured".
**The base's build is S/frozen/base/cerastes (S/base-wt/build/env.sh; on the lane frozen/base/cerastes).** A wrong program that verifies on the base too is older than the
diff: say so with both runs; it does not block the diff by itself (the owner's rule of 2026-12-28), a form that the base refused and the diff lets through does.
Classify: BLOCKING (a wrong program verifies through the diff; an expectation changed outside the flips; evidence that does not show what it claims), SHOULD-FIX,
NOTE. For each finding: the program on disk, both builds' output, the line of code. Say what you did not reach. Try to break it: programs, not opinions.
