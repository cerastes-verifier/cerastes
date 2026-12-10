# Handoff after the planning of M4.5f3 (2026-12-10) — the plan is approved; the next session is M4.5f3, session 1

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**M4.5f3 (Lemmas and ghost sequences) is planned: `.claude/plans/m4-5f3-lemmas-and-ghost-sequences.md`, six
sessions, likely seven, approved by the owner on 2026-12-10.** The planning was a documents-only session: it
changed nothing in `src/`, `tests/` or `scripts/`. It ran three surveys, spikes on the pinned Silicon and syntax
probes with gcc, clang and today's build (all in a scratch directory), asked the owner eleven questions (570 to
579 and the spikes' permission), and had its drafts attacked by two cold reads. The row builds ghost sequences
(`cerastes_seq(T)` and the C++ class `cerastes::seq<T>`), ghost code inside `[[cerastes::ghost(…)]]` (ghost locals,
lemma functions) on a new EDG fork series with a pin move, the ports `reverse.c` and `sum_full.c`, and the map row
for the unmapped Silicon error at an instance measure. Magic wands became a new flat row, S14.

## 1. State

- **Git.** Branch `m4.5f5` (worktree `.claude/worktrees/m4.5f5`) = `main` + M4.5f5 session 4's commits (`d71dc7db`,
  `9db39a91`, `14e5ad5c`) + this planning's commit. **Not on `main`, not pushed** (§2 step 1).
- **No code changed since the full check of M4.5f5 session 4** (green on the box, long tier, `d71dc7db`: 23,369
  tests passed, 0 failed, 12 skipped). This planning ran no full check (documents only).
