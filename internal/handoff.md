# Handoff after M4.5f3 session 5 (2026-12-15) — anchorless lemmas refused (rule R10), Part D (the pages and the tutorial) committed; the next session is M4.5f3, session 6, Part X and the row's close

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**M4.5f3 (Lemmas and ghost sequences), session 5 of six (likely seven), is done:** your answer to question 1 is built
(`fe215dc8`, rule R10: a lemma is written `CERASTES_LEMMA(...)` and in no other spelling; Audit R10 sound); Commit 8
(`4d5af5ff`, Part D: `annotations.adoc` "Ghost sequences" and "Ghost code", the error texts, the preprocessor rule's
page section, `ordinary-compilers.adoc`, `memory.adoc`, `dev/soundness.adoc`, the tutorial chapter "What a list holds"
and 24 doc examples; Audit D no blocking, its findings taken); `8f4c7518` (the lint's comparison of the rows above a
lemma call, built as rule G6, was **set aside for S9** after Audit LC: not committed, the gap fail closed as before;
the architecture page's macro sentence). **The full check: green at `8f4c7518` on the box (21:56 to 23:44 New York, 48
jobs, the long tier): 26,004 passed, 0 failed, 12 skipped.** The plan:
`.claude/plans/m4-5f3-lemmas-and-ghost-sequences.md`; the rule text:
`internal/decisions/0074-ghost-sequences-and-ghost-code.md` (it wins over the plan; items 13 and 19 were amended this
session).

## 1. State

- **Git.** Branch `m4.5f3` (worktree `.claude/worktrees/m4.5f3`) = `main` (`bc7b702e`) + `fe215dc8` (R10), `4d5af5ff`
  (Commit 8), `8f4c7518` (G6 set aside, the architecture page) and the close-out commit. **Not on `main`, not pushed**
  (§2).
