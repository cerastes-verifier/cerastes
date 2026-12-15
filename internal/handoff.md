# Handoff after M4.5f3 session 4 (2026-12-14) — the preprocessor channel's round 7, Part L (lemmas) and Part M (the measure's second row) committed; the next session is M4.5f3, session 5, Part D

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**M4.5f3 (Lemmas and ghost sequences), session 4 of six (likely seven), is done:** the lone-quote route of the
preprocessor channel is closed (round 7, `3e70c9cc`: a macro parameter between two pastes is refused, your Q-s4-1);
Commit 6 (`879d6f0f`, Part L: lemmas, record 0074 items 16 to 18) and Commit 7 (`17004054`, Part M: item 20) are cut and
audited on Fable (seven rounds; the last, Audit MR, made the lint refuse a lemma that holds a node predicate,
`7e7a5e15`); a GCC 15 build fix (`eced8001`) makes the nightly CI build again. **Audit L found that a prefix before
`CERASTES_LEMMA(...)` bound to the next real declaration natively (a wrong program verified in the uncommitted tree);
with your Q-s4-3 the macro now expands to a static assertion first in both readings.** **The full check: GREEN at
`5772b440`** (box, long tier, second run: 25,833 passed, 0 failed; run 1 failed on one test the anchor change broke
natively, fixed in `5772b440`). The plan: `.claude/plans/m4-5f3-lemmas-and-ghost-sequences.md`; the rule text:
`internal/decisions/0074-ghost-sequences-and-ghost-code.md` (it wins over the plan; items 13, 16, 18, 19 and 20 were
amended this session).

## 1. State

