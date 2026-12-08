# Handoff after M4.5f4 session 3 (2026-12-08) — the row M4.5f4 is DONE; the next session is the planning of M4.5f5

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**M4.5f4 (Recursive owning fields) is done, in the three sessions planned.** Record **0071** is accepted. A list owned
through its own member (`struct node { CERASTES_OWNING struct node *next; int value; };`, and a stack whose
`CERASTES_OWNING struct node *head` holds it) verifies end to end with nothing written but its contracts and its
loop's invariant: cerastes names the rest of the list as one piece, opens a node before a statement that dereferences
it, closes one node back where the list is handed over, and takes the list as a loop's measure; deeper than one node
the user writes `CERASTES_FOLD(cerastes_owns_block(m))`. Session 3 filed the row's consumer as a test
(`tests/memory/own_list_stack.c`, with five twins), 14 doc examples and the pages (Memory, Annotations, Error
messages, Verifying, and the tutorial's "The same stack with owning fields"). The next row is **M4.5f5 Owning trees
and mutual cycles** (`plan.md`, "The order of what is left", row 3), which needs a planning session first.

## 1. State

- **Git.** Branch `m4.5f4` (worktree `.claude/worktrees/m4.5f4`). `main` stands at `84454f46` (session 2's close: the
  owner fast-forwarded it, after rebasing the branch onto his documentation commit `8eba8a84`; session 2's hashes in
  older documents, `df80d0ce` and `8409b2c3`, are `63a474aa` and `87df5d1e` now). **Not pushed and not on `main`:**
  `be227354` Commit 4 (Part D) and the close-out commit after it.
- **Built** (record 0071, items 1 to 14): the list node and its list predicate; the list beside a block site over a
  parameter or the result, and written `v == NULL || cerastes_owns_block(v)`; the inserted `unfold`; the fold on
  demand at a call, a return, a loop's entry and back edge; the written list `fold`/`unfold`; the value rule of a
  store into the owning member; the leak rows; the list as a loop's measure, implied or written; a predicate loop
  beside `requires` block sites; Silicon's `--exhaleMode=2` for every Viper file that declares a predicate (Part T).
  The forms the row does not build are refused at their C line with their homes (M4.5f5 or M8), and its listed
  limits are pinned as they behave (record 0071, "Not built" and "Listed limits"; the Memory page's
  `#owning-lists` states them for users).
- **The full check:** green on the box at `be227354`, the row's last code commit (long tier, 9:39 to 11:33 AM
  ET on 2026-12-08): 22,110 tests passed, 0 failed, 12 skipped; the VIR self-test 4,265 + 963, 0 problems; the lint
  9,342 files clean; the docs 0 problems. The close-out commit after it changes no code.
- **No wrong program that verifies is known.** Audit D (session 3) and its re-read found no blocking item
  (`internal/pending/m4.5f4/s3/`); sessions 1 and 2's rounds are in `internal/pending/m4.5f4/s1/` and `s2/`.
- **EDG** pins `f0ed5525af`, unchanged. **vlibc** `1636715`, **vlibm** `1e6982e`, unchanged.
- **Machines.** The box (clang4): the lane `~/cerastes-e1e2/base` is kept for the next execution session's full check
  (clean, detached at `be227354`, with its build and this check's log `build/m4.5f4-s3-check.log`; a later session
  fetches a bundle `be227354..<branch>` into it); no container, process or zombie of this row's. This workstation:
  none either; `refs/tmp/e2-s4-frz4` and `refs/tmp/f1-s1-freeze` are other rows' freezes and stay.

## 2. Owner steps

1. **Merge the row:** `git -C /home/mborland/Documents/cerastes/cerastes merge --ff-only m4.5f4` on `main` (the branch
   is `main` plus Commit 4 and the close-out commit), then push `main` when you want it on GitHub.
