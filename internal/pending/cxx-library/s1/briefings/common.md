# Rules for every agent of the C++ library row, session 1

**The row.** cerastes reads libc++ on every platform, but an ordinary Linux build reads and links libstdc++. So sizes, types and
macros that come from the C++ library can be another library's than the program's, and a wrong program can verify. This row
makes cerastes read the library that the build links. Session 1 prepares it: nothing a user sees changes, except two options and
`<cstdlib>` under a library that is not the default. The plan: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/.claude/plans/cxx-library.md (your briefing names the
sections you need). The planning's evidence: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/pending/cxx-library/planning/README.md.

**Paths.** W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library (branch cxx-library; base commit f292611d16, whose code equals main 67c4f6525e, full check green).
S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1 (git ignores it).
- Never `cd` into any worktree or directory. Use absolute paths and `git -C`. A `cd` can move the whole session.
- Your scratch goes only under S/<your role>/. Nothing in /tmp but what a tool makes by itself, and you remove that.
- Other worktrees (.claude/worktrees/m5b-keep-written, s15, s18, m4.5e3, ...) belong to live sessions: read only, no process there.
- You make no commit, no push, no branch and no stash. The orchestrator cuts every commit.

**Files.** Edit only the files that your briefing gives you. Never edit an `// expect:` line, a golden or a self-test's expected
value of an existing test: report the difference instead (invariant 1). No change in third_party/edg at all.

**Machine** (32 threads, 58 GB, shared with other sessions; at most 20 verifier runs over all sessions). Before a batch and a
minute into it: `uptime`, `free -g`, `pgrep -c java`. Your share is in your briefing. Batches only through `xargs -P` or a
tool's `-j`, never a bare `&` loop. Every run with the prover goes through S/tools/memrun (slice cerastes-cxxlib.slice, 24 GB for
the session, 10 GB a run). Builds with `nice`. If you stop a run, kill its whole process group and check `ps` for its z3 and java.
One `run_tests.py` runner at a time in the session.

**Tools of the planning** (/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/pending/cxx-library/planning/tools/) hard-code dead scratch paths: copy them to your
scratch and re-point them, never run them as they are. Run `cpfe` and `cerastes-fe` with an output directory of their own
(they write *.int.c and *.ti files into the working directory: use `env -C <scratch dir>`).

**Facts, not hopes.** Report what you ran, with the command, the count and the path of the output. A check that did not run is "not
run". A result that differs from what the briefing expects is a finding: report it, do not explain it away and do not work
round it. A wrong program that verifies, or a construct that is accepted by guess, is reported at once as the first line.

**Questions.** How to build what the plan already says: ask the agent `counsel` yourself (Opus; at most two calls for your task;
brief it with the facts, the paths and your recommendation; list the calls and answers in your report). A question of soundness,
of scope, of rule text or of an `expect:` line goes to the orchestrator in your report. If a permission is denied: stop and
report it.

**State and report.** Keep S/<your role>-state.md current (what is done, what runs, paths), so that a fresh agent could go on
from it. Write your report to S/<your role>-report-<n>.md and hand the same text back, at most 60 lines, the outcome first.
Before you hand back, stop every process that you started.
