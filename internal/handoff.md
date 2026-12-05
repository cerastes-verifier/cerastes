# Handoff after the planning of M4.5f1 (2026-12-05) — the next session is M4.5f1, session 1 (execution)

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**The next session is M4.5f1 Predicates, session 1**, an execution session run by the orchestrator from the approved
plan `.claude/plans/m4-5f1-predicates.md` (its §0 has the command, the worktree and the reading list; its §4 is
session 1). The planning session's entry in `internal/status.md` says what was decided.

## 1. State

- **Git.** `main` holds M4.5e2's five sessions and is pushed up to `2a6379c8` (session 5's close-out). On top of it,
  local and NOT PUSHED: the owner's answers to session 5's questions (`7024e016`) and this planning's two commits
  (owner step 1). Session 5's commits in `main` have NEW hashes, because the owner rebased them over PR #42 (the Windows
  stage): H1 `6e1dad0f`, the merge sort `0e4d3a26`, the audit's fixes `a0120afc`, the close-out `2a6379c8` (the old
  ones, `6c2790b9`, `fc238077`, `cd1f5221`, are in no branch). The branch and the worktree `m4.5e2-s3` are gone.
- **M4.5e2 is closed** (record 0065 accepted for the items built, M8 for the rest; `plan.md`'s row).
- **M4.5f1 is planned, not started: 0 of 2 sessions (likely 3) used.** The owner approved the plan on 2026-12-05 with
  questions 545 to 548 (`internal/questions.md`, the last block): the value inside a predicate is read by a getter
  function and by the direct form; the lint's token-level check is lane L of session 1; no optional part is built
  (question 451 is settled: M8); a predicate is exactly `cerastes_owns_block(p)` over one pointer parameter (no
  value clause). Record 0069 does not exist yet: session 1 files it from the plan's §2 before code.
- **The worktree of the session exists and is empty of builds:** `.claude/worktrees/m4.5f1`, branch `m4.5f1`, made
  from this planning's commit; no submodules, no bootstrap (the plan's Step 0).
- **The full check.** Its last run was GREEN on the box at `cd1f5221`, session 5's tip BEFORE the rebase
  (`CERASTES_LONG=1 scripts/check.sh`, 24 jobs, 2026-12-05: 19,951 passed, 0 failed, 12 skipped; the VIR self-test
  4,166). **`main`'s tip has had no full check of its own since the rebase over PR #42** (PR #42's own check was
  green on its branch): a failure in session 1's check that has nothing to do with predicates may come from there.
