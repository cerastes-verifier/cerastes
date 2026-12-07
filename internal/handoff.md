# Handoff after M4.5f4 session 1 (2026-12-07) — the next session is M4.5f4, session 2 (Parts B and C)

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**M4.5f4 (Recursive owning fields), session 1 of 3 is done, as planned.** The plan is
`.claude/plans/m4-5f4-recursive-owning-fields.md` (approved 2026-12-07). Record **0071** (Recursive owning fields) is
filed and amended by this session's audits. `struct node { CERASTES_OWNING struct node *next; int value; };` is now
accepted: the rest of the list is one instance of a predicate cerastes writes itself (`PL_<tag>__<id>`), handed
over at calls and returns with explicit rows, folded on demand one node deep. Silicon runs with `--exhaleMode=2` on
every Viper file that declares a predicate (Part T: record 0070's two-chunk limit is gone). Session 2 builds the
inserted `unfold` and the written `fold`/`unfold` (Part B), then loops over lists and their measure (Part C).

## 1. State

- **Git.** Branch `m4.5f4` (worktree `.claude/worktrees/m4.5f4`), commits on `main`'s `66e2201a`, **not pushed,
  not merged**: `61b20ca2` Step 0 (record 0071 filed, P89's chapter in `internal/il-inventory.md`), `c4c71f7e`
  Commit T (the exhale mode), `5a779e7e` Commit 1a (loud plumbing), `4840f3e8` Commit 1 (Part A), and the close-out
  commit after it (documents only). `main` is unchanged by this session.
- **Built.** Part T (record 0071 item 13) and Part A (items 1 to 5, 7, 8 with question 563's null instance, 12):
  the list node, the list predicate, the list instance beside a parameter's or the result's `cerastes_owns_block`
  site and its written form over a parameter, the rows at a call and a return (separation rows first, then the fold
  on demand, held, liveness, pair), the value rule's second disjunct, the leak rows with the null exemption and the
  leaf's snapshot; the lint's rules for these shapes (item 14). Not yet: the inserted `unfold` and the written
  spelling (items 6, 9: Part B), loops and the measure (items 8 at a loop, 10, 11: Part C). Any predicate loop in a
  program that declares a list predicate is refused, naming Part C.
- **The full check: GREEN** on the box at `4840f3e8` (long tier, 48 jobs): 21,416 tests passed, 0 failed, 12
  skipped (the VeriFast originals and 11 macOS-only tests); the VIR self-test 4,245 passed; the Viper lint 8,990 files
  clean; the rest of `check.sh` clean.
- **No wrong program that verifies is known.** Seven audit rounds (T, A1, A, AL and the re-reads A-2 to A-4; reports
  in `internal/pending/m4.5f4/s1/audits/`): two blocking findings, both lint admissions of hand-edited Viper (Audit
  AL B1, B2), fixed and closed by re-read A-2. The lint's two older admissions are S9's (`internal/notes/s9.md`).
- **EDG** pins `f0ed5525af`, unchanged. **vlibc** `1636715`, **vlibm** `1e6982e`, unchanged.
- **Machines.** The box `matt@clang4.cpp.al`: the lane `~/cerastes-e1e2/base` is detached at `4840f3e8` (fetched
  from a bundle; the next bundle is `git bundle create <b> 4840f3e8..m4.5f4`; its 6.3 GB build is replaced by the
  next clean build); no container or process of ours.
  This workstation: the worktree `.claude/worktrees/m4.5f4` (kept for sessions 2 and 3) with its build and
  `build/m4.5f4/s1/` (kept: every agent's report and state file, the briefings, `s58/` with its fixtures and
  generators, `p89/`, the parked Part B lint rule in `lint-owner/`, the Part B and C test drafts in
  `test-mutator/drafts/partB` and `partC`, the mutation evidence in `test-mutator/`); the worktree
  `.claude/worktrees/m4.5f2` (kept until S9, see §2); the refs `refs/tmp/e2-s4-frz4` and `refs/tmp/f1-s1-freeze`
  (the parked freeze, **never to be deleted**).

## 2. Owner steps

1. **Push, if you want a copy off this machine** (nothing requires it before session 2):
   `git -C /home/mborland/Documents/cerastes/cerastes push origin m4.5f4`. The branch is merged into `main` at the
   row's close (session 3). `main` still holds the planning's two commits if they are not yet pushed.
2. **Start M4.5f4, session 2:** `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f4 && claude
   --agent orchestrator --model opus --effort xhigh` with the first message
   `M4.5f4, session 2, from Part B (.claude/plans/m4-5f4-recursive-owning-fields.md)`.
3. **Review what this session settled without you:** `internal/questions.md`, the block "M4.5f4 session 1" (your
   answers 562 and 563; the points settled with the advisor; the orchestrator's decisions, among them deviation D8
   and the first-run corrections of new tests).
4. **Keep the worktree `.claude/worktrees/m4.5f2`** until the lint's freeze (S9): its `build/m4.5f2/s2/` holds the
   audit reports record 0070 cites and the lint's mutant corpora.

5. **The side branch `wsl`** (record 0072, Windows through WSL 2; PR #43; its status entry is the newest in
   `internal/status.md`). Push it: `windows-wsl2` is now at `every`, so the PR's next run includes
   `check (windows-wsl2)`, the job's first run. Merge once it and the other jobs are green.

## 3. The next session's first steps

- **The plan's §4** (Session 2: Part B, Part C), with a new baseline at session 1's tip (`regen_vpr.py`, the VIR
  self-test, `rejections.py`, as Step 0 did) and the advisor's checkpoints before Commits 2 and 3. Read the plan,
  this file and record 0071 (it wins over the plan: its items 1, 4, 7, 8, 12, "Not built", "Listed limits" and
  "Inside the row" were amended in this session).
- **Carried into session 2** (each fail closed; homes in the record or the notes):
  - Part B: the lint's guarded-`unfold` rule is parked, written and tested, in
    `build/m4.5f4/s1/lint-owner/lint_viper.with_unfold.py` and `test_lint_viper.with_unfold.py`; the bare `fold` and
    `unfold` of a `PL_` name are refused by the lint until Commit 2 names their spellings (Audit AL SF2); the test
    drafts for a written fold over a NULL `next` are in `build/m4.5f4/s1/test-mutator/drafts/partB`; the encoder's
    `predicate_loop_ok` branch for an inserted statement gets its pin from Part B's first loop test; one message
    reads badly ("folding one node back needs this function `s->head->next` to have a value", re-read A-2 N3).
  - Part C: the lint refuses the encoder's own output for a `return` inside an ordinary loop of a function whose
    `ensures` hands back a list (re-read A-2 S3: `lint_loop_row_presence` reads the return's fold on demand as a
    predicate loop's; no such test exists yet); `invariant_holds_instance` (encode.cpp) must learn the converted
    spelling `v == NULL || cerastes_owns_block(v)`; item 11's test over a site on `int *p` is owed (drafts in
    `build/m4.5f4/s1/test-mutator/drafts/partC`); the refusal of a predicate loop in a program with a list predicate
    (check.cpp, `unsupported_expression`, naming Part C) is lifted there; no C test pins that refusal today (re-read
    A-2 S4: only the self-test case `listpl_predicate_loop_names_part_c` holds its text; not pinned before its part).
  - Test strength: no test feeds the driver's and the harness's exhale-mode key the same texts (Audit T N3); the
    mutation tools' runs were not in S58 (e)(ii) (Audit T N6); 20 groups of new rows rest on the test-mutator's
    arguments rather than a killing test (`internal/pending/m4.5f4/s1/README.md`, "Mutation evidence"); the kill of
    the two-site leak twins was not measured.
- **What this session learned that the next should use:** (a) an agent's second hand-back can be refused: read its
  report from `build/m4.5f4/s1/<role>-report-<n>.md`; (b) give each fix round to a fresh agent started from the
  state file: the first agents spent 300 to 470 thousand tokens; (c) cut every audit snapshot through a temporary
  index (`GIT_INDEX_FILE=… git read-tree HEAD; git add <paths>; git write-tree; git commit-tree`) and freeze the
  binaries beside it, so later edits never reach the audit; build a commit the same way when the worktree already
  holds the next step's edits; (d) the harness prints only a failing test's EXTRA errors, never the matched ones:
  read a first run's failures as additions; (e) an auditor ran `cerastes-vir-selftest --help` again: name it in
  every audit briefing; (f) the owner's machine rule forbids an audit probe batch beside a `run_tests.py` or
  `viper_mutate.py` run: tell the auditor to probe one run at a time while a lane is active; (g) a guard that only
  avoids a duplicate fold (`perm(P(null)) < write`) made one null instance serve two hand-overs: prefer the simpler
  emitted form when Viper tolerates the duplicate.

## 4. Rules for every session

- **The rules live in three places:** `CLAUDE.md` (invariants, commands, conventions), `plan.md`'s "Session protocol"
  (planning, running and cleanup rules; the consumer rule in M4), `.claude/agents/orchestrator.md` (the execution
  session's standing rules: reading, questions, audits, commits, stopping, cleanup, document budgets).
- **Machine limits (owner, 2026-12-06, after the workstation was OOM-killed):** at most **12 concurrent verifier
  runs across all agents together** (a `cerastes verify`, a Silicon JVM, a `run_tests.py` or `viper_mutate.py` worker
  each count); batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`, never a bare `&` loop; no audit probe
  batch beside a `run_tests.py` or `viper_mutate.py` run; the orchestrator gives each agent its share in every
  briefing and watches `pgrep -c java` and free memory. If the desktop dies, resume the orchestrator with `--resume`
  from its worktree.
- **Pre-approved** (owner): a session may retire or re-expect exactly the rejection pins its plan lists (its "Flips"),
  and no others; a pin whose construct stays rejected keeps its `expect:` line, and only its message and `Pins:`
  comment name the new session. A new test's `expect:` line may be corrected after its first run, each listed in the
  status entry (question 160).
- **The ensemble:** the orchestrator (Opus at `xhigh`), the soundness-auditor (Fable at `xhigh`, a fresh instance per
  round), Sonnet agents with disjoint files (edg-backend: `src/backend`, `src/driver`, build, `internal/encoding.md`,
  `internal/il-inventory.md`; il-analyst: `src/vir`, `src/viper`, probes, spikes, one holder of `lower.cpp` at a time;
  test-mutator: `tests/`, the doc examples, the harness; the lint-owner, a test-mutator instance: the lint). Only
  the orchestrator calls the advisor. Every agent writes its reports to `build/<session>/<role>-report-<n>.md` too.
- **Questions:** the advisor first; a question that blocks a commit or a part goes to the owner the moment it blocks
  (the question dialog, a push notification first when the owner may be away); the rest at the close, each in full:
  whether it is fail closed or unsound first, the facts, every option with its consequence, a recommended default.
  Settled questions are appended to `internal/questions.md`.
- **Tests:** on this workstation or the box, whichever is faster; the plan lists every run; `check.sh` once, after the
  last code change, with the default `TMPDIR`; if its only failures are new timeouts and the fix only adjusts those
  tests' limits, run just those tests and be done, never a second full check (owner, 2026-12-04); the box has no job
  cap from 21:00 to 05:00 UTC (24 jobs outside it); the recipe: the memory note `fastest-full-check` and
  `internal/notes/process.md` §6 (a bundle into the lane, `docker run -d --init`, `scripts/bootstrap.sh
  --build-only`, then `CERASTES_LONG=1 scripts/check.sh` with `CERASTES_JOBS=48`); clean up wherever it ran.
- **Worktrees and builds:** each execution session works in its row's worktree (`.claude/worktrees/<row>`, submodules
  cloned with `--reference` to the main checkout's stores, then `silver` inside Silicon, then `scripts/bootstrap.sh`),
  never builds in the main checkout, and serializes builds with `flock build/<row>/build.lock cmake --build
  build/cmake`. Operational know-how: `internal/notes/process.md`.
- **Containers** are started with `docker run --init`, named for what they are, and removed at the close unless this
  file names them for the next session.
- **Commits:** local, without asking; no Claude attribution trailer or session line (`CLAUDE.md`); the owner pushes;
  a retired test is deleted in the working tree and its deletion staged only in the commit that lands its feature.
- **The close:** the cleanup on every machine and the document budgets (`.claude/agents/orchestrator.md`, "Closing the
  session"); this file rewritten within 250 lines.

## 5. Known gaps carried

`internal/notes/m8.md` (M4.5f4's M8 homes, among them a marked owning member to a list holder and its
declaration-order limit), `internal/notes/m4.8.md` (merging a written clause with a list holder's closure: D8 and
Audit A SF3), `internal/notes/m4.5f.md` (M4.5f5: trees, mutual ownership, payloads; M4.5f3), `internal/notes/s9.md`
(the lint's open admissions). This session's details: `internal/pending/m4.5f4/s1/README.md`; the planning's
surveys: `internal/pending/m4.5f4/planning/`.

## 6. Process notes

Moved to `internal/notes/process.md`; the rules every session needs are in §4.

## 7. Acceptance

Each session's acceptance is in its plan (§9); the results of finished sessions are in `internal/status.md` (the
latest entry) and the commits it names.

## 8. Questions for the owner

None is open. Q-W1 (the WSL job's cadence) was answered by the owner: `every` (`internal/questions.md`).
The planning questions are all answered. Q-S2-1 (the two-chunk limit: "M4.5f4 and if it's too large a row of its own") and Q-S2-2 (the lint's
two admissions: "Follow recommendation", S9) were answered inline and are in `internal/questions.md` with questions
555 to 561 of this planning.
None is open. Your two answers of this session (562: the compaction stop waived for session 1; 563: the null
instance below a node built) are in `internal/questions.md`.
