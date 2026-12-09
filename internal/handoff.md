# Handoff after M4.5f5 session 2 (2026-12-09) — recursion and the loop items committed; the next session is M4.5f5 session 3, from Part C

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**M4.5f5 (Owning trees and mutual cycles; plan `.claude/plans/m4-5f5-owning-trees-and-mutual-cycles.md`, record 0073)
has used 2 of its 4 (likely 5) sessions, on plan.** Session 2 committed Part B and Part L. **Part B (Commit 2):** a
recursive function over a list or a tree takes it as its measure, implied or written (`decreases PL(p)` on the method;
Silicon's termination check at each call), an `ensures` may hand back a list or tree over the result, and `f(t->left)`
and `t->left = f(...)` are read through a local the reader makes. **Part L (Commit 3):** an ordinary loop (not nested in
another) that reads `s->head` of a `requires` block site with one link leaf carries a liveness-only place; a call inside
a loop may hand over a structure the loop holds or declares by its block site; the fold on demand's call row is
reworded. Mutual cycles (Part C), payloads (Part P) and the consumers, pages and tutorial (Part D) remain.

## 1. State

- **Git.** Branch `m4.5f5` (worktree `.claude/worktrees/m4.5f5`) = `main` at session 2's start (`8d08b069`: session 1's
  commits, rewritten onto `main` after session 1's close, presumably by the owner: Commit 1 is now `bc02be0c`) plus
  `b84b0f66` (Commit 2, Part B), `d593b490` (Commit 3, Part L) and the close-out commit. **Not on `main`, not pushed**
  (§2 step 1).
- **Built:** record 0073 items 1 to 12 and 14 for nodes whose links all point to their own type, item 13 (an ordinary
  loop not nested in another), item 15, item 16 for all of these. Refused with a message naming the part that builds
  it: a payload (Part P), a link to another node and mutual cycles (Part C).
- **The full check:** GREEN on the box at `d593b490` (long tier, once, after Commit 3; 3:35 to 5:36 AM ET on 9
  December): 22,715 tests passed, 0 failed, 12 skipped; the lint 9,638 files clean; the VIR self-test 4,299 passed,
  its lint clean.
- **No wrong program that verifies is known.** Open and NOT fail closed, older than this row, about the Viper lint and
  not a C program: the plain-contract permission hole (home S9, the owner's; `internal/notes/s9.md`).
- **EDG** pins `f0ed5525af`, unchanged. **vlibc** `1636715`, **vlibm** `1e6982e`, unchanged.
- **Machines.** The box's lane `~/cerastes-e1e2/base` is at `d593b490`, clean, with this check's build and log
  (`build/s2-check.log`); session 3's bundle is `d593b490..m4.5f5`. No container or process of this session is left on
  either machine. The workstation's `refs/tmp/e2-s4-frz4` and `refs/tmp/f1-s1-freeze` are older rows', kept.

## 2. Owner steps

1. **Take the session onto `main` when you want it there:** `git -C /home/mborland/Documents/cerastes/cerastes merge
   --ff-only m4.5f5` (`main` has not moved since the branch was rebased onto it: a fast-forward), then push `main`.
   Session 3 continues on `m4.5f5`.
2. **Answer the questions of §8** (each has a recommended default; none blocks session 3's start).
3. **Start M4.5f5 session 3:** `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5 && claude
   --agent orchestrator --model opus --effort xhigh`, first message `M4.5f5, session 3, from Part C`.
4. **Review what this session settled without you:** `internal/questions.md`, the block "M4.5f5 session 2".

## 3. The next session's first steps

- **M4.5f5 session 3** starts at the plan's §5 (Part C: mutual cycles and links into another cycle, Commit 4; then
  Part P: payloads, Commit 5, with the overflow rule: if Commit 4 lands after hour 6, the session closes on it), in the
  worktree `.claude/worktrees/m4.5f5` (built at Commit 3; `build/m4.5f5/s2/` holds this session's agent reports and
  briefings until the owner removes the worktree; the durable copies are in `internal/pending/m4.5f5/s2/`). First: a
  new baseline at the branch tip (`scripts/regen_vpr.py`, the VIR self-test, `scripts/rejections.py`) into
  `build/m4.5f5/s3/base`; the plan's start-up reading for a later session (the plan, this file, record 0073) plus
  `internal/pending/m4.5f5/s2/audits/auditor-report-7.md` (Audit L).
- **Carried into Part C:** the il-analyst's API-note-first pattern worked (Part B:
  `internal/pending/m4.5f5/s2/partb-api.md`);
  `check.cpp`'s instance-measure rule requires every function of a recursion cycle to take one instance measure of a
  node predicate (record 0073 item 10): a mutual recursion over two predicates (the folder disposers of (F)) must pass
  it; the termination text for "other nodes" ("the nodes `t` owns may not get ...") is not written yet (lower.cpp,
  Part B: "shorter" for a list, "smaller" for a tree).
- **Carried, no test yet:** an outer loop's place with a copy of the head compared in an inner loop verifies, soundly
  (re-read L-2's probe `internal/pending/m4.5f5/s2/probes/m7_inner_uses_copy.c`); file it as a positive with Part C's
  tests (a twin: the inner loop frees through the copy, refused at the loop).
- **If the owner chooses to build the macro and holder forms (§8):** they go into Part C's step as a small item each
  (reader only), before Commit 4.
- **Sessions:** 2 of 4 (5) used.

## 4. Rules for every session

- **The rules live in three places:** `CLAUDE.md` (invariants, commands, conventions), `plan.md`'s "Session protocol"
  (planning, running and cleanup rules; the consumer rule in M4), `.claude/agents/orchestrator.md` (the execution
  session's standing rules: reading, questions, audits, commits, stopping, cleanup, document budgets).
- **Machine limits (owner, 2026-12-06, after the workstation was OOM-killed):** at most **12 concurrent verifier
  runs across all agents together** (a `cerastes verify`, a Silicon JVM, a `run_tests.py` or `viper_mutate.py` worker
  each count); batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`, never a bare `&` loop; no audit probe
  batch beside a `run_tests.py` or `viper_mutate.py` run; the orchestrator gives each agent its share in every
  briefing and watches `pgrep -c java` and free memory. **One `run_tests.py` runner at a time.** A mutation lane keeps
  its Viper in a private `--vpr-dir`. `scripts/lint_viper.py` over a whole regeneration starts its own `java`
  processes (about 18): count it as a lane and run it alone. If the desktop dies, resume the orchestrator with
  `--resume` from its worktree.
- **Pre-approved** (owner): a session may retire or re-expect exactly the rejection pins its plan lists (its "Flips"),
  and no others; in M4.5f5 also (owner, 2026-12-09) a VIR self-test case or a lint test case whose asserted refusal a
  record 0073 item lifts, retired with that commit and replaced by a positive case plus a twin that stays refused,
  each listed in the status entry; a pin whose construct stays rejected keeps its `expect:` line, and only its
  message and `Pins:` comment name the new session. A new test's `expect:` line may be corrected after its first
  run, each listed in the status entry (question 160; added rows: question 498's precedent).
- **The ensemble:** the orchestrator (Opus at `xhigh`), the soundness-auditor (Fable at `xhigh`, a fresh instance per
  round), Sonnet agents with disjoint files (edg-backend: `src/backend`, `src/driver`, build, `internal/encoding.md`,
  `internal/il-inventory.md`; il-analyst: `src/vir`, `src/viper`, probes, spikes, one holder of `lower.cpp` at a time;
  test-mutator: `tests/`, the doc examples, the harness, `scripts/viper_mutate.py`; the lint-owner, a test-mutator
  instance: the lint). Only the orchestrator calls the advisor. Every agent writes its reports to
  `build/<session>/<role>-report-<n>.md` too. Agents' contexts run long within a part: replace them with fresh
  instances from their state files at a commit (session 2 did so after Commit 2).
- **Questions:** the advisor first; a question that blocks a commit or a part goes to the owner the moment it blocks
  (the question dialog, a push notification first when the owner may be away); the rest at the close, each in full:
  whether it is fail closed or unsound first, the facts, every option with its consequence, a recommended default.
  Settled questions are appended to `internal/questions.md`.
- **Tests:** on this workstation or the box, whichever is faster; the plan lists every run; `check.sh` once, after the
  last code change, with the default `TMPDIR`; if its only failures are new timeouts and the fix only adjusts those
  tests' limits, run just those tests and be done, never a second full check (owner, 2026-12-04); the box has no job
  cap from 21:00 to 05:00 UTC (24 jobs outside it); the recipe: the memory note `fastest-full-check` and
  `internal/notes/process.md` §6 (a bundle into the lane `~/cerastes-e1e2/base`, `docker run -d --init`,
  `scripts/bootstrap.sh --build-only`, then `CERASTES_LONG=1 scripts/check.sh`; session 2's briefing:
  `internal/pending/m4.5f5/s2/full-check.md`); before it, the new VIR self-test cases through `run_tests.py
  --expect-passed <n>` over a directory holding them; clean up wherever it ran.
- **Audits:** cut each snapshot through a temporary index and freeze the binaries beside it; give the audit worktree
  its own `build/env.sh` pointing `CERASTES_VERIFY`/`CERASTES_FE` at the frozen binaries; a lint audit runs the
  snapshot's lint with the worktree's `build/tools` linked. **A lint audit's oracle is the base lint** (the lint at the
  part's base commit, `git archive <base> scripts`): a mutant the base lint also passes is pre-existing (S9). **Do not
  run a mutation lane while an auditor needs to probe** (session 2 lost a re-read's probes that way): audits first,
  the lane after. Check for a running tool with `ps -eo args | awk '$1 ~ /python/ &&
  /run_tests.py|viper_mutate.py|lint_viper.py/'`.
- **Worktrees and builds:** each execution session works in its row's worktree (`.claude/worktrees/<row>`), never
  builds in the main checkout, and serializes builds with `flock build/<row>/build.lock cmake --build build/cmake`.
  Operational know-how: `internal/notes/process.md`.
- **Containers** are started with `docker run --init`, named for what they are, and removed at the close unless this
  file names them for the next session.
- **Commits:** local, without asking; no Claude attribution trailer or session line (`CLAUDE.md`); the owner pushes;
  a retired test is deleted in the working tree and its deletion staged only in the commit that lands its feature.
- **The close:** the cleanup on every machine and the document budgets (`.claude/agents/orchestrator.md`, "Closing the
  session"); this file rewritten within 250 lines.

## 5. Known gaps carried

`internal/notes/m8.md` (the forms M4.5f5's plan sends there, and M4.5f4's), `internal/notes/m4.5f.md` (M4.5f3:
segments, another measure, D5; a recursive call on a subtree written or borrowed before it reports `termination`),
`internal/notes/m4.6.md` (a string payload), `internal/notes/m4.8.md` (a site that covers a payload beside a link
leaf), `internal/notes/s12.md` (a `return` inside a loop), `internal/notes/s9.md` (the lint's open admissions; the
blocks "Added by M4.5f5 session 1" and "session 2"). M4.5f5 session 2's details: `internal/pending/m4.5f5/s2/`
(audits B, BL, L, LL and their re-reads).

## 6. Process notes

`internal/notes/process.md`. From M4.5f5 sessions 1 and 2: every agent report must also be a file; an agent's `rm -rf`
of a directory's contents is refused by the permission check (give agents fresh output directories); `run_tests.py`
reads a body comment that starts `// twin:`, `// expect:` or `// mode:` as a header line; tree mutants cost about 10
to 60 s each: a part's lane fits at `-j 6` when the audits are done; take clock times from `date -u`, never by
estimate. Session 2: a pre-registered test is a prediction: when a first run shows the prediction wrong and an audit
shows the program correct, the file is replaced or withdrawn (never re-expected), and logged.

## 7. Acceptance

Each session's acceptance is in its plan (§10 of M4.5f5's); the results of finished sessions are in
`internal/status.md`.

## 8. Questions for the owner

Five questions from session 2, each **fail closed** (a refusal or a false `lifetime`, never a wrong "verified"); none
blocks session 3's start. **Unanswered, session 3 runs the plan as written** (nothing added, nothing narrowed further);
the recommendations say what to choose if you answer.

1. **A link argument through a holder** (record 0073 item 11). `f(t->left)` and `t->left = f(...)` are built for a
   pointer variable to a NODE. Through a holder (`struct set { CERASTES_OWNING struct tree *root; }`),
   `tree_dispose(s->root);` is refused (`unsupported_expression`, M8; older than the session); the workaround is a local
   (`struct tree *t = s->root; tree_dispose(t);`). Part D's Memory page shows a holder of a tree, and its users will
   write the short form. Options: **(a, recommended) build it in session 3 beside Part C** (the reader reads the
   holder's member into a local as it does a node's link: about an hour with its tests and a scoped audit re-read);
   (b) leave it in M8, pinned.
2. **Item 11 through a macro.** A store whose call comes from a function-like macro (`#define ID(p) id(p)` then
   `t->left = ID(t->left);`) and a link argument spelled through an accessor macro (`#define LEFT(t) ((t)->left)` then
   `tree_dispose(LEFT(t));`, older) are refused (M8, pinned: `negative/own_tree_reject_store_from_macro.c`,
   `own_tree_reject_callarg_from_macro.c`); the same macro call verifies in every other position. Options: (a) build
   both in session 3 (peel the macro's position wrapper, as the checker already does: about an hour); **(b,
   recommended) leave them in M8** (no consumer; a local is the workaround).
3. **A void function called through a function-like macro** (outside this row; older): `#define NOP(x) nop(x)` then
   `NOP(1);` is refused in ANY program with two errors, one at the `#define` ("the value of a void call is used") and
   one at the use; no test pins it. Options: **(a, recommended) a small fix in session 3 as its own commit** (the
   reader's expression statement peels the macro wrapper around a void call; a test pair; a scoped re-read: under an
   hour); (b) a flat row of its own; (c) leave it.
4. **Nested loops that read a structure's first node: this NARROWS your answer Q-1** ("an ordinary loop that loads a
   list leaf is built here"; record 0073 item 13, narrowed at Audit LL). Part L had also
   given a loop nested in another loop its own place for `s->head`, a form no audit, test or lint rule covered; it is
   gated off, so such an inner loop reports `lifetime` as before Part L (pinned:
   `negative/own_list_loop_ordinary_nested_loads_head.c`; the outer loop keeps its place). Widening means a lint rule
   for a snapshot taken inside the enclosing loop's body (decision 0045 item 14 refuses that today), a test family and
   an audit round: about two hours. Options: (a) build it in session 3; **(b, recommended) leave it (M8)** until a
   consumer needs it.
5. **The verifying local copy** (minor): `struct node *n = s->head;` before an ordinary loop that only reads `n`
   verifies, soundly, on Commit 2's binary too (Audit L); the pre-registered pin that expected `lifetime` was
   withdrawn. File a `verified` test of it? **Default: leave it unfiled.**
