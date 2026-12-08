# Handoff after M4.5f4 session 2 (2026-12-08) — the next session is M4.5f4, session 3 (Part D, the row's close)

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**M4.5f4 (Recursive owning fields), session 2 of 3 is done, as planned.** The plan is
`.claude/plans/m4-5f4-recursive-owning-fields.md` (approved 2026-12-07). Record **0071** wins over the plan; this
session amended its items 6, 8, 9, 10, 11 and 14, "Not built", "Listed limits" and "Inside the row". A list owned
through its own field (`struct node { CERASTES_OWNING struct node *next; int value; };`) now verifies end to end:
cerastes inserts an `unfold` before a statement that dereferences a node variable, the user may write `CERASTES_FOLD`
and `CERASTES_UNFOLD` over `cerastes_owns_block(v)` (Part B), and a loop over such a list folds on demand at its entry
and back edge and takes the list as its measure, implied or written, beside the `requires` sites of its function
(Part C). The consumer's `nodes_dispose` and `stack_dispose` verify from C. Session 3 files the consumer as a test,
writes the pages and the tutorial section, and closes the row (Part D).

## 1. State

- **Git.** Branch `m4.5f4` (worktree `.claude/worktrees/m4.5f4`); `main` was fast-forwarded by the owner to session 1's
  close (`51bf9899`). **Not pushed:** `df80d0ce` Commit 2 (Part B), `8409b2c3` Commit 3 (Part C), and the close-out
  commit after it (documents only).
- **Built.** Part B (record 0071 items 6 and 9): the inserted guarded `unfold`; the written list `fold`/`unfold`; the
  annotation check F4. Part C (items 5 in a loop invariant, 8 at a loop's entry and back edge and its loop trigger, 10,
  11, 12 at a back edge): the list loop, its measure, a predicate loop beside `requires` block sites (the sites stay in
  the frame). The lint reads every form the encoder writes for them (item 14). Not yet: Part D (the consumer as a
  test, the pages, the tutorial section; record 0071 accepted with its As built sections).
- **The full check: GREEN** on the box (clang4) at `8409b2c3`, long tier, 24 jobs, 12:18 to 2:13 AM ET on 2026-12-08:
  22,013 tests passed, 0 failed, 12 skipped (the VeriFast originals, 11 macOS-only tests); the VIR self-test 4,265 passed
  and 963 rejection cases checked; the Viper lint 9,290 files clean. It covers Commits 2 and 3.
- **No wrong program that verifies is known.** Seven audit rounds (B, BL, C, CL and the re-reads C-2, CL-2, D7;
  `internal/pending/m4.5f4/s2/audits/`): one blocking finding, a lint admission of hand-written Viper (Audit CL B1: a
  loop whose only list statement is a hand-over fell to the ordinary-loop rules, where a token row's exemption is not
  checked), fixed and closed by re-read CL-2. The lint's older admissions are S9's (`internal/notes/s9.md`; new
  evidence in `internal/pending/m4.5f4/s2/s9-evidence/`).
- **Tests added this session:** 74 files in Commit 2, 110 in Commit 3 (`tests/memory/own_list_*`, `negative/`, 1 in
  `tests/annotations/negative/`); 271 own_list test files in all.
- **EDG** pins `f0ed5525af`, unchanged. **vlibc** `1636715`, **vlibm** `1e6982e`, unchanged.
- **Machines.** The box (clang4): the lane `~/cerastes-e1e2/base` (kept for session 3's full check, which fetches a bundle
  `8409b2c3..m4.5f4` into it; clean, detached at `8409b2c3`, with this check's log `build/m4.5f4-s2-check.log`); no
  container of this session's left. This workstation: the worktree `.claude/worktrees/m4.5f4` (kept for session 3) with
  its build, `build/m4.5f4/s1/` and `build/m4.5f4/s2/` (kept: every agent's report and state file, the briefings, `keep/`); the
  worktree `.claude/worktrees/m4.5f2` (kept until S9); the refs `refs/tmp/e2-s4-frz4` and `refs/tmp/f1-s1-freeze` (the
  parked freeze, **never to be deleted**).

## 2. Owner steps

1. **Push, if you want a copy off this machine** (nothing requires it before session 3):
   `git -C /home/mborland/Documents/cerastes/cerastes push origin m4.5f4`. The branch is merged into `main` at the
   row's close (session 3).
2. **Answer the questions in §8** when convenient: none blocks session 3; each has a default that session 3 follows.
3. **Start M4.5f4, session 3:** `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f4 && claude
   --agent orchestrator --model opus --effort xhigh` with the first message
   `M4.5f4, session 3, from Part D (.claude/plans/m4-5f4-recursive-owning-fields.md)`.
4. **Review what this session settled without you:** `internal/questions.md`, the block "M4.5f4 session 2".
5. **Keep the worktree `.claude/worktrees/m4.5f2`** until the lint's freeze (S9).

## 3. The next session's first steps

- **The plan's §5** (Session 3: Part D, the row's close), with a new baseline at session 2's tip (`regen_vpr.py`, the
  VIR self-test, `rejections.py`, as `build/m4.5f4/s2/base` was made: `build/m4.5f4/s2/edg-backend-report-1.md`). Read
  the plan's §1 and §5, this file and record 0071 (all of it; it wins).