- **The row freeze of record 0067 is built and PARKED, not in effect** (item 14): `refs/tmp/e2-s4-frz4`, BASED ON
  `a62e9a36`; it lands only by re-applying its diff (`git diff a62e9a36 refs/tmp/e2-s4-frz4`) onto the lint as it
  stands, never by checking its files out, and only after the token-level check (the plan's §3). The lint is a full
  gate until then.
- **No wrong program that verifies is known.** One false alarm the owner wants fixed before M4.8 is the row S11 of
  `plan.md` (a pointer into a heap structure's `int` member loses its loop place in a unit that allocates `int`
  arrays; `internal/notes/m8.md`, "Added by M4.5e2 session 5").
- **EDG** pins `f0ed5525af` of `cerastes-verifier/edg-compiler` (record 0066), unchanged; **vlibc** `6e41fbe`,
  **vlibm** `1e6982e` unchanged.
- **Machines.** This workstation: the planning session started no container and left no process (zombies: 1 at the
  close, the desktop's own; not counted at the start). Not this session's and left untouched: the worktrees
  `.claude/worktrees/m4.5e1e2b` and `.claude/worktrees/m4.5e1e2c-e` and about 950 snapshot refs under `refs/tmp/`
  (older sessions'; §2 step 3); **a worktree `.claude/worktrees/test-style` (branch
  `test-style`, 6 GB, at `7024e016`) that appeared at 09:47 on 2026-12-05, during the planning, made by someone
  else: never touch it.** The box `clang4.cpp.al` was not reached by the planning; it still holds the lane
  `~/cerastes-e1e2/base` at `cd1f5221` (12 GB with its build) for the next full check: move it with
  `git bundle create <b> 13720dfe..m4.5f1` (`13720dfe` is the newest commit the lane and `main` share).

## 2. Owner steps

1. **Push `main`** when you wish: `git -C /home/mborland/Documents/cerastes/cerastes push origin main` (three commits:
   your answers and the planning's two; documents only; nothing new in the EDG fork).
2. **Start M4.5f1, session 1:**
   `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f1 && claude --agent orchestrator --model opus --effort xhigh`,
   first message `M4.5f1, session 1, from Step 0 (.claude/plans/m4-5f1-predicates.md)`.
3. **Older leftovers on this workstation, when you wish** (not needed by any session): the worktrees
   `.claude/worktrees/m4.5e1e2b` (thousands of uncommitted paths: look before removing) and
   `.claude/worktrees/m4.5e1e2c-e`, the branches `m4.5e1e2-arrays-of-structures` and
   `m4.5e1e2b-arrays-of-structures`, and about 950 snapshot refs under `refs/tmp/`. The scripts written for them
   (`internal/pending/m4.5e2/s1/cleanup.sh`, `internal/pending/m4.5e2/replan-2/cleanup.sh`) predate today's state and
   were NOT re-read against it by the planning: read one before running it. **Never delete `refs/tmp/e2-s4-frz4`**
   (the parked freeze, which M4.5f1's lane L needs): the first script's closing lines suggest deleting every
   `refs/tmp/e2-*`, which would take it. Leave `.claude/worktrees/test-style` and `.claude/worktrees/m4.5f1` alone.

## 3. Notes for later sessions

In `internal/notes/<session>.md` (`internal/notes/README.md` has the table). This planning rewrote `m4.5f.md` (now
M4.5f2's and M4.5f3's: the forms M4.5f1's plan sends to M4.5f2 are there) and added blocks to `m8.md` (the predicate
and `pure` forms with no consumer), `m4.6.md` (question 451) and `s9.md` (lane L). The surveys behind M4.5f1's plan
are `internal/pending/m4.5f1/planning/` (`traps.md` is on the orchestrator's reading list).

## 4. Rules for every session

- **The rules live in three places:** `CLAUDE.md` (invariants, commands, conventions), `plan.md`'s "Session protocol"
  (planning, running and cleanup rules; the consumer rule in M4), `.claude/agents/orchestrator.md` (the execution
  session's standing rules: reading, questions, audits, commits, stopping, cleanup, document budgets).
- **Pre-approved** (owner): a session may retire or re-expect exactly the rejection pins its plan lists (its "Flips"),
  and no others; a pin whose construct stays rejected keeps its `expect:` line, and only its message and `Pins:`
  comment name the new session. A new test's `expect:` line may be corrected after its first run, each listed in the
  status entry (question 160).
- **The ensemble:** the orchestrator (Opus at `xhigh`), the soundness-auditor (Fable at `xhigh`, a fresh instance per
  round), Sonnet agents with disjoint files (edg-backend: `src/backend`, `src/driver`, build; il-analyst: `src/vir`,
  `src/viper`, probes, spikes, one holder of `lower.cpp` at a time; test-mutator: `tests/`, the harness, and the lint
  (with a lint-owner lane while the row rules stay a gate: record 0067 item 5)). Only the orchestrator calls the
  advisor. Every agent writes its reports to `build/<session>/<role>-report-<n>.md` too.
- **Questions:** the advisor first; a question that blocks a commit or a part goes to the owner the moment it blocks
  (the question dialog, a push notification first when the owner may be away); the rest at the close, each in full:
  whether it is fail closed or unsound first, the facts, every option with its consequence, a recommended default.
  Settled questions are appended to `internal/questions.md`.
- **Tests:** on this workstation or the box, whichever is faster; the plan lists every run; `check.sh` once, after the
  last code change, with the default `TMPDIR`; if its only failures are new timeouts and the fix only adjusts those
  tests' limits, run just those tests and be done, never a second full check (owner, 2026-12-04); before it, choose
  the fastest way to run the whole suite (the box at no job cap between 21:00 and 05:00 UTC beats this workstation's
  default 8 jobs, about 5 hours) and clean up wherever it ran (owner, 2026-12-04; the recipe is the memory note
  `fastest-full-check`); a baseline (`scripts/regen_vpr.py` and the VIR self-test) before any change to `src/`, and
  `scripts/vprdiff.py` against it after each item.
- **Worktrees and builds:** each session works in its own worktree (`.claude/worktrees/<session>`, submodules cloned
  with `--reference` to the main checkout's stores, then `silver` inside Silicon, then `scripts/bootstrap.sh`), never
  builds in the main checkout, and serializes builds with `flock build/<session>/build.lock cmake --build build/cmake`
  (`lockf` does not exist on this workstation). Operational know-how (snapshots with a temporary index, the box's
  lanes, doc pitfalls, tool pitfalls): `internal/notes/process.md`.
- **Containers** are started with `docker run --init`, named for what they are, and removed at the close unless this
  file names them for the next session.
- **Commits:** local, without asking; no Claude attribution trailer (`CLAUDE.md`); the owner pushes; a retired test is
  deleted in the working tree and its deletion staged only in the commit that lands its feature.
- **The close:** the cleanup on every machine and the document budgets (`.claude/agents/orchestrator.md`, "Closing the
  session"); this file rewritten within 250 lines.

## 5. Known gaps carried

Moved to `internal/notes/m8.md` ("Known gaps carried").

## 6. Process notes

Moved to `internal/notes/process.md`; the rules that every session needs are in §4.

## 7. Acceptance

Each session's acceptance commands are in its plan (`.claude/plans/`); the results of finished sessions are in
`internal/status.md` (the latest entry) and the commits it names. M4.5f1's are its plan's §9.

## 8. Questions for the owner

**None is open.** Session 5's two questions were answered on 2026-12-05 (Q1 "Fix this before M4.8": the row S11 of
`plan.md`; Q2 "Move them to long tests": flip F3 of M4.5f1's plan, session 1's Commit 0), and the planning's
questions 545 to 548 were answered in its dialog; all are logged in `internal/questions.md` (the last block).

**For review only (no decision waiting):**
- What the plan narrowed after your answers, which you approved with the plan (each fail closed): an instance stands
  only in the contract of a function with a body, with no other atom beside it; a getter is not applied in a
  `check`; a call of a function whose contract holds an instance is a statement of its own. M4.5f2 inherits these
  with about a dozen other forms, so its estimate of 1 (2) is re-sized at its planning.
- One spelling differs from the preview of question 545: with one `cerastes_unfolding` that also takes values, the
  direct form's entry value is `cerastes_old_value(cerastes_unfolding(P, e))`, not `cerastes_old(…)` (a C comma is
  not a place). The plan's probe P87 (b) has the alternative that keeps the previewed spelling for places only.
- What the planner settled with the advisor (`internal/questions.md`, the last paragraph of the last block): the
  liveness cell stays beside an instance; getters get the name family `pg_`; fact (ii) is not written for a getter;
  no default-tier twin for the merge sort.
