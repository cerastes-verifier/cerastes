# Handoff after M4.5f3 session 1 (2026-12-10) — Part A committed; the next session is M4.5f3, session 2, from Part B

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**M4.5f3 (Lemmas and ghost sequences), session 1 of six (likely seven), is done:** record 0074 filed (proposed),
Commit R (every text that named M4.5f3 as a home names its real home), Part A (ghost sequences without predicates: the
type `cerastes_seq(T)`, its operations, sequence-valued `pure` functions, the total prelude of eight functions, the
lint's rules) in Commits 1a and 1, all audited; the probes P91 and FP and all five spikes S60 are in. Ahead of the
plan, the fork lane built the whole EDG series for ghost code (six commits on the fork branch `cerastes-ghost`, local,
not merged, not pushed). **The full check is green** (on the box, long tier, at Commit 1: 23,884 tests passed, 0
failed). The plan: `.claude/plans/m4-5f3-lemmas-and-ghost-sequences.md`; the rule text:
`internal/decisions/0074-ghost-sequences-and-ghost-code.md` (it wins over the plan).

## 1. State

- **Git.** Branch `m4.5f3` (worktree `.claude/worktrees/m4.5f3`) = `main` (`fff1fa2f`) + `105b537d` (record 0074
  filed), `20fe48ce` (Commit R), `9cf46d18` (Commit 1a), `8993299d` (the fork series' documentation), `aa48ba11`
  (Commit 1) and two close-out commits (documents only). **Not on `main`, not pushed** (§2).
- **No wrong program that verifies is known.** Open and NOT fail closed, older than this row, about the Viper lint and
  not a C program: the plain-contract permission hole (home S9, the owner's; `internal/notes/s9.md`).
- **EDG** pins `f0ed5525af`, unchanged. **The fork:** a new worktree of `~/Documents/compiler` at
  `.claude/worktrees/m4.5f3-fork` holds the branch `cerastes-ghost` (from the pin, tip `142bd33bd4`: S1 to S6, record
  0074 item 14; documented in `internal/upstream/attribute-registration.md` §5.15) and the prototype branch
  `cerastes-ghost-fp` (`fe9544290e`, kept for reference); the clone's own checkout is the owner's branch `219`,
  untouched; its local `cerastes` (`92cf5497f3`) holds the box session's unpushed upstream merge (M5b's, question
  579). A second cerastes worktree `.claude/worktrees/m4.5f3-edg` (detached at `fff1fa2f`) has `cerastes-fe` built
  against the series in `build/override/` by a hand-configured CMake, with two uncommitted probe edits
  (`src/backend/register_attributes.cpp`, `include/cerastes.h`) that are never committed. **vlibc** `1636715`,
  **vlibm** `1e6982e`, unchanged.
- **Machines.** The box's lane `~/cerastes-e1e2/base` is left at `aa48ba11` with its build (kept for the next full
  check); its container `m4.5f3-s1-check` is removed. The workstation keeps the worktrees `m4.5f3`, `m4.5f3-fork` and
  `m4.5f3-edg` (all three needed by session 2). `m4.5f3-edg` is still at `fff1fa2f`, with `cerastes-fe` built by a
  hand-configured CMake against the series (`build/override/`) and against the pin (`build/override-pin/`): **session
  2 moves it to the branch's tip and runs `CERASTES_EDG_SRC=<the fork worktree> scripts/bootstrap.sh` there before any
  proof against the series (F4).** Under `build/m4.5f3/s1/` only `edg-fork/` stays: `stock/` is the stock `cpfe` and
  `cpfe-cp` built from the series' tip `142bd33bd4`; the per-commit binaries `bins/c0..c6` were deleted, so `prove.py`
  needs them rebuilt (its runners are also in `internal/pending/m4.5f3/s1/tools/fork/`). The clone's two stale
  prunable worktree entries (`.tmp/agent-fix252`, `.tmp/agent-pr466-fix5`) are no longer listed (their metadata was
  pruned during the session; their directories were already gone). The older rows' `refs/tmp/e2-s4-frz4` and
  `refs/tmp/f1-s1-freeze` are kept, as before.
- **What session 1 left in the repository:** record 0074; the code and tests of Commits R, 1a and 1; the session's
  reports, briefings, audit reports and the state log under `internal/pending/m4.5f3/s1/`; `internal/notes/m8.md`
  (two entries); the questions settled in session 1 in `internal/questions.md` ("M4.5f3 session 1").

## 2. Owner steps

1. **Merge session 1:** `git -C /home/mborland/Documents/cerastes/cerastes merge --ff-only m4.5f3` on `main` (`main`
   has not moved: a fast-forward), then push `main` when you want it on GitHub.
2. **Start M4.5f3, session 2:** `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3 && claude
   --agent orchestrator --model opus --effort xhigh`, first message `M4.5f3, session 2, from Part B`.
3. **Push the fork when session 2 asks** (after its merge of `cerastes-ghost` into the fork's `cerastes`, before the pin
   moves in session 3): `git -C ~/Documents/compiler push cerastes-verifier cerastes`. That also pushes the box
   session's upstream merge already waiting there. Until then the new pin is fetched from `fork-local`.
4. **Remove the old worktree** (still there at session 1's close): `git -C /home/mborland/Documents/cerastes/cerastes
   worktree remove .claude/worktrees/m4.5f5` (it holds only build products; `main` is still `fff1fa2f`).
5. **Answer the questions in §8** (both fail closed; each has a default).

## 3. The next session's first steps

- **M4.5f3, session 2, from Part B** (the plan's §4): read the plan, this file, record 0074 (all of it: it replaces
  the start-up reading of records 0062, 0069, 0070 and 0067), `internal/pending/m4.5f3/s1/orchestrator-state.md` only
  for the agents' report paths. Part B (sequences over predicates: getters, entry values, loops and measures, item
  10's two instances; F3's flips) and Part P (the ports) as planned, each with its audit.
- **The fork lane in session 2** (a fresh edg-fork from `build/m4.5f3/s1/edg-fork-state.md`, copied to
  `internal/pending/m4.5f3/s1/`): the series is built; left are (1) **measure whether a ghost local of
  `cerastes::seq<T>` (Part X, a class with user-declared constructors) hits the series' refusal of a class type that is
  not trivial (`ec_spec_only_class_type`), and fix that in the series before the merge** (a fix after the pin moves
  costs another pin move); (2) the `.rto` recordings at the tip (`edgy -W` in the container); (3) the two 64-bit
  suites on the box (`internal/notes/side-sessions.md` lines 59 to 125; never beside a box full check); (4) the
  merge of `cerastes-ghost` into the fork's `cerastes` (3-hour box) and its suites; (5) Audit F (90 minutes; the
  attack list in `edg-fork-report-2.md`, "Left for session 2"). Register `ghost` in cerastes (Part E) as `{"ghost",
  "(D)", "r|v|s", RAF_NO_FLAGS}` (the target code `0` is invalid: `ext_intf.rst`); `[GH #?]` stays the tag until you
  file the issues.
- **Later rows:** M4.6 (needs M4.5f3 only; its planning reads `internal/notes/m4.6.md` and §8 below); S13 and S14
  (`internal/notes/s13.md`, `s14.md`), any time after M4.5f3 and before M4.8.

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
  round), Sonnet agents with disjoint files (edg-backend: `src/backend`, `src/driver`, build, `internal/encoding.md`,
  `internal/il-inventory.md`; il-analyst: `src/vir`, `src/viper`, one holder of `lower.cpp` at a time; test-mutator:
  `tests/`, the doc examples, the harness, `scripts/viper_mutate.py`; the lint-owner, a test-mutator instance: the
  lint). M4.5f3 adds an edg-fork agent (an edg-backend instance) for the EDG fork. Only the orchestrator calls the
  advisor. Agents write reports to `build/<session>/<role>-report-<n>.md` too. Replace an agent at about 350k tokens
  of context, from its state file.
- **Questions:** the advisor first; a question that blocks a commit or a part goes to the owner the moment it blocks
  (a push notification, then the dialog); the 15-minute rule above; the rest at the close, each in full: whether it
  is fail closed or unsound first, the facts, every option with its consequence, a recommended default.
- **Tests:** on this workstation or the box, whichever is faster; the plan lists every run; `check.sh` once, after the
  last code change; the box has no job cap from 21:00 to 05:00 UTC (24 jobs outside it); the recipe:
  `internal/pending/m4.5f3/s1/briefings/full-check.md` (a bundle into the lane `~/cerastes-e1e2/base`, `docker run -d
  --init`, `scripts/bootstrap.sh --build-only`, then `CERASTES_LONG=1 scripts/check.sh`); remove the lane's old
  `build/s<n>-check.log` first or judge by the exit file and the log's time; before it, the session's new VIR
  self-test `lc` cases through `run_tests.py --expect-passed <n>`; clean up wherever it ran. **After M4.5f3's pin move
  the box lane needs the fork's commits too** (a bundle as its `fork-local`) until the owner has pushed the fork.
- **The EDG fork** (M4.5f3): edited only in a worktree of `~/Documents/compiler` (the clone's own checkout is the
  owner's); a build against it with `CERASTES_EDG_SRC` only in a cerastes worktree of its own (it rewrites
  `build/env.sh`); the EDG suites on the box by `internal/notes/side-sessions.md` lines 59 to 125, never beside a box
  full check; never rebase or force-push; no upstream merge in M4.5f3 (question 579); the owner pushes.
- **Agents' context:** in M4.5f3 session 1 most agents passed 300k tokens within one part (the il-analyst's A3 474k,
  the fork lane 511k and 543k): brief a fresh instance from the state file for each new part rather than resuming.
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

`internal/notes/m8.md` (the forms M4.5f3's planning sends there: a predicate's value parameter, the three termination
limits and D5, array values, ghost and sequence forms with no consumer), `internal/notes/s14.md` (a walk that keeps
its list or tree; `push_all.c`), `internal/notes/m4.6.md` (strings; a string payload), `internal/notes/m4.8.md` (a
site that covers a payload beside a link leaf), `internal/notes/s12.md` (a `return` inside a loop),
`internal/notes/s13.md` (deeper automatic folds), `internal/notes/s9.md` (the lint's open admissions),
`internal/notes/m5.md` (M5b: the fork's upstream merge and what it changes in cerastes). From M4.5f3 session 1
(`internal/notes/m8.md`, the new entry; the audits' notes in `internal/pending/m4.5f3/s1/`): a call of
`cerastes_forall` or `cerastes_old_value_` inside a type in code is not reported (unevaluated only; older than record
0074); the lint does not pin a `pf_` application's guard and default (`sq_empty()` in every emitted file; S9's class);
the length row's text names `unsigned long` where the record says `size_t` (cosmetic); `&cerastes_seq_at(…)` is
refused with different tags in C and C++ (both fail closed). Cosmetic, not taken by M4.5f5: a literal `NULL`
argument's map text reads "the whole allocation `NULL->rec` points to"; the lint's message "a second nested instance
(a tree) is not built (record 0070: M8)" now applies to a user's predicate only.

## 6. Process notes

`internal/notes/process.md`. From M4.5f3 session 1: (1) a header macro that names its operand twice (`__typeof__(a)`
in a cast and `a` as an argument) makes every specification call in the operand look like a call in code to the R4a
pass; measure such a header in a temporary build before the record is filed (the advisor's question found it). (2) A
scoped re-read of a fix can find the fix weaker than the code it replaced (the lint's S2 fix skipped any clause with
an `hva_` word): re-read every fix, the lint's too. (3) `scripts/viper_mutate.py` cannot show a part's boundaries
(no polarity, first comparison only): weaken each new row's bounds by one in a twin's kept Viper by hand, with a twin
that sits exactly one past each bound. (4) Agents' contexts fill within one part: a fresh instance per part, briefed
from the state file. (5) A test generator's files are edited by hand once in the tree (the generator is never re-run).

## 7. Acceptance

Each session's acceptance is in its plan; the results of finished sessions are in `internal/status.md`.

## 8. Questions for the owner

1. **How is a zero-terminated string of unknown length encoded (for M4.6's planning)?** **Fail closed either way:**
   strings are not built; every option only decides what M4.6 builds and whether S14 runs before it. **Facts**
   (run on the pinned Silicon in cerastes's emitted style, with no `inhale` and no new axiom:
   `internal/pending/m4.5f3/planning/spike-str.md`): your direction was wands first, and the other front ends'
   way if wands do not work or offer no benefit. **Wands work:** a recursive predicate over the characters with a
   length getter and the wand loop verifies `strlen` in both loop forms, an in-place writer with no user
   invariant, and callers that hold a literal, a range, a substring or a string passed on (two lemma methods,
   written once, convert a range to the predicate and back); it needs the whole wand machinery of S14, a ghost
   cursor for index loops and a conversion before any `s[i]`. **A range with a ghost length works too,** and when
   the encoder supplies the length from a first-zero function over the range the caller holds, it needs no
   annotation at a call, no wand and no lemma, reads `s[i]` directly, and its bodies are today's range-loop rows;
   an in-place writer needs two more invariants from the user. Both cost about the same in time (10.8 s against
   12.3 s for a 32-character literal). What separates them: **a string inside an owned structure** (your own
   example, `CERASTES_OWNING char *name` in a node) nests naturally as the predicate, while the range form needs
   the length stored beside the pointer: a ghost field, which has no place another compiler ignores
   (`syntax.md` §1) and is not built. *Options:* (a) the range with the encoder-supplied length for parameters and
   locals; a string inside a structure stays refused in M4.6 (M8, or a later row): M4.6 needs no wand, S14 stays
   after it (recommended: it is what M4.6's consumers, `strlen`, `memcpy`, `memcmp` and vlibc's `<string.h>`,
   need, with the least new machinery); (b) the predicate with wands for every string: S14 runs before M4.6, and
   M4.6 is larger (the conversion lemmas at every call that holds a range, the ghost cursor); (c) both: the range
   form for parameters and locals and the predicate for a string a structure owns, bridged by the two lemmas: the
   string payload is built in M4.6, at the cost of S14 first and about one more session. *Default if unanswered:*
   (a), decided again at M4.6's planning against its consumers.

2. **Q-s1-1: does the `decreases` line of a LOOP with an instance measure also get the second map row of record 0074
   item 20?** **Fail closed either way:** an unmapped Silicon error ends a run with exit status 3, never a
   verification. **Facts** (probe P91 (c), `internal/pending/m4.5f3/s1/`): at a method, Silicon's error
   `predicateinstance.no.access` ("Accessing predicate instance might fail") stands at the method's `decreases` line
   beside the mapped `termination` at the call, and item 20 maps it (your answer 570); at a loop, four loops made to
   fail the same way each gave one mapped error and no unmapped one: Silicon reads a loop's measure at the loop's head
   with the invariant held, not at a call with the node open. **Options:** (a) the row on a method's line only, a
   loop's as today (recommended: it is the only form with a failing program to test it, invariant 2); (b) a row on a
   loop's line too, with no must-fail test (a `.vpr` pin made by hand). *Default if unanswered:* (a), built in Part M
   (session 4).
