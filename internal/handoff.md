# Handoff after M4.5f1 session 2 (2026-12-06) — M4.5f1 is DONE; the next session is the planning of M4.5f2

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**The next session is the planning of M4.5f2 (Recursive predicates)**, a planning session (`plan.md`, "Session
protocol"): row 1 of `plan.md`'s "The order of what is left". It reads `internal/notes/m4.5f.md` (M4.5f2's block,
including what M4.5f1 sent it) and record 0069. S11 (a short row) may run any time before M4.8.

## 1. State

- **Git.** `main` is at `f7e23c7d` (M4.5f1 session 1's close-out; the owner moved it there). The branch **`m4.5f1`**
  (local, NOT PUSHED) adds session 2's commits on it: `302540e9` (Commit 2: Part B), `35aeaa50` (Commit 3: the port and
  the pages), and the close-out commit (documents only). The worktree `.claude/worktrees/m4.5f1` is no longer needed
  by any session (see §2).
- **M4.5f1 is done in 2 sessions** (planned 2, likely 3). Record 0069 (Predicates) is **accepted**: a read predicate
  is exactly `cerastes_owns_block(p)` over its one pointer parameter; instances in a bodied function's contracts,
  `fold`/`unfold`, the leak row through an instance (session 1); getters (`pg_` functions), the direct form
  `cerastes_unfolding(P(a), E)`, `cerastes_old_value`, `<cerastes.h>`'s two macros (session 2); VeriFast's `cell.c`
  ported (`tests/memory/verifast/cell.c`, seven twins); the pages (`annotations.adoc` "Predicates, pure functions, fold
  and unfold", `error-messages.adoc`, `memory.adoc` "An allocation as one unit: predicates", `verifying.adoc`,
  `ordinary-compilers.adoc`). Record 0069's "Not built" list and its two "As built" sections say what is refused and
  where it goes (M4.5f2 or M8); `internal/notes/m4.5f.md` has M4.5f2's inheritance.
- **The full check is green** on `35aeaa50` (the box, long tier, 2026-12-06 06:37Z to 08:34Z): tests 20,464 passed,
  0 failed, 12 skipped; `lint_viper` 8,512 files clean; the VIR self-test 4,197 + 827 cases, 0 problems. The
  close-out commit after it changes documents only.
- **C1's EDG facts** (the macro argument's two copies share a position; `-D` tokens share one; a C++ `const` operand's
  `typeof` survives only in the cast's pointee) are in `internal/il-inventory.md`, after P87 (e).
- **No wrong program that verifies is known.** The audits found none (B, BL, C and three re-reads of C1); the listed
  false alarms are in record 0069's As built sections.
- **The row freeze of record 0067 is still PARKED**, not in effect; session 2 did not try it again. Its work is
  `refs/tmp/f1-s1-freeze` (`e532fcda`, re-applied onto the lint, never checked out) and `refs/tmp/e2-s4-frz4`; the
  lint's open list (`internal/notes/s9.md`) gained audit BL's routes shared with the `pf_` shape.
- **The accepted Silicon warning (record 0062 item 11) is NOT accepted for getters**: audit B traced its argument and
  it extends to M4.5f1's shape, but no consumer needed it; M4.5f2 widens both readers after tracing the
  recursive-unfolding arm (`internal/notes/m4.5f.md`).
- **EDG** pins `f0ed5525af` of `cerastes-verifier/edg-compiler`, unchanged (upstream main is ahead; `plan.md`'s row
  M5b moves the pin). **vlibc** `6e41fbe`, **vlibm** `1e6982e`.
- **Machines.** Both cleaned at the close (status entry). The box `matt@clang4.cpp.al`: the lane
  `~/cerastes-e1e2/base` at `35aeaa50` (built; the next full check bundles `35aeaa50..<branch>`; image
  `cerastes-e1d:26.04`, always `docker run --init`); no container of ours. This workstation: no container of ours;
  the snapshot refs `refs/tmp/f1-s1-freeze` and `refs/tmp/e2-s4-frz4` kept (the parked freeze).

## 2. Owner steps

