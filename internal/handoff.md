# Handoff after M4.5f3 session 6 (2026-12-15): Part X (the C++ class `cerastes::seq<T>`) committed; the row M4.5f3 closed (record 0074 accepted); next: the planning of M4.6

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**M4.5f3 (Lemmas and ghost sequences) is done** in six sessions of the planned six (likely seven): record 0074
accepted with its As built section, `plan.md`'s row 4 done. Session 6: the macOS CI fix (`e072cebf`, `26c2991c`);
your answers to question 1 and its widening (`a79d01a1`: a sequence row inside a lemma is reported where it is
written); **Commit 9** (`59ec3976`, Part X: the class `cerastes::seq<T>` with your `subseq(i)`, read into the C
spelling's VIR; Audits X, X2 and its third round: no wrong verification); the row's close. The full check at
`59ec3976` passed on the box (26,522 tests, 0 failed; the long tier). The status entry: `internal/status.md`,
"M4.5f3, session 6".

## 1. State

- **Git.** Branch `m4.5f3` (worktree `.claude/worktrees/m4.5f3`) = `main` (`16862e67`) + `e072cebf`, `26c2991c`,
  `a79d01a1`, `59ec3976`, the close-out commit `8677ad35` and its corrections. **Not on `main`, not pushed** (§2).
- **EDG** pins `f6ef17b29e` (the spec-only series' tip, an ancestor of the fork's pushed `cerastes`, `f60b5cabed`; the
  upstream merge stays M5b's, `internal/notes/m5.md`). The local branch `cerastes-ghost` stays in `~/Documents/compiler`.
- **Machines.** The box `clang4.cpp.al`: the lane `~/cerastes-e1e2/base` at `59ec3976`; the container
  `m4.5f3-s6-check`, the bundle and `refs/tmp/m4.5f3-s6` removed; 0 zombies, 455 GB free; the other containers there
  are not this session's. The workstation: the worktrees `m4.5f3-audit`, `m4.5f3-edg` and `m4.5f3-fork` removed (the
  last two pre-approved at the row's close); the snapshot refs and frozen binaries deleted (`build/m4.5f3/s6` 5.5 MB);
  no process or agent of this session's left; 3 old zombies (gitkraken, speech-dispatcher) are not this session's;
  168 GB free.
- **What session 6 left in the repository:** the commits above; record 0074 accepted (item 12 revised by probes P92
  and P92b and by your `subseq(i)`; item 16's lemma row positions fixed); `internal/questions.md` ("M4.5f3 session 6");
  `internal/notes/` (`m4.5f3.md` "From session 6", `m8.md` "Added at M4.5f3's close", `s14.md`, `m4.6.md`, `m5.md`);
  the session's reports, briefings, audits, state log, mutation results and probes under
  `internal/pending/m4.5f3/s6/`.

## 2. Owner steps

1. **Merge session 6:** `git -C /home/mborland/Documents/cerastes/cerastes merge --ff-only m4.5f3` on `main`, then push
   `main`. **CI:** your push is the first run of the class on Apple clang and the older gcc/clang profiles (every C++20
   `native-ok` run compiles the new header block) and of `a79d01a1`. CI on `16862e67` (session 5's push, run
   49542420085): Ubuntu and Windows passed; macOS failed only `lemma_reject_call_malloc.c` (both modes), which
   `e072cebf` fixes (16,239 passed). The nightly runs time out at GitHub's 6 hours (question 176: yours).
2. **Start the planning of M4.6 Chars and strings** (`plan.md` row 5; `plan.md`'s "Session protocol"; it decides whether
   S14, the wand row, runs before it: `internal/notes/m4.6.md`, `s14.md`).
3. **Review** the questions settled without you (`internal/questions.md`, "M4.5f3 session 6").
4. Optional: two old snapshot refs in the main repository are not this row's (`refs/tmp/e2-s4-frz4`,
   `refs/tmp/f1-s1-freeze`); delete them if nothing of yours needs them.

## 3. The next session's first steps

- **CI first:** read the run your push starts (`gh run list --branch main`); a red Apple clang or GCC job on a
  `.cpp` test that names `cerastes::seq` is the class block's, a fix in `include/cerastes.h` (the header's owner).
- **The planning of M4.6** reads `internal/notes/m4.6.md` (what M4.5f3 built for it: sequences of `char`, a `pure`
  function from a read range to a sequence, ghost locals and lemmas; the string spike), `s14.md` and record 0074's "Not
  built" and listed limits.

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
  round; M4.5f3's rounds all on Fable), Sonnet agents with disjoint files (edg-backend: `src/backend`,
  `src/driver`, build, `internal/encoding.md`, `internal/il-inventory.md`; il-analyst: `src/vir`, `src/viper`, one
  holder of `lower.cpp` at a time; test-mutator: `tests/`, the doc examples, the harness, `scripts/viper_mutate.py`; the
  lint-owner, a test-mutator instance: the lint). A row with fork work adds an edg-fork agent (an edg-backend instance).
  Only the orchestrator calls the advisor. Agents write reports to `build/<session>/<role>-report-<n>.md` too.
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
- **The EDG fork:** edited only in a worktree of `~/Documents/compiler` (the clone's own checkout is the owner's); a
  build against it with `CERASTES_EDG_SRC` only in a cerastes worktree of its own (it rewrites `build/env.sh`); the EDG
  suites on the box by `internal/notes/side-sessions.md` lines 59 to 125, never beside a box full check; never rebase or
  force-push; the upstream merge is M5b's (question 579; `internal/notes/m5.md`); the owner pushes.