- **No wrong program that verifies is known.** Open and NOT fail closed, older than this row, about the Viper lint
  and not a C program: the plain-contract permission hole (home S9, the owner's; `internal/notes/s9.md`).
- **EDG** pins `f0ed5525af`, unchanged. The fork clone `~/Documents/compiler` is on the owner's branch `219`; its
  local `cerastes` (`92cf5497f3`) holds the box session's unpushed upstream merge, which stays M5b's (question 579;
  `internal/notes/m5.md`). **vlibc** `1636715`, **vlibm** `1e6982e`, unchanged.
- **Machines.** The planning reached no other machine. The box's lane `~/cerastes-e1e2/base` is as M4.5f5 session 4
  left it (at `d71dc7db` with its build, kept for the next full check). The workstation's `refs/tmp/e2-s4-frz4` and
  `refs/tmp/f1-s1-freeze` are older rows', kept.
- **What the planning left in the repository:** the plan; `internal/pending/m4.5f3/planning/` (its README lists
  the reports: `ports.md`, `backend.md`, `edg.md`, `spike-seq.md`, `spike-wand.md`, `spike-str.md`, `syntax.md`,
  `cold-read.md`, `cold-read-2.md`, and the spike files under `spikes/`); `internal/notes/s14.md` (new), `m4.6.md`,
  `m4.5f.md`, `m8.md`, `m5.md`; `plan.md`'s rows (M4.5f3 at 6 (7), S13 and S14 added); `internal/questions.md`, the
  block "The planning of M4.5f3".

## 2. Owner steps

1. **Merge the planning and M4.5f5:** `git -C /home/mborland/Documents/cerastes/cerastes merge --ff-only m4.5f5` on
   `main` (`main` has not moved: a fast-forward), then push `main` when you want it on GitHub.
2. **Start M4.5f3, session 1** (the plan's §0): `git -C /home/mborland/Documents/cerastes/cerastes worktree add
   .claude/worktrees/m4.5f3 -b m4.5f3 main`, then `cd
   /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3 && claude --agent orchestrator --model opus
   --effort xhigh`, first message `M4.5f3, session 1, from Step 0
   (.claude/plans/m4-5f3-lemmas-and-ghost-sequences.md)`.
3. **Push the fork when a session asks** (expected at the end of session 2 or the start of session 3, before the
   pin moves): `git -C ~/Documents/compiler push cerastes-verifier cerastes`. That pushes the ghost series (merged
   into `cerastes`) and, with it, the box session's upstream merge that was already waiting for your push. Until
   then the new pin is fetched from `fork-local` and GitHub's CI cannot build it.
4. **Remove the old worktree after step 1:** `git -C /home/mborland/Documents/cerastes/cerastes worktree remove
   .claude/worktrees/m4.5f5`. Its `build/` holds only build products and the sessions' scratch directories; what a
   later session reads is committed under `internal/pending/`. Keep `.claude/worktrees/m4.5f2` until the lint's
   freeze (S9).
5. **Review what the planner settled** (`internal/questions.md`, the last paragraph of "The planning of M4.5f3"):
   the macro names, the braces rule, no mutual recursion among lemmas, the ghost locals' types, the fork's
   name-use rule, the total prelude, `seq_sum` written total, the plan's size (47 KB against the 40 KB budget).
6. **Answer the question in §8** before or at the planning of M4.6 (fail closed; it has a default).

## 3. The next session's first steps

- **M4.5f3, session 1, from Step 0** of the plan: the worktree's submodules and build, the baseline, the probes P91
  and the spikes S60, record 0074 filed from the plan's §2, Commit R (every text that names M4.5f3 gets its real
  home), Part A (sequences without predicates: Commits 1a and 1); beside it the fork lane starts (the probe FP on
  a new branch `cerastes-ghost` from the pin). The plan says what each agent does and what is read at start.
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
  `internal/pending/m4.5f5/s2/full-check.md` (a bundle into the lane `~/cerastes-e1e2/base`, `docker run -d --init`,
  `scripts/bootstrap.sh --build-only`, then `CERASTES_LONG=1 scripts/check.sh`); remove the lane's old
  `build/s<n>-check.log` first or judge by the exit file and the log's time; before it, the session's new VIR
  self-test `lc` cases through `run_tests.py --expect-passed <n>`; clean up wherever it ran. **After M4.5f3's pin
  move the box lane needs the fork's commits too** (a bundle as its `fork-local`) until the owner has pushed the fork.
- **The EDG fork** (M4.5f3): edited only in a worktree of `~/Documents/compiler` (the clone's own checkout is the
  owner's); a build against it with `CERASTES_EDG_SRC` only in a cerastes worktree of its own (it rewrites
  `build/env.sh`); the EDG suites on the box by `internal/notes/side-sessions.md` lines 59 to 125, never beside a box
  full check; never rebase or force-push; no upstream merge in M4.5f3 (question 579); the owner pushes.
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

`internal/notes/m8.md` (the forms M4.5f3's planning sends there: a predicate's value parameter, the three
termination limits and D5, array values, ghost and sequence forms with no consumer), `internal/notes/s14.md` (a walk
that keeps its list or tree; `push_all.c`), `internal/notes/m4.6.md` (strings; a string payload),
`internal/notes/m4.8.md` (a site that covers a payload beside a link leaf), `internal/notes/s12.md` (a `return`
inside a loop), `internal/notes/s13.md` (deeper automatic folds), `internal/notes/s9.md` (the lint's open
admissions), `internal/notes/m5.md` (M5b: the fork's upstream merge and what it changes in cerastes). Cosmetic, not
taken by M4.5f5: a literal `NULL` argument's map text reads "the whole allocation `NULL->rec` points to"; the lint's
message "a second nested instance (a tree) is not built (record 0070: M8)" now applies to a user's predicate only.

## 6. Process notes

`internal/notes/process.md`. From this planning: an agent started while the main session is in plan mode is in plan
mode too and will not write scratch files on a relayed approval (two of three refused; the session ran those spikes
itself): run spikes from a session that is not in plan mode, or have the owner approve the agents directly. A cold
read by a fresh agent found blocking soundness items twice (a rule copied from cerastes's own predicates to a
user's; ghost code whose erasure changes what real code means; an upstream merge that flips existing tests): run
one after every material change of scope, not only once. Check a claim another agent makes about a tool against the
tool (the pin guard's containment rule was confirmed in `scripts/edg_tree.py` before the plan relied on it).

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