- **EDG** pins `f6ef17b29e` (the fork's `cerastes-ghost` tip, unchanged this session).
- **Machines.** The box `clang4.cpp.al`: the lane `~/cerastes-e1e2/base` clean at `8f4c7518`; the container
  `m4.5f3-s5-check`, the bundles and `refs/tmp/m4.5f3-s5*` removed; 0 zombies; 338 GB free. The workstation: the audit
  worktree `m4.5f3-audit` and `refs/tmp/f3-s5-snap-*` removed, `build/m4.5f3/s5/` cut to its reports (276 KB); 3
  zombies, all the desktop's (days old); 163 GB free. No container of ours on either machine. Kept for the row: the
  worktrees `m4.5f3-fork` (of the fork clone `~/Documents/compiler`) and `m4.5f3-edg` (removed at the row's close).
- **What session 5 left in the repository:** the four commits; record 0074 (items 13 and 19 amended); `internal/questions.md`
  ("M4.5f3 session 5"); `internal/notes/` (`m4.5f3.md` "From session 5", `s9.md` G6's redesign); the session's reports,
  briefings, audits, state log, G6's patch and Audit LC's probes under `internal/pending/m4.5f3/s5/` (its README lists
  them).

## 2. Owner steps

1. **Merge session 5:** `git -C /home/mborland/Documents/cerastes/cerastes merge --ff-only m4.5f3` on `main` (a
   fast-forward unless `main` moved), then push `main`. **CI:** session 5's commits have run only on Linux (clang and
   GCC, the box's full check); the run your push starts is their first on Apple clang (R10's tests, the 24 doc
   examples, the pages' claim that a prefix before a lemma is a native error). The two runs on `bc7b702e` (push
   49439487127 and the nightly 49453248428: session 4's tree, with the first Apple clang run of `LemmaAnchorTests` and
   session 4's GCC 15 build fix `eced8001`) were still running at the close (Windows passed). A red job in any of the
   three is session 6's first item.
2. **Start M4.5f3, session 6:** `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3 && claude
   --agent orchestrator --model opus --effort xhigh`, first message `M4.5f3, session 6, from Part X`.
3. **Review** the questions settled without you (`internal/questions.md`, "M4.5f3 session 5") and answer §8 below.

## 3. The next session's first steps

- **CI first:** read the run started by the push of session 5 and the two runs on `bc7b702e` named in §2 step 1 (`gh
  run list --branch main`); a red macOS or GCC 15 job comes before Part X.
- **Part X (the plan's §6: the C++ class `cerastes::seq<T>`, record 0074 item 12; Commit 9):** P92 first (the second
  il-analyst: the IL of `cerastes::seq<int>`, its table decides the shapes the reader reads); edg-backend alone in
  `src/` (`<cerastes.h>` and the reader; a change to `src/vir` or `src/viper` is a stop); about 35 `.cpp` tests; ten C
  tests of Parts A and B with `.cpp` twins (the same verdicts and lines); Audit X (60 minutes); the page section (both
  spellings, operation for operation) in `annotations.adoc` "Ghost sequences". Read the plan's §6, this file, record 0074
  items 1 to 12, `internal/notes/m4.5f3.md` ("From session 5").
- **If you answer §8 question 1 (yes):** the sequence row's position in a lemma's contract, before Part X (about an
  hour: the reader gives the sequence macros' nodes the clause's position; the pin `lemma_ensures_at_end.c` and the page
  sentence in `error-messages.adoc` "out-of-bounds" move with it).
- **The row's close (the plan's §6):** record 0074 accepted with its As built section; `plan.md`'s row to Done;
  `internal/notes/` (`s14.md`, `m4.6.md`, `m8.md`, `m5.md`'s M5b block: the series is in the fork's `cerastes`, the pin
  is not its tip); both extra worktrees removed; the full check; the close. Part X is the pre-agreed overflow into
  session 7 if it does not fit.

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
  round; session 5's three rounds all on Fable), Sonnet agents with disjoint files (edg-backend: `src/backend`,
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
- **Agents' context:** in M4.5f3 sessions 1 to 4 most agents passed 300k tokens within one part (session 5: 8 agent
  instances, 3 of them auditors, none past 260k): brief a fresh instance from the state file for each new part or each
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

`internal/notes/m8.md` (the forms M4.5f3 sends there), `internal/notes/s14.md`, `internal/notes/m4.6.md`,
`internal/notes/m4.8.md`, `internal/notes/s12.md`, `internal/notes/s13.md`, `internal/notes/s9.md` (the lint's open
admissions; **new from session 5:** the rows above a lemma call, G6's redesign), `internal/notes/m5.md` (M5b: the fork's
upstream merge, the B5 option Q, the precise preprocessor rule, the spec-only name rule's order in C, attribute-declarations
the IL does not keep). **New from session 5** (`internal/notes/m4.5f3.md` "From session 5"): a file-scope
attribute-declaration with a foreign attribute is accepted (older, M5b; the pages say so); the reserved `cerastes_`
names are not enforced for a function or a lowercase macro (the page says so); the header's C11, C17 and pre-C++20
anchor spellings are native-only (no `cerastes verify` mode reads them). Older, unchanged: session 4's (a lemma with an
instance measure unreachable; some lemma calls in loops over-refused; EDG's #550-D on a lemma local read only in a
`check`; repeated errors on one refusal; the sequence row's position in a lemma's contract, §8 question 1), session 3's
(the reverse sweep reached by no program EDG accepts; the walk mode refuses ghost code; `#ifdef __CERASTES__` a channel by
design), session 2's and session 1's (`internal/notes/m4.5f3.md`).

## 6. Process notes

`internal/notes/process.md`. Session 5's: [size an owner question's cost before asking it (the four flipped tests went
into the question, so the answer covered them); a lint rule proved by "0 newly refused over the corpus" proves only the
shapes the corpus holds: an audit that writes C programs of new shapes found three false refusals; set aside a rule
whose audit asks for a redesign rather than patching it inside a one-hour item].

## 7. Acceptance

Each session's acceptance is in its plan; the results of finished sessions are in `internal/status.md`.

## 8. Questions for the owner

1. **May session 6 move the pin of a sequence row's position in a lemma's contract?** Fail closed (the error is
   reported, at the wrong line: the lemma's first line, `CERASTES_LEMMA(`, instead of the clause's), never a wrong
   verdict. **Facts:** a sequence operation (`cerastes_seq_at`, `_take`, `_drop`) in a lemma's `requires` or `ensures`
   gets its row at the lemma's first line, because the nodes the sequence macros make inside the outer macro take its
   position; in an ordinary function's contract the row is at the clause's line. Record 0074 item 16 lists it as a
   limit; `tests/annotations/negative/lemma_ensures_at_end.c` pins today's line, and `error-messages.adoc`
   ("out-of-bounds") tells users. Moving the pin changes an `expect:` line outside the plan's Flips, so it needs your
   word. *Options:* (a) fix it in session 6 before Part X (about an hour, an estimate: the reader gives those nodes the
   clause's own position; the pin's line and the page sentence move; recommended); (b) leave it to M8 (today's state,
   documented). *Default if unanswered:* (a), in session 6 before Part X, unless the fix exceeds an hour, then (b).
