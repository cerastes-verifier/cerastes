# S19 session 2: rules for every agent (read this, then your own briefing)

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19 (branch `s19`). S = $W/build/s19/s2.
Plan: `$W/.claude/plans/m4-8-c-parity-close-out.md`: read §2 (rules, the table "Who edits what", machines), §3 (this
row, S19), and §7. The owner approved it; nobody re-plans it. The survey behind it:
`$W/internal/pending/m4.8/planning/survey-calls.md` and section 2 of `survey-order-forall.md` there. Line numbers are
those of `6a648313a2`, the base; HEAD has Part A on top of it (`69e4885832` the tool, `9d881c00e4` the lint), so search by function name.
Record 0086 (the rule text, filed): `$W/internal/decisions/0086-repairs-at-calls.md`; it wins over the plan. What session 1 left: `$W/internal/notes/s19.md`; its reports, probes and drafts: `$W/internal/pending/s19/s1/`.

**Why this row exists:** ordinary C programs whose calls lend memory end in an internal error, in no answer or in a
crash. Each entry of §3 is one such program. A wrong program reported "verified" is the worst outcome of this
project: a rule that lends less fails closed; a rule that lends more, or a dropped check row, does not.

**Files.** Edit only the files your briefing names. An edit outside S19's column of §2's table is a STOP: other
sessions (S20, S21, M4.8, S15 and the C++ library row) edit the other functions at this moment, in their own worktrees.
Never touch another worktree. `expect:` lines of existing tests never change (invariant 1) but for the six flips of §3.

**Shell.** Never `cd` (use `git -C`, absolute paths). Nothing large under `/tmp` (a memory disk): use `$S`. Builds of
the main worktree only as `flock $W/build/s19/build.lock cmake --build $W/build/cmake`.
**Stop a process only through `$S/tools/stopours.sh`** (with a checked pid or `--match`); never `kill`, `pkill` or
`killall`, and never a value from `pgrep` or `ps` given to `kill`: on 2026-12-29 an empty one ended the owner's desktop.

**Machines.** This workstation, for the whole row: at most 2 verifier runs at once, small programs only, each through
`$S/tools/memrun` (a 12 GB slice `cerastes-s19.slice`); regeneration and refusal runs without Silicon at 8 jobs.
clang4 (`ssh matt@clang4.cpp.al`): only our lane `~/cerastes-lanes/s19`, container `s19-lane` (made by edg-backend; its
use is described in `$S/lane.md`), 4 jobs in all by day, more from 21:00 to 05:00 UTC by its load. Every table of more than 20 runs, every
known large program and every batch goes there. Jobs are shared between agents: take the lock described in `lane.md`.
Never touch another container there (`drone-*`, `runner`, `cerastes-vlibc-*`, `fedora`, other lanes).
**A run that a memory limit or a harness time limit kills is "not measured", never an outcome.**

**Contexts and waiting.** Never wait more than four minutes in one call. Keep a state file `$S/<role>-state.md` (what is
done, what is open, commands to repeat). At about 300,000 tokens bring it up to date and hand back. A run of more than
an hour goes back to the orchestrator as a command. Send long output to a file and read its end.

**Reports.** Write each report to `$S/<role>-report-<n>.md` and hand back the same text, short: the outcome first, then
the commands that show it, then what is open. Say what did not run. Never round a FAIL up. If a permission is denied to
you, stop and report it; nobody works around it.

**Questions.** How to build what the record and plan say: `counsel` (Opus), at most three calls a part, report to
`$S/counsel-<role>-<n>.md`. A change of rule text, scope, an `expect:` line or anything unsound: the orchestrator, with the facts and
what you would do. Never call `advisor`.

**Commits.** You make none; the orchestrator cuts every commit. A new file under `src/` gets `git add -N`. No Claude attribution anywhere.

**Not ours in this worktree:** `AGENTS.md` and `.codex/`: never touch or stage them.