- **The consumer.** `internal/pending/m4.5f4/planning/port.md` verifies from C once its two loops write
  `CERASTES_INVARIANT` BEFORE the `while` (P89 (d), EDG #3605: port.md puts it inside the loop); session 2's copy
  `build/m4.5f4/s2/keep/port/port.c` verified (6 functions).
- **The pages must state** (record 0071, "Not built" and "Listed limits"): the dereferences item 6 does not name (a
  loaded pointer, a `switch` condition, a pointer expression that is not a bare variable, `&v->m`, an address-taken
  node variable, a node variable assigned in its own statement); a loop body that writes a node and folds it back
  (`termination`); an ordinary loop that loads `s->head` (`lifetime`); a `return` inside a loop that does not carry
  what the `ensures` hands back (`permission`); the pair row's false alarm; and the refusals: a written list measure
  no invariant holds (D2), the vlibc spelling over a list, a block site whose closure holds a list handed to a call
  inside a loop (D7).
- **Carried** (each fail closed):
  - `internal/encoding.md` lacks the vlibc refusal, D7's refusal and the lint's loop rule (record 0071 item 14 has it):
    the edg-backend adds them.
  - The fold on demand's block row at a CALL reads "...folding one node back needs this function to own the whole
    allocation `x` points to, without owning it" (the loop's rows were reworded, Audit C N3; the call's would change
    committed maps): reword it in Part D if the pages quote it.
  - The fold on demand's guard `perm(P(a)) < write` is an `if` condition that `viper_mutate.py` has no class for (an
    expected survivor); Audit B mutated the inserted unfold's guard by hand.
  - For M4.5f5 (`internal/notes/m4.5f.md`): the lint's call trigger for a hand-over loop, once results hold lists.

## 4. Rules for every session

