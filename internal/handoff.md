# Handoff after M4.5f5 session 3 (2026-12-09) — Part C, Part P and the owner's three items committed; the next session is M4.5f5 session 4, from Part D

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**M4.5f5 (Owning trees and mutual cycles; plan `.claude/plans/m4-5f5-owning-trees-and-mutual-cycles.md`, record 0073)
has used 3 of its 4 (likely 5) sessions, on plan: every part but Part D is committed.** Session 3 committed the owner's
item 1 (a void function called through a function-like macro), **Part C** (Commit 4: structures that own each other,
a link into another cycle, and a list or tree read through a holder, `tree_dispose(s->root)` and `s->root =
tree_insert(s->root, v)`), the owner's item 3 (an ordinary loop nested in other ordinary loops reads `s->head` with
item 13's place) and **Part P** (Commit 5: a node's payload, one integer or a structure of integers, enumerations,
`bool` and non-owning pointers). Part D (the three consumer programs as tests, the pages, the tutorial chapter, record
0073 accepted, the row's close) remains: session 4.

## 1. State

- **Git.** Branch `m4.5f5` (worktree `.claude/worktrees/m4.5f5`) = `main` at session 3's start (`4227350b`) plus
  `dbe90d62` (item 1), `517e4d77` (Commit 4, Part C), `e3ce20d3` (item 3), `ec9ae6dc` (Commit 5, Part P) and the
  close-out commit. **Not on `main`, not pushed** (§2 step 1).
- **Built:** record 0073 items 1 to 16 (item 1 as amended for payloads; item 11 with the holder forms; item 13 with
  nested loops), the lint for all of them. Not built, each refused with its home: record 0073 "Not built".
- **The full check:** green on the box at `ec9ae6dc` (long tier, after Commit 5): 23285 tests passed, 0 failed, 12
  skipped; VIR self-test 4331 passed; the lint clean (`internal/pending/m4.5f5/s3/full-check.md`).
- **No wrong program that verifies is known.** Open and NOT fail closed, older than this row, about the Viper lint and
  not a C program: the plain-contract permission hole (home S9, the owner's; `internal/notes/s9.md`).
- **EDG** pins `f0ed5525af`, unchanged. **vlibc** `1636715`, **vlibm** `1e6982e`, unchanged.
- **Machines.** The box's lane `~/cerastes-e1e2/base` is at `ec9ae6dc` with its build (kept for session 4); no container
  of this row runs. The workstation's `refs/tmp/e2-s4-frz4` and `refs/tmp/f1-s1-freeze` are older rows', kept.

## 2. Owner steps

1. **Take the session onto `main` when you want it there:** `git -C /home/mborland/Documents/cerastes/cerastes merge
   --ff-only m4.5f5` (`main` has not moved since session 3 started: a fast-forward), then push `main`. Session 4
   continues on `m4.5f5`.
2. **Start M4.5f5 session 4:** `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5 && claude
   --agent orchestrator --model opus --effort xhigh`, first message `M4.5f5, session 4, from Part D`.
3. **Review what session 3 settled without you:** `internal/questions.md`, the block "M4.5f5 session 3" (your two
   answers, Q-s3-1 and Q-s3-2, are there too), and the status entry's deviations.

## 3. The next session's first steps

- **M4.5f5 session 4** is the plan's §6 (Part D: Commit 6, the consumers, the pages, the tutorial; the row's close), in
  the worktree `.claude/worktrees/m4.5f5` (built at Commit 5; `build/m4.5f5/s3/` holds this session's agent reports
  and briefings until the owner removes the worktree; the durable copies are in `internal/pending/m4.5f5/s3/`). First:
  a new baseline at the branch tip (`scripts/regen_vpr.py`, the VIR self-test, `scripts/rejections.py`) into
  `build/m4.5f5/s4/base`; the start-up reading for a later session (the plan, this file, record 0073).
- **Carried into Part D** (each small; from session 3's audits, reports in `internal/pending/m4.5f5/s3/audits/`):
  - the refusal texts that still say "list or tree" for a node of a mutual cycle (Audit C note 4: "a structure by value
    that holds a list or a tree", the marked-leaf texts): reword by item 2's nouns with the error-messages page;
  - the comment of `place_through_element` now stands above `place_through_payload` (`src/backend/encode.cpp`
    ~1845), and `selftest_cases60.inc:466` says "M4.8 backstop" where the code says M8 (re-read P note 5);
  - `check.cpp`'s payload backstop and the reader's agreement net refuse array and structure members by kind
    (negative in form; re-read P note 4): make them positive (`is_int || is_bool || is_ptr`);
  - the loop entry and back-edge payload texts are pinned by tag and line only (re-read P note 6);
  - the error-messages page: the new texts ("the nodes `t` owns may not get fewer", the payload rows naming the
    payload, the M4.8 site text for a node with a payload).
- **Consumers already in the tests:** the folder program (F) is `tests/memory/own_nodes_folders.c`; (E) with shelves is
  `tests/memory/own_payload_records.c`; (T) needs `own_tree_bst.c` from `internal/pending/m4.5f5/planning/port.md`
  (the plan's §6 names the three files and their twins).
- **Cosmetic, from session 3's close:** `encode.cpp` ~36284 keeps a dead default home "M4.5f5" (every refusing branch sets
  M8); the lint's `SEVERAL_LINKS` text names "M4.5f5 Part A2"; a literal `NULL` argument's map text reads "`NULL->rec`"
  (re-read P note 7); the lint tests' fragments noted by re-read PL (notes 2 and 3).
- **Sessions:** 3 of 4 (5) used.

## 4. Rules for every session

- **The rules live in three places:** `CLAUDE.md` (invariants, commands, conventions), `plan.md`'s "Session protocol"
  (planning, running and cleanup rules; the consumer rule in M4), `.claude/agents/orchestrator.md` (the execution
  session's standing rules: reading, questions, audits, commits, stopping, cleanup, document budgets).
- **The owner's 15-minute rule (2026-12-09):** "In the future if it's more than 15 minutes waiting on me for an answer
  just proceed with the recommended one and log it": a question that waits on the owner more than 15 minutes gets its
  recommended (fail-closed) answer, built and logged in `internal/questions.md` and the status entry for review; a stop
  with no fail-closed option still waits.
- **Machine limits (owner, 2026-12-06, after the workstation was OOM-killed):** at most **12 concurrent verifier
  runs across all agents together** (a `cerastes verify`, a Silicon JVM, a `run_tests.py` or `viper_mutate.py` worker
  each count); batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`, never a bare `&` loop; the orchestrator
  gives each agent its share in every briefing and watches `pgrep -c java`. **One `run_tests.py` runner at a time.** A
  mutation lane keeps its Viper in a private `--vpr-dir`. `scripts/lint_viper.py` now starts ONE JVM (its token check):
  it may run beside a few verifier runs. **No-Silicon probes go through the regeneration hook**
  (`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py`): `CERASTES_JAVA=/bin/false` is ignored by
  the driver (two auditors went over the cap in session 3 that way). If the desktop dies, resume with `--resume`.
- **Pre-approved** (owner): a session may retire or re-expect exactly the rejection pins its plan lists (its "Flips"),
  and no others; in M4.5f5 also (owner, 2026-12-09) a VIR self-test case or a lint test case whose asserted refusal a
  record 0073 item lifts, retired with that commit and replaced by a positive case plus a twin that stays refused,
  each listed in the status entry; a pin whose construct stays rejected keeps its `expect:` line. A new test's
  `expect:` line may be corrected after its first run, each listed in the status entry (question 160).
- **The ensemble:** the orchestrator (Opus at `xhigh`), the soundness-auditor (Fable at `xhigh`, a fresh instance per
  round), Sonnet agents with disjoint files (edg-backend: `src/backend`, `src/driver`, build, `internal/encoding.md`,
  `internal/il-inventory.md`; il-analyst: `src/vir`, `src/viper`, one holder of `lower.cpp` at a time; test-mutator:
  `tests/`, the doc examples, the harness, `scripts/viper_mutate.py`; the lint-owner, a test-mutator instance: the
  lint). Only the orchestrator calls the advisor. Agents write reports to `build/<session>/<role>-report-<n>.md` too.
  Replace an agent at about 350k tokens of context, from its state file (session 3 replaced five).
- **Questions:** the advisor first; a question that blocks a commit or a part goes to the owner the moment it blocks
  (a push notification, then the dialog); the 15-minute rule above; the rest at the close, each in full: whether it
  is fail closed or unsound first, the facts, every option with its consequence, a recommended default.
- **Tests:** on this workstation or the box, whichever is faster; the plan lists every run; `check.sh` once, after the
  last code change; the box has no job cap from 21:00 to 05:00 UTC (24 jobs outside it); the recipe:
  `internal/pending/m4.5f5/s2/full-check.md` (a bundle into the lane `~/cerastes-e1e2/base`, `docker run -d --init`,
  `scripts/bootstrap.sh --build-only`, then `CERASTES_LONG=1 scripts/check.sh`); before it, the session's new VIR
  self-test `lc` cases through `run_tests.py --expect-passed <n>` over a directory holding them; clean up wherever it ran.
- **Audits and commits by snapshot** (session 3's method, `internal/notes/process.md`): each item's snapshot cut through
  a temporary index, its audit on an audit worktree (`git worktree add --detach`, `third_party/edg` and `build/edg`
  symlinked to the main worktree's, a `build/env.sh` pointing at the frozen binaries); a fix to an item already
  snapshotted is built in a separate build of the audit worktree (`cmake -S <audit wt> -B <audit wt>/build/cmake-aux`
  with the main worktree's EDG source and generated headers; about 90 s) and the commit is made from that tree with
  `git commit-tree` and `git update-ref`, then `git reset -q` in the main worktree. A lint audit's oracle is the base
  lint. Audits first, the mutation lane after (or at `-j 4` beside a lint re-read).
- **Worktrees and builds:** each execution session works in its row's worktree, serializes builds with `flock
  build/<row>/build.lock cmake --build build/cmake`, and freezes binaries per proof (a shared `build/cerastes` was
  relinked under a regeneration in session 3).
- **Containers** are started with `docker run --init`, named for what they are, and removed at the close unless this
  file names them for the next session.
- **Commits:** local, without asking; no Claude attribution trailer or session line (`CLAUDE.md`); the owner pushes;
  a retired test is deleted in the working tree and its deletion staged only in the commit that lands its feature; a
  new `.inc` under `src/` keeps its `git add -N` (it is dropped when the branch moves: re-add it, or format.sh stops
  seeing it).
- **The close:** the cleanup on every machine and the document budgets (`.claude/agents/orchestrator.md`, "Closing the
  session"); this file rewritten within 250 lines.

## 5. Known gaps carried

`internal/notes/m8.md` (the forms M4.5f5's plan sends there; session 3 adds: payload structures with an array or a
by-value structure member, `cerastes_owns`/`cerastes_reads` of a payload member, item 1's macro forms beyond a whole
void statement), `internal/notes/m4.5f.md` (M4.5f3: segments, D5, a recursive call on a subtree written or borrowed
before it, a call into the recursion cycle from a loop), `internal/notes/m4.6.md` (a string payload),
`internal/notes/m4.8.md` (a site that covers a payload beside a link leaf), `internal/notes/s12.md` (a `return` inside
a loop), `internal/notes/s9.md` (the lint's open admissions; the blocks "Added by M4.5f5 session 3"). Session 3's
details: `internal/pending/m4.5f5/s3/` (the state log, every audit and re-read, the agents' reports).

## 6. Process notes

`internal/notes/process.md`. From session 3: compose each commit from a proved snapshot while the next part is built
(item 1, item 3 and the parts overlapped this way); write the record's amendment before the code even for an owner's
item; a pre-registered test is a prediction: a reshape that keeps the cause is not a re-expectation; an agent's
"waiting on background work" usually means a forgotten `until` waiter (have agents stop them before a hand-back); the
lint's real coverage gaps showed only on real output (anchor fixtures on the encoder's output early).

## 7. Acceptance

Each session's acceptance is in its plan (§10 of M4.5f5's); the results of finished sessions are in
`internal/status.md`.

## 8. Questions for the owner

1. **`cerastes_owns_block` and `cerastes_live` of a node's payload member in a loop invariant**
   (`CERASTES_INVARIANT(... cerastes_owns_block(c->rec))` over an open node). **Not a soundness question:** the form is
   accepted through older rules (the block site of decision 0055 and record 0045's places), re-read P found it sound in
   four probes (the correct program verifies; the record freed before the loop: `permission` at the invariant; freed
   after a hand-over: `invalid-free`; `live` after a free: `permission`), and it is now pinned
   (`tests/memory/own_payload_loop_invariant_block_site.c` and its twin). Session 3 refused `cerastes_owns` and
   `cerastes_reads` of the same member (M8, no consumer; Audit P issue 5), whose refusal text says "no atom names it".
   *Options:* (a) **keep it accepted** (recommended: sound and tested; Part D rewords the refusal text to name `owns`
   and `reads` only); (b) refuse it too (M8), for one rule over a payload member: a reader change, the pin flipped by
   your rule for the row, a short re-read in Part D, about 30 minutes.
   *Default if unanswered:* (a).
