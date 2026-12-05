# Handoff after M4.5f1 session 1 (2026-12-05) — the next session is M4.5f1, session 2 (execution)

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**The next session is M4.5f1 Predicates, session 2**, run by the orchestrator from the approved plan
`.claude/plans/m4-5f1-predicates.md` (§5 is session 2: Part B getters, the direct form and `cerastes_old_value`;
Part C the `cell.c` port and the pages; the row's close). The status entry "M4.5f1, session 1" says what session 1 did.

## 1. State

- **Git.** `main` is the planning's `3a693769`, pushed (on GitHub). The branch **`m4.5f1`** (local, NOT PUSHED) holds session 1's commits on
  it: `004a95e4` (Commit 0), `3b0482f2` (R), `66370e11` (L1), `9b1477e1` (1a), `fb95bd4f` (1), and the close-out
  commit (documents only). The worktree `.claude/worktrees/m4.5f1` stays for session 2, with its build.
- **M4.5f1 is half done: 1 of 2 sessions used (likely 3).** Record 0069 (Predicates) is filed and wins over the plan;
  its "As built (session 1)" section says what Part A became. Built: a read predicate as a resource (items 1 to 7),
  the lint's rules for it (item 12), the lint's token-level check (record 0067 item 17). Not built yet: items 8 to 11
  (getters `pg_`, the direct form `cerastes_unfolding`, `cerastes_old_value`, `<cerastes.h>`'s two macros: Part B),
  `tests/memory/verifast/cell.c` and the pages (Part C). Record 0069 is accepted at the row's close.
- **The full check** ran green on `fb95bd4f` (the box, 24 jobs, long tier included, 1 h 43 min: 20,182 tests passed, 0
  failed, 12 skipped); no code changed after it.
- **The row freeze of record 0067 is still PARKED, not in effect.** Session 1 re-applied it onto the lint and
  classified the functions added since, but could not audit it before the full check: its work is the ref
  **`refs/tmp/f1-s1-freeze`** (`e532fcda`; it predates the lint's round-3 fix of Commit 1, so its freeze diff is
  re-applied, never checked out). The older ref `refs/tmp/e2-s4-frz4` stays too. The lint is a full gate.
  `internal/notes/s9.md` (the block of session 1) has the freeze's state and the lint's open list.
- **No wrong program that verifies is known.** One false alarm the owner wants fixed before M4.8 is the row S11 of
  `plan.md`. Part A's own listed limits (fail closed) are in record 0069's As built.
- **One should-fix item of the audits was not taken** (re-read Ar, item 5; fail closed): the tests pin the encoder's
  refusals of instance-holding calls in other positions by tag and line only, and `check.cpp` refuses the same forms
  with the same tag, so a revert of the encoder's refusal would still pass the tests (the program stays refused). Not
  taken because a message-level pin needs a new harness feature; `internal/notes/m4.5f1.md` has it.
- **EDG** pins `f0ed5525af` of `cerastes-verifier/edg-compiler`, unchanged (upstream main is 20+ commits ahead at
  `b91d99aae9`; `plan.md`'s row M5b moves the pin with the box suites). **vlibc** `6e41fbe`, **vlibm** `1e6982e`.
- **Machines.** This workstation: the worktree `.claude/worktrees/m4.5f1` with its build (session 2's), and
  `build/m4.5f1/s1/` (14 MB, kept: the agents' and the auditor's reports, the state log, and the probe evidence `p87/` and
  `s56/` that `internal/il-inventory.md` cites; session 2's edg-backend reads `p87/c1.c` and `c2.c` for C1). The baseline `build/m4.5f1/s1/base/` (with
  the frozen `cerastes-fe` that P87's section names) was deleted: rebuild it from `3a693769` if a probe needs it. No container
  of this session's. The box `matt@clang4.cpp.al`: the lane `~/cerastes-e1e2/base` at `fb95bd4f` (built; the next full
  check's lane); no container, no bundle.

## 2. Owner steps

1. **Push the branch `m4.5f1`** when you want it on GitHub (`main` is already there):
   `git -C /home/mborland/Documents/cerastes/cerastes push origin m4.5f1`; nothing new in the EDG fork.
2. **Start M4.5f1, session 2:**
   `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f1 && claude --agent orchestrator --model opus --effort xhigh`,
   first message `M4.5f1, session 2, from Part B (.claude/plans/m4-5f1-predicates.md)`.
3. **Older leftovers on this workstation, when you wish** (not needed by any session): the worktrees
   `.claude/worktrees/m4.5e1e2b` (thousands of uncommitted paths: look before removing) and
   `.claude/worktrees/m4.5e1e2c-e`, the branches `m4.5e1e2-arrays-of-structures` and
   `m4.5e1e2b-arrays-of-structures`, and about 950 snapshot refs under `refs/tmp/` (older sessions'). The scripts
   `internal/pending/m4.5e2/s1/cleanup.sh` and `internal/pending/m4.5e2/replan-2/cleanup.sh` predate today's state:
   read one before running it. **Never delete `refs/tmp/e2-s4-frz4` or `refs/tmp/f1-s1-freeze`** (the parked freeze).
   Leave `.claude/worktrees/m4.5f1` alone (session 2's) and any worktree you did not make.

## 3. Session 2's first steps

- Read: the plan (§5 and the rules of §6 to §9), this file, record 0069 (all), record 0062 items 6 to 8 and 11, and
  `internal/notes/m4.5f1.md` (what session 1 left: C1, the getter warning, P87 (e)'s reader rule, the texts ahead of
  code). Nothing else unless a step cites it.
- Step 0 of session 2: the session directory `build/m4.5f1/s2`; a new baseline at `fb95bd4f`'s successor (the
  close-out commit; documents only) into `build/m4.5f1/s2/base` (`scripts/regen_vpr.py`, the VIR self-test,
  `scripts/rejections.py`); the worktree is bootstrapped (run `scripts/bootstrap.sh` once: it rebuilds what changed).
- **What session 1 learned that session 2 should use:** (a) the lint's item-12 rules for `pg_` getters (record 0069
  item 12) are G rules, and audit A12's lesson applies: every text a rule captures (a name, a number) is looked up,
  never trusted; give the lint's new rules an audit of their own (session 1's A12 was outside the plan's list and
  found two blocking routes); (b) the token check refuses non-canonical integers and a `let` outside a body, so Part
  B's `unfolding` must be added to `scripts/viper_tokens/allowed.txt` with its test; (c) the agents finish fast: the
  plan's hours were generous; audits are the critical path; (d) audit worktrees at `.claude/worktrees/m4.5f1/.claude/
  worktrees/m4.5f1-a1` (nested; `.git/info/exclude` hides it) were used for exact-tree proofs: building a snapshot
  there takes about a minute.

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
  the fastest way to run the whole suite (the box at 24 jobs, any hour, about 1 h 40 min; this workstation's default
  8 jobs takes about 5 hours) and clean up wherever it ran (the recipe: the memory note `fastest-full-check`; the
  box's lane `~/cerastes-e1e2/base` is at `fb95bd4f`, so the next bundle is `git bundle create <b> fb95bd4f..m4.5f1`).
- **Worktrees and builds:** each session works in its own worktree (`.claude/worktrees/<session>`, submodules cloned
  with `--reference` to the main checkout's stores, then `silver` inside Silicon, then `scripts/bootstrap.sh`), never
  builds in the main checkout, and serializes builds with `flock build/<session>/build.lock cmake --build build/cmake`
  (`lockf` does not exist on this workstation). Operational know-how: `internal/notes/process.md`.
- **Containers** are started with `docker run --init`, named for what they are, and removed at the close unless this
  file names them for the next session.
- **Commits:** local, without asking; no Claude attribution trailer (`CLAUDE.md`); the owner pushes; a retired test is
  deleted in the working tree and its deletion staged only in the commit that lands its feature.
- **The close:** the cleanup on every machine and the document budgets (`.claude/agents/orchestrator.md`, "Closing the
  session"); this file rewritten within 250 lines.

## 5. Known gaps carried

Moved to `internal/notes/m8.md` ("Known gaps carried"); the lint's open list is `internal/notes/s9.md`.

## 6. Process notes

Moved to `internal/notes/process.md`; the rules that every session needs are in §4.

## 7. Acceptance

Each session's acceptance commands are in its plan (`.claude/plans/`); the results of finished sessions are in
`internal/status.md` (the latest entry) and the commits it names. M4.5f1's are its plan's §9.

## 8. Questions for the owner

**None is open.** Session 1 asked the owner nothing; what it settled with the advisor and by the plan's rules is in
`internal/questions.md` (the last block), for your review.

**For review only (no decision waiting):**
- **The lint's item-12 audit.** The plan gave the lint's new predicate rules no audit of their own; session 1 added
  one (A12), and it and its re-read found hand-written Viper that passed the new rules and verified a false fact or a
  leak (none of it a shape the encoder writes, so no C program was ever affected). The fix was by class, and on the
  advisor's advice a third round ran under a stop rule: a route blocks only if it goes through the predicate lines and
  older shapes do not share it. Round 3 was clean under that rule; what older shapes share (a statement after the
  final leak rows passes the lint) is on the lint's open list in `internal/notes/s9.md`.
- **The freeze stays parked** for the third time; the token-level check it waited for is committed. Whether session 2
  tries once more (the plan allows it) is the orchestrator's call by the time left; it is not on M4.5f1's critical path.