- **The rules live in three places:** `CLAUDE.md` (invariants, commands, conventions), `plan.md`'s "Session protocol"
  (planning, running and cleanup rules; the consumer rule in M4), `.claude/agents/orchestrator.md` (the execution
  session's standing rules: reading, questions, audits, commits, stopping, cleanup, document budgets).
- **Machine limits (owner, 2026-12-06, after the workstation was OOM-killed):** at most **12 concurrent verifier
  runs across all agents together** (a `cerastes verify`, a Silicon JVM, a `run_tests.py` or `viper_mutate.py` worker
  each count); batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`, never a bare `&` loop; no audit probe
  batch beside a `run_tests.py` or `viper_mutate.py` run; the orchestrator gives each agent its share in every
  briefing and watches `pgrep -c java` and free memory. **One `run_tests.py` runner at a time** (session 2: two runners
  overwrote each other's kept Viper in the shared `build/vpr`); a mutation lane keeps its Viper in a private
  `--vpr-dir`. If the desktop dies, resume the orchestrator with `--resume` from its worktree.
- **Pre-approved** (owner): a session may retire or re-expect exactly the rejection pins its plan lists (its "Flips"),
  and no others; a pin whose construct stays rejected keeps its `expect:` line, and only its message and `Pins:`
  comment name the new session. A new test's `expect:` line may be corrected after its first run, each listed in the
  status entry (question 160).
- **The ensemble:** the orchestrator (Opus at `xhigh`), the soundness-auditor (Fable at `xhigh`, a fresh instance per
  round), Sonnet agents with disjoint files (edg-backend: `src/backend`, `src/driver`, build, `internal/encoding.md`,
  `internal/il-inventory.md`; il-analyst: `src/vir`, `src/viper`, probes, spikes, one holder of `lower.cpp` at a time;
  test-mutator: `tests/`, the doc examples, the harness; the lint-owner, a test-mutator instance: the lint). Only
  the orchestrator calls the advisor. Every agent writes its reports to `build/<session>/<role>-report-<n>.md` too;
  if the harness refuses that Write ("subagents should return findings as text"), the orchestrator saves the hand-back.
- **Questions:** the advisor first; a question that blocks a commit or a part goes to the owner the moment it blocks
  (the question dialog, a push notification first when the owner may be away); the rest at the close, each in full:
  whether it is fail closed or unsound first, the facts, every option with its consequence, a recommended default.
  Settled questions are appended to `internal/questions.md`.
- **Tests:** on this workstation or the box, whichever is faster; the plan lists every run; `check.sh` once, after the
  last code change, with the default `TMPDIR`; if its only failures are new timeouts and the fix only adjusts those
  tests' limits, run just those tests and be done, never a second full check (owner, 2026-12-04); the box has no job
  cap from 21:00 to 05:00 UTC (24 jobs outside it); the recipe: the memory note `fastest-full-check` and
  `internal/notes/process.md` §6 (a bundle into the lane, `docker run -d --init`, `scripts/bootstrap.sh
  --build-only`, then `CERASTES_LONG=1 scripts/check.sh`); before it, the new VIR self-test cases through
  `run_tests.py --expect-passed <n>` over a directory holding them (the preflight); clean up wherever it ran.
- **Audits:** cut each snapshot through a temporary index and freeze the binaries beside it; a lint audit runs the
  snapshot's lint from a copy of its `scripts/` with the worktree's `build/tools` (a snapshot has no
  `viper-tokens.jar`); every audit briefing says: run tools from inside the auditor's `/tmp` directory with explicit
  `--keep-vpr` paths, and never `cerastes-vir-selftest --help`. A new untracked `.inc` is invisible to
  `format.sh --check` until `git add -N`.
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

`internal/notes/m8.md` (M4.5f4's M8 homes; session 2 added Parts B and C's), `internal/notes/m4.5f.md` (M4.5f5: trees,
mutual ownership, payloads, D6, the lint's call trigger; M4.5f3: segments, D5), `internal/notes/m4.8.md`,
`internal/notes/s9.md` (the lint's open admissions). This session's details: `internal/pending/m4.5f4/s2/README.md`;
the planning's surveys: `internal/pending/m4.5f4/planning/`.

## 6. Process notes

`internal/notes/process.md`. Session 2's lesson worth keeping: the next part's agents read and designed (no edits)
while the current part was under audit, and fresh agents built from their design reports after the commit; Part C was
built, audited and committed about three hours after Part B.

## 7. Acceptance

Each session's acceptance is in its plan (§9); the results of finished sessions are in `internal/status.md`.

## 8. Questions for the owner

None blocks session 3; each is **fail closed** (an ordinary error or a refusal, never a wrong "verified"); session 3
follows the default unless you answer otherwise.

**Q-1 (D6): an ordinary loop that loads a list leaf.** `while (i < k) { if (s->head == NULL) ...; i++; }` in a function
that holds `s` by its `requires` site reports `lifetime` at `s->head`: the loop carries `s`'s own cells, but the head
node's liveness, which the read needs, stays outside the loop beside the list (a list leaf builds no loop place). A loop
that uses `s` without loading `s->head` verifies. No consumer needs it; record 0071 item 11's sentence that such a loop
"is lowered as today" was corrected. Options: (a) keep it a listed limit and build it in M4.5f5, the next row on this
code (**default**); (b) build it in session 3: a liveness-only loop place for a list leaf, about 80 to 150 lines in
`lower.cpp` touching the generic loop place code (medium risk), with an audit re-read and tests, perhaps an hour or
two; (c) leave it to M8.

**Q-2 (D7): a stack or a node handed to a call by its block site inside a loop.** A loop that allocates a `struct stack`
and calls `stack_dispose(s)` on every iteration (or hands a node to a callee whose `requires` is
`cerastes_owns_block(n)`) is now refused at the call, `unsupported_expression`, home M8. Before the refusal cerastes
verified it and Audit CL's re-read found no wrong program through it, but the lint (the second gate on cerastes's
Viper) did not admit its fold on demand over the loaded `s->head`, and no consumer needs it. Options: (a) keep the
refusal (**default**); (b) admit it in session 3: one lint rule (the fold on demand over a loaded leaf at a call in a
loop), an audit re-read, tests.

**Q-3 (O2, D3): dereferences cerastes does not unfold for.** `(c ? n : m)->value`, `free(c ? h : h)`, a comma
expression, `&v->m`, an address-taken node variable, and `if ((m = n->next) != NULL && m->value > 0)` (a variable
assigned in the statement that dereferences it) get no inserted `unfold`, so they report the ordinary error
(`permission`, `invalid-free`, `null-dereference`) rather than "unsupported"; each is pinned and mended by a local or by
splitting the statement. Options: (a) keep them listed limits (**default**); (b) refuse each with an "unsupported"
message naming the mend (a reader change in session 3, small, with a re-read).

**Q-4 (D4): a `return` inside a loop.** A `return` inside a loop that does not carry what the function's `ensures`
hands back (a `requires` site kept outside the loop, a list) reports `permission` at the `return`. It predates M4.5f4
and is not particular to lists (a site over `int *q` behaves alike). Options: (a) keep it a listed limit, home M8
(**default**); (b) carry the `ensures` sites through ordinary loops: a behaviour change for every program, a row of
its own.

**For your information (no choice now):** D5, a list loop whose body writes a value into a node and then folds it back
reports `termination`: Silicon's termination plugin keeps no nested fact across such a fold (feared at planning, seen
now); a body that only reads verifies. Home M4.5f3 (segments or another measure).
