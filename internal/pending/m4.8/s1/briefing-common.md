# Rules for every agent of M4.8 session 1 (read once, first)

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8 (branch m4.8; the only worktree you touch)
S = W/build/m4.8/s1 (scratch; tools in S/tools, README there; state log S/orchestrator-state.md is the orchestrator's)
Plan: W/.claude/plans/m4-8-c-parity-close-out.md: read Context (the owner's answers), §2 and §6 session 1; nothing else of it.
Base code: 6a648313a2 (HEAD's src/ is the base's). Never merge or read-write another worktree. Rows S19, S20, S21 and others are live.

- NEVER `cd` in Bash: use absolute paths and `git -C`. Nothing large under /tmp (a small memory disk): use S/.
- Your state file: S/<role>-state.md, current at every step. Your report: S/<role>-report-<n>.md, AND your final message (verdict first, short).
- Edit only the files your briefing gives you. An edit elsewhere is a stop: hand back and say what you need.
- `expect:` lines of existing tests are never edited (invariant 1). New tests' lines may be corrected after their first run, each listed.
- Fail closed: a form that is not in your scope and turns up is refused/pinned, never approximated; tell the orchestrator.
- No `inhale`/`assume`/axiom/trusted row/method without a body/Silicon option.
- Verifier runs on this workstation: at most 2 at a time for the whole session, small programs only, always through S/tools/memrun
  (slice cerastes-m4.8.slice, 12 GB together, 9 GB a run); check `pgrep -c java` first (never more than 20 minus it).
  No-Silicon runs (regeneration, refusals through the hook, front end) at up to 8 jobs. Everything larger goes to the clang4 lane (edg-backend
  writes S/lane.md when it is ready: how to run there). clang4 is shared: `uptime`, `free -g` first; 4 jobs of ours from 05:00 to 21:00 UTC,
  more at night by its load. A run killed by a memory or time limit is "NOT MEASURED", never an outcome.
- Stop a process ONLY with S/tools/stopours.sh <pid> (never `kill` on pgrep/ps output). Leave no process behind.
- Builds: `flock W/build/m4.8/build.lock cmake --build W/build/cmake -j 10 --target ...`. Compare against a FROZEN binary, never the live build.
- Never wait more than 4 minutes in one call. A run over an hour: hand back its command, the orchestrator starts it.
- At about 300,000 tokens of context: bring the state file up to date and hand back.
- `counsel` (Opus, Agent tool, subagent_type counsel): up to 3 calls a part, for how to build what the record and plan say; brief it by
  paths; its report S/counsel-<role>-<n>.md. Never for a change of rule, scope, `expect:` line or a soundness question: those come to me.
  You do not call `advisor`, nor spawn any other agent.
- Do not commit; do not `git stash`; do not stage anything but `git add -N` for a new file under src/.
- Style: tool code in the house style (CLAUDE.md, "Conventions"; scripts/format.sh). Tests are not formatted.
- Say exactly what ran and what did not. "Not run" is a fine result; a guess written as a result is not.