- **Git.** Branch `m4.5f3` (worktree `.claude/worktrees/m4.5f3`) = `main` (`333bb9f4`) + `eced8001` (the GCC 15 fix),
  `3e70c9cc` (round 7), `879d6f0f` (Commit 6), `17004054` (Commit 7), `7e7a5e15` (the lint's L5, Audit MR), `5772b440`
  (the full check's one failure) and the close-out commit. **Not on `main`, not pushed** (§2).
- **EDG** pins `f6ef17b29e` (the fork's `cerastes-ghost` tip, unchanged this session).
- **Machines.** The box's lane `~/cerastes-e1e2/base` is left at `5772b440` with its build (kept for the next full
  check; a bundle from a commit it holds); no container of ours on either machine. Kept for the row: the worktrees
  `m4.5f3-fork` (of the fork clone `~/Documents/compiler`) and `m4.5f3-edg` (removed at the row's close).
- **What session 4 left in the repository:** the six commits; record 0074 (items 13, 16, 18, 19, 20 amended; records
  0071 and 0073 point to item 20); `internal/questions.md` ("M4.5f3 session 4"); `internal/notes/` (`m4.5f3.md` "From
  session 4" for Part D, `m5.md` three M5b items, `s9.md`); the session's reports, briefings, audits, state log and
  probes under `internal/pending/m4.5f3/s4/` (its README lists them).

## 2. Owner steps

1. **Merge session 4:** `git -C /home/mborland/Documents/cerastes/cerastes merge m4.5f3` on `main`, then push `main`
   (not a fast-forward: `main` gained your docs commit `4694816c`, issue #45, after the session began; `git merge-tree`
   finds no conflict, the two touch different files). **The nightly CI has been red since session 3's merge** (the GCC
   15 profile failed to build: `eced8001` fixes it); its fail-fast cancelled `macos-27`, so **this push is the first run
   of the preprocessor rule (session 3) and of the lemma anchor's native tests (`LemmaAnchorTests`) on Apple's headers
   and compilers**. `LemmaAnchorTests` demands a hard native error for each harmful prefix before a lemma; a compiler
   that only warns would turn it red with nothing unsound behind it (then the test's expectation needs your word, not
   the header).
2. **Start M4.5f3, session 5:** `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3 && claude
   --agent orchestrator --model opus --effort xhigh`, first message `M4.5f3, session 5, from Part D`.
3. **Review** the questions settled without you (`internal/questions.md`, "M4.5f3 session 4") and answer §8 below.

## 3. The next session's first steps

- **Part D (the plan's §6: Commit 8, the pages and the tutorial for everything built so far):** read the plan's §6,
  this file, record 0074 (all), `internal/notes/m4.5f3.md` ("From session 3" and "From session 4": the pages' items:
  the tags `ghost`, `preprocessor_state_change`, `preprocessor_scan_incomplete`; the preprocessor rule incl. round 7's
  `## p ##` and unterminated-literal refusals; lemmas and their refusals; the lemma anchor (the macro is a static
  assertion to another compiler); the #550-D warning; the raw spellings; the sequence row's position in a lemma's
  contract; Part M's new message, in no page yet (Audit M note 6)). Grep `doc/` for every claim that the annotation
  macros are "nothing" to another compiler (no longer true of `CERASTES_LEMMA`).
- **First, before Part D (the lint-owner, about an hour):** the lint does not compare the row above a lemma call (the
  callee's `requires` at the call's arguments) with that `requires`: a wrong, missing or `assert true` row is admitted
  (Audit MR note 7, `internal/pending/m4.5f3/s4/reports/lint-owner-m2-report-1.md` Task 3; fail closed: Silicon checks
  the precondition at the call and its row is `internal`). Reuse the ordinary call's rule (record 0062 item 12), with
  the witness mutants as twins, then a short re-read. Audit MR's other notes: `internal/notes/s9.md`.
- **Also owed by Part D or a later part:** a fix of the sequence operation's row position in a lemma's contract (record
  0074 item 16's listed limit; `tests/annotations/negative/lemma_ensures_at_end.c` pins today's line).
- **Session 6 (7):** Part X (the C++ class, P92 first), the row's close.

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
  mutation lane keeps its Viper in a private `--vpr-dir`. `scripts/lint_viper.py` starts ONE JVM (its token check):
  it may run beside a few verifier runs. **No-Silicon probes go through the regeneration hook**
  (`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py`): `CERASTES_JAVA=/bin/false` is ignored by
  the driver. If the desktop dies, resume with `--resume`.
- **Pre-approved** (owner): a session may retire or re-expect exactly the rejection pins its plan lists (its "Flips"),
  and no others; a pin whose construct stays rejected keeps its `expect:` line. A new test's `expect:` line may be
  corrected after its first run, each listed in the status entry (question 160).
- **The ensemble:** the orchestrator (Opus at `xhigh`), the soundness-auditor (Fable at `xhigh`, a fresh instance per
  round; session 4's six rounds all on Fable), Sonnet agents with disjoint files (edg-backend: `src/backend`,
  `src/driver`, build, `internal/encoding.md`, `internal/il-inventory.md`; il-analyst: `src/vir`, `src/viper`, one
  holder of `lower.cpp` at a time; test-mutator: `tests/`, the doc examples, the harness, `scripts/viper_mutate.py`; the
  lint-owner, a test-mutator instance: the lint). M4.5f3 adds an edg-fork agent (an edg-backend instance) for the EDG
  fork. Only the orchestrator calls the advisor. Agents write reports to `build/<session>/<role>-report-<n>.md` too.
  Replace an agent at about 350k tokens of context, from its state file.
- **Questions:** the advisor first; a question that blocks a commit or a part goes to the owner the moment it blocks
  (a push notification, then the dialog); the 15-minute rule above; the rest at the close, each in full: whether it
  is fail closed or unsound first, the facts, every option with its consequence, a recommended default.
- **Tests:** on this workstation or the box, whichever is faster; the plan lists every run; `check.sh` once, after the
  last code change; the box has no job cap from 21:00 to 05:00 UTC (24 jobs outside it); the recipe:
  `internal/pending/m4.5f3/s2/briefings/full-check.md` (a bundle into the lane `~/cerastes-e1e2/base`, `docker run -d
  --init`, `scripts/bootstrap.sh --build-only`, then `CERASTES_LONG=1 scripts/check.sh`); remove the lane's old
  `build/s<n>-check.log` first or judge by the exit file and the log's time; before it, the session's new VIR self-test
  `lc` cases through `run_tests.py --expect-passed <n>`; clean up wherever it ran. The box lane fetches the pinned fork
  commit from `origin` (pushed).
- **The EDG fork** (M4.5f3): edited only in a worktree of `~/Documents/compiler` (the clone's own checkout is the
  owner's); a build against it with `CERASTES_EDG_SRC` only in a cerastes worktree of its own (it rewrites
  `build/env.sh`); the EDG suites on the box by `internal/notes/side-sessions.md` lines 59 to 125, never beside a box
  full check; never rebase or force-push; no upstream merge in M4.5f3 (question 579); the owner pushes.
- **Agents' context:** in M4.5f3 sessions 1 to 4 most agents passed 300k tokens within one part (session 4: 24 agent
  instances, 6 of them auditors): brief a fresh instance from the state file for each new part or each
  audit round's fixes rather than resuming.
- **Audits and commits by snapshot** (`internal/notes/process.md`): each item's snapshot cut through a temporary index,
  its audit on an audit worktree (`git worktree add --detach`, `third_party/*` and `build/edg`, `build/tools` symlinked
  to the main worktree's, the frozen binaries and a `build/env.sh` pointing at them). A lint audit's oracle is the base
  lint. Audits first, the mutation lane after.
- **Proofs of a reworded refusal:** `rejections.py --base` sees tag and line only; compare the raw outputs of every
  rejection run (`internal/pending/m4.5f5/s4/tools/rejtexts.py`; `internal/notes/process.md`).
- **Worktrees and builds:** each execution session works in its row's worktree, serializes builds with `flock
  build/<row>/build.lock cmake --build build/cmake`, and freezes binaries per proof.
- **Containers** are started with `docker run --init`, named for what they are, and removed at the close unless this
  file names them for the next session.
- **Commits:** local, without asking; no Claude attribution trailer or session line (`CLAUDE.md`); the owner pushes;
  a retired test is deleted in the working tree and its deletion staged only in the commit that lands its feature; a
  new `.inc` under `src/` keeps its `git add -N`.
- **The close:** the cleanup on every machine and the document budgets (`.claude/agents/orchestrator.md`, "Closing the
  session"); this file rewritten within 250 lines.

## 5. Known gaps carried

`internal/notes/m8.md` (the forms M4.5f3 sends there: a ghost local of `bool` or enumeration type, `decreases` naming a
ghost local, a ghost local inside `cerastes_forall`, ghost code in the selected branch of `if constexpr`),
`internal/notes/s14.md`, `internal/notes/m4.6.md`, `internal/notes/m4.8.md`, `internal/notes/s12.md`,
`internal/notes/s13.md`, `internal/notes/s9.md` (the lint's open admissions; the guard-copy limit narrowed in session
4), `internal/notes/m5.md` (M5b: the fork's upstream merge, the B5 option Q, the precise preprocessor rule; **new from
session 4:** the fork's spec-only name rule is order-dependent in C; EDG's paste rescan takes `0x1'a'` as one pp-number
(a program no native compiler builds, never a wrong run); attribute-declarations the IL does not keep
(`[[omp::directive(...)]];` at file scope) and the precise fork rule for a prefix before spec-only code). **New from
session 4** (`internal/pending/m4.5f3/s4/audits/`, `internal/notes/m4.5f3.md` "From session 4"): the anchorless lemma
spellings (§8 question 1); a lemma with an instance measure is unreachable (VIR refuses the shape first: fail closed);
some lemma calls in loops are over-refused (Audit L note 12); EDG's #550-D warning on a lemma local read only in a
`check`, and repeated errors on one refusal; the sequence row's position in a lemma's contract (pinned by
`lemma_ensures_at_end.c`); `scripts/lint_viper.py` reads no map entry on a non-check line, except item 20's id. Older:
session 3's (the reverse sweep reached by no program EDG accepts; the walk mode refuses every placed ghost statement;
`#ifdef __CERASTES__` a channel by design; the driver's `is_cerastes_name` lacks `ghost`, fail closed), session 2's (two
second nets of the fork; the fork's `cpfe-cp` debug abort on a statement expression; a ghost attribute from a macro in C
before C23) and session 1's (a `cerastes_forall` in a type in code; the length row's text; `&cerastes_seq_at` tags).

## 6. Process notes

`internal/notes/process.md`. Session 4's: [the advisor at each design point paid off: the probes before the round-7
rule found that the lone-quote refusal alone was not enough; each audit round on the lint found one more place the
call rule was not dispatched, so the residue rule (every occurrence of a lemma method's name on a line the rule
accepted) replaced enumeration; keep snapshot-based commits when a later part edits the same files].

## 7. Acceptance

Each session's acceptance is in its plan; the results of finished sessions are in `internal/status.md`.

## 8. Questions for the owner

1. **May a lemma be written without the macro's anchor?** Not shown unsound (no wrong verdict built); the argument is
   measured, not structural. **Facts:** `CERASTES_LEMMA(G)` now expands to a static assertion and then the ghost
   attribute, so a prefix binds to the static assertion in both readings (your Q-s4-3). A lemma can also be written
   raw, `[[cerastes::ghost(void lem(...) { ... })]];`, or with `CERASTES_GHOST(...)` at file scope; these have no
   anchor, and cerastes accepts them (record 0074 item 13 names the raw form as the rule). Their `;` stands in both
   readings, so a prefix binds to that one declaration in both: cerastes ignores it, another compiler sees an empty or
   attribute declaration with that prefix (Audit L2 measured `constructor`, `__extension__`, `extern "C"`, OpenMP
   directives: a native error or no effect; a form without the `;` is refused). Whether every prefix EDG accepts there
   means nothing natively is not proved. *Options:* (a) refuse a lemma that is not spelled with `CERASTES_LEMMA` (fail
   closed; the reader checks the anchor before the lemma; about an hour with its tests, an estimate to probe first:
   it assumes the reader can see the static assertion beside the attribute-declaration; the raw form stays for ghost
   statements; recommended); (b) keep them, with the measured argument in the record (today's state); (c) leave it
   to M5b's fork rule (an attribute-declaration of spec-only code that carries anything else is refused, which closes
   both spellings). *Default if unanswered:* (a), in session 5 before Part D.