2. **Remove the worktree after the planning of M4.5f5:** `git -C /home/mborland/Documents/cerastes/cerastes worktree
   remove .claude/worktrees/m4.5f4`. Its `build/` holds 1.5 GB of build products and the session directories
   `build/m4.5f4/s1` to `s3` (33 MB, not committed): the agents' reports and state logs, the briefings, and session 1's
   IL probes `p89/` that `internal/il-inventory.md` cites as uncommitted evidence. What the planning of M4.5f5 reads
   is committed under `internal/pending/m4.5f4/` (the il-analyst's estimate for D6 included); the rest is the row's
   working record. Keep `.claude/worktrees/m4.5f2` until the lint's freeze (S9).
3. **Answer the questions in §8** before or at the planning of M4.5f5: each is fail closed, and Q-1 changes what
   M4.5f5 builds.
4. **Start the planning of M4.5f5** as a planning session (`plan.md`, "Session protocol"): it reads
   `internal/notes/m4.5f.md` ("M4.5f5") and record 0071.
5. **Review what this row settled without you:** `internal/questions.md`, the blocks "M4.5f4 session 1" to "M4.5f4
   session 3".

## 3. The next session's first steps

- **The planning of M4.5f5** (the owner, questions 558 to 560): a tree (two owning members of a node's own type),
  structures that own each other, a node with another owning member (an owned payload), a list over the result and a
  function's measure over a list. Its inputs: `internal/notes/m4.5f.md`, sections "M4.5f4" (what this row leaves:
  the code as built, the open questions, a message to reword) and "M4.5f5"; record 0071 and its "As built" section;
  `internal/pending/m4.5f4/planning/` (the surveys of this row). Its planning names the consumer (the owner named the
  forms, not a program) and sizes the row on this code.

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
  `--vpr-dir`. `scripts/lint_viper.py` over a whole regeneration starts its own `java` processes (about 18 seen in
  session 3): count it as a lane. If the desktop dies, resume the orchestrator with `--resume` from its worktree.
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

`internal/notes/m8.md` (M4.5f4's M8 homes), `internal/notes/m4.5f.md` (M4.5f5: trees, mutual ownership, payloads,
D6, the lint's call trigger, the call row's wording; M4.5f3: segments, D5), `internal/notes/m4.8.md`,
`internal/notes/s9.md` (the lint's open admissions). This row's details: `internal/pending/m4.5f4/s1/`, `s2/`, `s3/`;
the planning's surveys: `internal/pending/m4.5f4/planning/`.

## 6. Process notes

`internal/notes/process.md`. Session 3's lesson: a doc example cut from a shape the tests do not exercise met five
refusals the record already states (a list written in a contract beside another ownership annotation is one): brief
example writers to derive every example from an existing test, as this session did, and expect the page to state
what those refusals mean for a user.

## 7. Acceptance

Each session's acceptance is in its plan (§9); the results of finished sessions are in `internal/status.md`.

## 8. Questions for the owner

Each is **fail closed** (an ordinary error or a refusal, never a wrong "verified"), was carried from session 2 with
its default (which session 3 followed: you had not answered), and is best answered at the planning of M4.5f5, the
next row on this code.

**Q-1 (D6): an ordinary loop that loads a list leaf.** `while (i < k) { if (s->head == NULL) ...; i++; }` in a function
that holds `s` by its `requires` site reports `lifetime` at `s->head`: the loop carries `s`'s own cells, but the head
node's liveness, which the read needs, stays outside the loop beside the list (a list leaf builds no loop place). A loop
that uses `s` without loading `s->head` verifies. No consumer needed it. Options: (a) build it in M4.5f5 (**default**):
a liveness-only loop place for a list leaf, about 80 to 150 lines in `lower.cpp` touching the generic loop place code
(medium risk), with an audit and tests; (b) leave it to M8. Pinned:
`tests/memory/negative/own_list_limit_ordinary_loop_loads_head.c`.

**Q-2 (D7): a stack or a node handed to a call by its block site inside a loop.** A loop that allocates a `struct stack`
and calls `stack_dispose(s)` on every iteration (or hands a node to a callee whose `requires` is
`cerastes_owns_block(n)`) is refused at the call, `unsupported_expression`, home M8. Before the refusal cerastes
verified it and an audit re-read found no wrong program through it, but the lint (the second gate on cerastes's Viper)
did not admit its fold on demand over the loaded `s->head`, and no consumer needed it. Options: (a) keep the refusal
(**default**); (b) admit it in M4.5f5: one lint rule (the fold on demand over a loaded leaf at a call in a loop), an
audit re-read, tests.

**Q-3 (O2, D3): dereferences cerastes does not unfold for.** `(c ? n : m)->value`, `free(c ? h : h)`, a comma
expression, `&v->m`, an address-taken node variable, a global node pointer, and `if ((m = n->next) != NULL && m->value
> 0)` (a variable assigned in the statement that dereferences it) get no inserted `unfold`, so they report the ordinary
error (`permission`, `invalid-free`, `null-dereference`) rather than "unsupported"; each is pinned, listed on the Memory
page, and mended by a local or by splitting the statement. Options: (a) keep them listed limits (**default**); (b)
refuse each with an "unsupported" message naming the mend (a small reader change with a re-read, in M4.5f5 or any
session that touches the reader).

**Q-4 (D4): a `return` inside a loop.** A `return` inside a loop that does not carry what the function's `ensures`
hands back (a `requires` site kept outside the loop, a list) reports `permission` at the `return`. It predates M4.5f4
and is not particular to lists (a site over `int *q` behaves alike). Options: (a) keep it a listed limit, home M8
(**default**); (b) carry the `ensures` sites through ordinary loops: a behaviour change for every program, a row of
its own.

**For your information (no choice now):** D5, a list loop whose body writes a value into a node it keeps for the next
iteration, reports `termination`: Silicon's termination plugin keeps no nested fact across such a fold back; a body
that only reads verifies. Home M4.5f3 (segments or another measure).
