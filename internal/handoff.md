# Handoff after the planning of M4.5f2 (2026-12-06) — the next session is M4.5f2, session 1

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**The next session is M4.5f2 (Recursive predicates), session 1**, an execution session: row 1 of `plan.md`'s "The
order of what is left". Its plan is `.claude/plans/m4-5f2-recursive-predicates.md` (approved by the owner on
2026-12-06; four sessions); it starts from the plan's §0 and Step 0. S11 (a short row) may run any time before M4.8.

## 1. State

- **Git.** `main` holds, on `1061ee9f` (M4.5f1's close-out, which is `origin/main`): two documentation commits of
  another session of 2026-12-06 (`7bf94a19`, `14841ffa`: the README and the user and developer pages) and this
  planning's commit (documents only). **Not pushed.** M4.5f1's commits are merged and pushed; the branch `m4.5f1`
  and its worktree are no longer needed (§2).
- **M4.5f2 is planned as four sessions** (the row said 1 (2); the owner, question 553, on "3, likely 4"; the cold
  read sized the loops part at a session of its own). Session 1: probes P88 and spikes S57, record 0070 filed,
  the re-homing commit, recursive predicate bodies (Commits R, 1a, 1). Session 2: recursive getters, value clauses
  and the category `fold`, `stack.c` (Commits 2, 3). Session 3: predicates in loops and measures, `sum.c` and
  `popn.c` (Commits 4, 5). Session 4: the tutorial chapter, the pages, the acceptance tests, the row's close.
- **Decided at the planning** (questions 549 to 554, `internal/questions.md`, the last block): 549 the `-D` route
  of `cerastes_old_value`'s `typeof` is a listed limit (M8); 550 a list's length is bounded by a value clause of the
  predicate, checked at a `fold` under a new category `fold`; 551 a recursive getter's measure is written or
  implied; 552 and 554 recursive `owning` fields are a new flat row **M4.5f4**, right after M4.5f2 and before
  M4.5f3, with its own planning (`internal/notes/m4.5f.md`); 553 one row.
- **Nothing was built or run by the planning:** its design rests on four read-only surveys of the code and of the
  pinned Silicon, a cold read by a fresh agent and three advisor reviews (`internal/pending/m4.5f2/planning/`). The
  cold read found no way for a wrong program to verify under the rule text; spike S57 at the start of session 1 is
  what tests the design on Silicon, the loops' included. The loop design has no fallback: its spike row stops the
  session and asks.
- **The full check is green** on `35aeaa50` (the box, long tier, 2026-12-06 06:37Z to 08:34Z): tests 20,464 passed,
  0 failed, 12 skipped; `lint_viper` 8,512 files clean; the VIR self-test 4,197 + 827 cases, 0 problems. Every
  commit after it changes documents only; the two documentation commits of the other session were not checked by
  this session (they touch `doc/` pages: `scripts/build_docs.sh` and `check_doc_examples.py` are part of the next
  full check).
- **No wrong program that verifies is known.**
- **The row freeze of record 0067 is still PARKED**, not in effect. Its work is `refs/tmp/f1-s1-freeze`
  (`e532fcda`, re-applied onto the lint, never checked out) and `refs/tmp/e2-s4-frz4`; the lint's open list is
  `internal/notes/s9.md`. M4.5f2's lint rules are G rules either way (the plan's item 13).
- **The accepted Silicon warning (record 0062 item 11) is NOT accepted for getters.** The planning's survey of the
  pinned sources found the recursive-unfolding arm unreachable for the shapes M4.5f2 emits and expects no warning
  for the ports' getters; the plan's S57 (g) decides whether the readers are widened.
- **EDG** pins `f0ed5525af` of `cerastes-verifier/edg-compiler`, unchanged (upstream main is ahead; `plan.md`'s row
  M5b moves the pin). **vlibc** `6e41fbe`, **vlibm** `1e6982e`.
- **Machines.** The box `matt@clang4.cpp.al`: not reached by the planning; the lane `~/cerastes-e1e2/base` at
  `35aeaa50` (built; the next full check bundles `35aeaa50..<branch>`; image `cerastes-e1d:26.04`, always `docker
  run --init`); no container of ours. This workstation: no container or process of the planning's; the snapshot
  refs `refs/tmp/f1-s1-freeze` and `refs/tmp/e2-s4-frz4` kept (the parked freeze).