- **Agents' context:** in M4.5f3 most agents passed 300k tokens within one part (session 6: 12 instances, 5 past 300k,
  one resumed at 449k for a small task): brief a fresh instance from the state file for each new part or each audit
  round's fixes rather than resuming.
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

`internal/notes/m8.md` (the forms M4.5f3 sends there, "Added at M4.5f3's close"), `internal/notes/s14.md`,
`internal/notes/m4.6.md`, `internal/notes/m4.8.md`, `internal/notes/s12.md`, `internal/notes/s13.md`,
`internal/notes/s9.md` (the lint's open admissions; the rows above a lemma call, G6's redesign), `internal/notes/m5.md`
(M5b: the fork's upstream merge, the B5 option Q, the precise preprocessor rule, the spec-only name rule's order in C,
attribute-declarations the IL does not keep; the class relies on the series' trivial-destructor rule).
**New from session 6** (`internal/notes/m4.5f3.md`, "From session 6"; record 0074 item 12 (f) and item 16): an address
constant in a lemma's code beside a class variable is refused (a listed limit, M8); a sequence row whose operands are
none written inside the lemma is reported at its clause or the lemma's first line; the mutation tool keys a group by the
test's whole guarded row, so twins cannot close another test's group (S9 or M4.8); not determined: whether a use the
lemma walk cannot see sets EDG's address flag; a program that `#define`s `T`, `F` or `count` before `<cerastes.h>`
fails to compile (older than the class). Older: session 5's (a foreign attribute-declaration at file scope accepted;
the reserved `cerastes_` names not enforced for a function or a lowercase macro; the header's C11, C17 and pre-C++20
anchor spellings native-only), session 4's (a lemma with an instance measure unreachable; some lemma calls in loops
over-refused; EDG's #550-D on a lemma local read only in a `check`; repeated errors on one refusal), session 3's and
earlier (`internal/notes/m4.5f3.md`).

## 6. Process notes

`internal/notes/process.md`. Session 6's: [a probe outcome between a plan table's rows goes to a follow-up probe before
any build (P92 to P92b turned a near miss into a literal positive identification); prove "no existing program changes"
also for programs outside the corpus a header change can break (one-letter macros before `<cerastes.h>`); a twin cannot
close another test's mutation group: judge new groups at the row's consequent and write reasons].

## 7. Acceptance

Each session's acceptance is in its plan; the results of finished sessions are in `internal/status.md`.

## 8. Questions for the owner

None open. (Every question of session 6 was answered in the session or settled and logged in `internal/questions.md`.)