1. **Review session 2's commits and push:** `git -C /home/mborland/Documents/cerastes/cerastes merge --ff-only m4.5f1`
   (main is `f7e23c7d`, the branch's base), then `git -C /home/mborland/Documents/cerastes/cerastes push origin main`.
   Nothing new in the EDG fork.
2. **Start the planning session of M4.5f2** (`plan.md`, "Session protocol": planning).
3. **The worktree `.claude/worktrees/m4.5f1`** (about 6 GB with its build and submodules) is no longer needed once step 1 is done:
   remove it when you wish (`git worktree remove --force .claude/worktrees/m4.5f1` from the main checkout; its
   `build/m4.5f1/` holds the two sessions' reports, which nothing later needs). Older leftovers: the worktrees `.claude/worktrees/m4.5e1e2b` (thousands of uncommitted paths: look first) and
   `.claude/worktrees/m4.5e1e2c-e`, the branches `m4.5e1e2-arrays-of-structures` and `m4.5e1e2b-arrays-of-structures`,
   about 950 snapshot refs under `refs/tmp/` (older sessions'); read `internal/pending/m4.5e2/s1/cleanup.sh` or
   `replan-2/cleanup.sh` before running either. **Never delete `refs/tmp/e2-s4-frz4` or `refs/tmp/f1-s1-freeze`** (the
   parked freeze). Leave any worktree you did not make alone (two `claude/…` worktrees exist that no session here made).

## 3. The next session's first steps

- A planning session: `plan.md`'s "Session protocol" (planning), the consumer rule, the document budgets. Read
  `internal/notes/m4.5f.md` (M4.5f2's block), record 0069 (all, the two As built sections above all), record 0062
  items 8 and 11, and the status entries of M4.5f1's two sessions.
- **What M4.5f1 learned that M4.5f2's plan should use:** (a) the agents finish fast; audits and their re-reads are the
  critical path (session 2: one getter-gate rule, C1, took five rounds, each a narrower silent acceptance, never a
  wrong verdict: a gate on the front end's IL needs its rule stated as positive identification from the first round);
  (b) every captured text of a lint rule is looked up, never trusted (session 1's A12; session 2's BL found the shared
  `pf_` gaps still open: `internal/notes/s9.md`); (c) the machine: at most 12 concurrent verifier runs across all
  agents (§4), and the plan should give each agent's share; (d) a getter's guard sees only instances written before the
  application in clause order (Viper's inhale order): list getters will meet it.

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
- **Commits:** local, without asking; no Claude attribution trailer (`CLAUDE.md`); the owner pushes; a retired test is
  deleted in the working tree and its deletion staged only in the commit that lands its feature.
- **The close:** the cleanup on every machine and the document budgets (`.claude/agents/orchestrator.md`, "Closing the
  session"); this file rewritten within 250 lines.

## 5. Known gaps carried

Moved to `internal/notes/m8.md` ("Known gaps carried"); the lint's open list is `internal/notes/s9.md`; M4.5f2's
inheritance is `internal/notes/m4.5f.md`.

## 6. Process notes

Moved to `internal/notes/process.md`; the rules that every session needs are in §4.

## 7. Acceptance

Each session's acceptance commands are in its plan (`.claude/plans/`); the results of finished sessions are in
`internal/status.md` (the latest entry) and the commits it names.

## 8. Questions for the owner

**549. A `typeof` hidden by command-line macros inside a contract (C1's listed limit). Neither unsound nor fail
closed; no wrong verdict; no session blocked by it.**
- *Context.* `cerastes_old_value(e)` expands to `*(__typeof__(e) *)cerastes_old_value_((e))`. The `__typeof__(e)` keeps a
  copy of `e` hanging off a type, and cerastes's rule that a specification function may not be used in ordinary code
  (`spec_call_in_code`, decision 0008) would report that copy. Record 0069 item 11 therefore excuses it, and only it:
  the `typeof` that is the pointee of the contract's own cast, whose expression has the source position of the macro's
  argument (the macro writes `e` twice from the same tokens).
- *The fact.* Audit B and three re-reads narrowed that rule four times; each found a way a `typeof` written outside a
  contract was silently accepted, never a wrong verdict (the copy is never evaluated, and the encoder never reads it).
  One route is left: a hand-written `*(__typeof__(X) *)cerastes_old_value_((Y))` inside one contract, with `X` and `Y`
  given on the command line (`-DX=twice(1) -DY=cell_value(c)`), verifies in both modes, because every token of a `-D`
  macro has the same position. The `twice(1)` that is not reported stands inside the contract's own cast, where a call
  of a `pure` function is allowed anyway; the same route through a declaration is refused.
- *Options.* (1) **Keep it as a listed limit, home M8** (record 0069 item 11 and `internal/notes/m8.md` say so; no test,
  since the harness passes no `-D`): nothing to do now. (2) Close it now: compare the two copies structurally as well
  as by position (the edg-backend, about an hour with an audit), or refuse a hand-written `cerastes_old_value_` in a
  contract outright (a narrowing; a new refusal and its pin). (3) Give the harness a `-D` option first, so that the
  limit gets a pinned test.
- *Recommended default:* (1). It needs the internal function written by hand and `-D` macros, and the unreported call
  is one a contract may make anyway.

**For review only** (no decision waiting): what session 2 settled with the advisor and by the rules is in
`internal/questions.md` (the last block).

- **The session clock after the OOM.** The workstation was down from 23:20Z to 04:47Z; the session counted its ~10-hour
  limit in working time (1 h 44 min before the outage), so it ran to the row's close instead of stopping at 07:30Z.
  Its context was not compacted. If you want outages to count, the next orchestrator should be told.
- **C1 took five audit rounds.** The `typeof` copy that `cerastes_old_value` makes is excused from
  `spec_call_in_code` only when it is the contract's own cast's `typeof` at the argument's position (record 0069 item
  11). Each round found a narrower way a `typeof` written outside a contract was silently accepted (never a wrong
  verdict: the operand is never evaluated, and the encoder never reads it); the last change was a narrowing, proved by
  the probes and the must-verify files rather than a fifth re-read; one route is a listed limit (a hand-written
  expansion inside one contract with `-D` macros).
- **The framing rows at calls and returns stay** though redundant by construction (record 0069 item 8 writes them; the
  mutation check's survivors are explained); their being unconditional is a listed false alarm (a guarded getter call
  in an `ensures`).