## 2. Owner steps

1. **Review and push `main`:** `git -C /home/mborland/Documents/cerastes/cerastes push origin main` (the two
   documentation commits of the other session and the planning commit). Nothing new in the EDG fork.
2. **Start M4.5f2, session 1** (the plan's §0):
   `git -C /home/mborland/Documents/cerastes/cerastes worktree add .claude/worktrees/m4.5f2 -b m4.5f2 main`, then
   `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f2 && claude --agent orchestrator --model opus --effort xhigh`,
   first message `M4.5f2, session 1, from Step 0 (.claude/plans/m4-5f2-recursive-predicates.md)`.
3. **Old worktrees and refs, when you wish.** `.claude/worktrees/m4.5f1` (about 6 GB with its build) and its branch
   are done: `git worktree remove --force .claude/worktrees/m4.5f1` and `git branch -d m4.5f1` from the main
   checkout. Older leftovers: the worktrees `.claude/worktrees/m4.5e1e2b` (thousands of uncommitted paths: look
   first) and `.claude/worktrees/m4.5e1e2c-e`, the branches `m4.5e1e2-arrays-of-structures` and
   `m4.5e1e2b-arrays-of-structures`, about 950 snapshot refs under `refs/tmp/` (older sessions'); read
   `internal/pending/m4.5e2/s1/cleanup.sh` or `replan-2/cleanup.sh` before running either. **Never delete
   `refs/tmp/e2-s4-frz4` or `refs/tmp/f1-s1-freeze`** (the parked freeze). Leave any worktree you did not make alone
   (`claude/…` worktrees exist that no session here made).

## 3. The next session's first steps

- An execution session: the plan, all of it; this file; then the plan's start-up list (about 95 KB: `code.md`
  section 2 and `loops.md`'s "Decisions for the plan" under `internal/pending/m4.5f2/planning/`, and the items of
  records 0069, 0062, 0038 and 0047 the plan names). Step 0 bootstraps the worktree, takes the baseline and runs
  P88 and S57; record 0070 is filed from the plan's §2 once both tables are in.
- **What the planning learned that the session should use:** (a) the agents finish fast; audits and their re-reads
  are the critical path, and a gate on the front end's IL or on the lint's text needs its rule stated as positive
  identification from the first round (M4.5f1's lesson; the plan briefs every rule so); (b) the saved surveys are
  earlier than the plan: each file's header lists where the plan decided otherwise (`pins.md` above all: one more
  pin is lifted than it says, and no lifted pin is re-expected in place); (c) the machine: at most 12 concurrent
  verifier runs across all agents (§4), each agent's share is in the plan's §0; (d) a predicate's body, a `fold`'s
  rows and a getter's definition check are driven today by the parameter's TYPE, not by the body
  (`code.md`, trap 1): Part A's plumbing step changes that before anything is accepted; (e) inside a getter's body
  the guard of an application must be the body's guard: today's guard is false there and the Viper function would
  silently be 0 (trap 3).

## 4. Rules for every session

- **The rules live in three places:** `CLAUDE.md` (invariants, commands, conventions), `plan.md`'s "Session protocol"
  (planning, running and cleanup rules; the consumer rule in M4), `.claude/agents/orchestrator.md` (the execution
  session's standing rules: reading, questions, audits, commits, stopping, cleanup, document budgets).
- **Machine limits (owner, 2026-12-06, after the workstation was OOM-killed: an audit's ~50 parallel `cerastes verify`
  runs beside `viper_mutate.py --jobs 12` started 47 JVMs and 784 z3 on 29 GiB):** at most **12 concurrent verifier
  runs across all agents together** (a `cerastes verify`, a Silicon JVM, a `run_tests.py` or `viper_mutate.py` worker
  each count); batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`, never a bare `&` loop; no audit probe
  batch beside a `run_tests.py` or `viper_mutate.py` run; the orchestrator gives each agent its share in every briefing
  and watches `pgrep -c java` and free memory. If the desktop dies, resume the orchestrator with `--resume` from its
  worktree (the memory note `workstation-oom-verifier-concurrency`).
- **Pre-approved** (owner): a session may retire or re-expect exactly the rejection pins its plan lists (its "Flips"),
  and no others; a pin whose construct stays rejected keeps its `expect:` line, and only its message and `Pins:`
  comment name the new session. A new test's `expect:` line may be corrected after its first run, each listed in the
  status entry (question 160).
- **The ensemble:** the orchestrator (Opus at `xhigh`), the soundness-auditor (Fable at `xhigh`, a fresh instance per
  round), Sonnet agents with disjoint files (edg-backend: `src/backend`, `src/driver`, build; il-analyst: `src/vir`,
  `src/viper`, probes, spikes, one holder of `lower.cpp` at a time; test-mutator: `tests/`, the doc examples, the
  harness and the lint). Only the orchestrator calls the advisor. Every agent writes its reports to
  `build/<session>/<role>-report-<n>.md` too.
- **Questions:** the advisor first; a question that blocks a commit or a part goes to the owner the moment it blocks
  (the question dialog, a push notification first when the owner may be away); the rest at the close, each in full:
  whether it is fail closed or unsound first, the facts, every option with its consequence, a recommended default.
  Settled questions are appended to `internal/questions.md`.
- **Tests:** on this workstation or the box, whichever is faster; the plan lists every run; `check.sh` once, after the
  last code change, with the default `TMPDIR`; if its only failures are new timeouts and the fix only adjusts those
  tests' limits, run just those tests and be done, never a second full check (owner, 2026-12-04); before it, choose
  the fastest way to run the whole suite (the box at 24 jobs, about 2 hours with the long tier; this workstation's default 8 jobs takes
  about 5 hours) and clean up wherever it ran (the recipe: the memory note `fastest-full-check`; the box's lane
  `~/cerastes-e1e2/base` is at `35aeaa50`, so the next bundle is `git bundle create <b> 35aeaa50..<branch>`).
- **Worktrees and builds:** each execution session works in its own worktree (`.claude/worktrees/<session>`,
  submodules cloned with `--reference` to the main checkout's stores, then `silver` inside Silicon, then
  `scripts/bootstrap.sh`), never builds in the main checkout, and serializes builds with `flock
  build/<session>/build.lock cmake --build build/cmake`. An audit worktree nested in it (`.claude/worktrees/<session>/
  .claude/worktrees/<session>-a1`, hidden by `.git/info/exclude`) bootstraps in about 2.5 minutes and rebuilds a
  snapshot in under a minute. Operational know-how: `internal/notes/process.md`.
- **Containers** are started with `docker run --init`, named for what they are, and removed at the close unless this
  file names them for the next session.
- **Commits:** local, without asking; no Claude attribution trailer or session line (`CLAUDE.md`); the owner pushes;
  a retired test is deleted in the working tree and its deletion staged only in the commit that lands its feature;
  other sessions may commit to `main`: stage by path after a fresh `git status`.
- **The close:** the cleanup on every machine and the document budgets (`.claude/agents/orchestrator.md`, "Closing the
  session"); this file rewritten within 250 lines.

## 5. Known gaps carried

Moved to `internal/notes/m8.md` ("Known gaps carried", and the blocks added by M4.5f1 and by the planning of
M4.5f2); the lint's open list is `internal/notes/s9.md`; M4.5f4's and M4.5f3's notes are `internal/notes/m4.5f.md`.

## 6. Process notes

Moved to `internal/notes/process.md`; the rules that every session needs are in §4.

## 7. Acceptance

Each session's acceptance commands are in its plan (`.claude/plans/`; M4.5f2's §10); the results of finished
sessions are in `internal/status.md` (the latest entry) and the commits it names.

## 8. Questions for the owner

None is open. Questions 549 to 554 were answered at the planning (`internal/questions.md`, the last block, which
also lists what the planner settled with the advisor, for review). One thing to know rather than decide: the plan
has **four** sessions where question 553's answer said three (the owner approved the plan with that stated first).
