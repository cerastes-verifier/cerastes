# Handoff after M4.6 session 2 (2026-12-16): Parts A and B committed (Commits 1 and 2); next: M4.6 session 3 (Part V)

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**M4.6 Chars and strings** (`.claude/plans/m4-6-chars-and-strings.md`, approved 2026-12-15; record 0075 wins over the
plan) builds the string atoms over a range whose length the encoder supplies, string literals and `const` arrays as
read-only storage, vlibc's `<string.h>`, heap `char` buffers, `main(argc, argv)`, three VeriFast ports and the
tutorial chapter "Strings". **Session 2** committed **Part A** (Commit 1, `7f1b1e35`: character cells pinned by tests,
an array initialized from a string literal, item 1's exception F1) and **Part B** (Commit 2, `f6d265da`: the atoms
`cerastes_string` and `cerastes_owns_string`, the term `cerastes_strlen`, the encoder-supplied ghost at a call, the
`str_fz` prelude blocks, the lint's string rules). Three audit rounds (A, B, BL) and four re-reads; five blocking
findings, each fixed and re-read before its commit (Audit A, one: literals from `__DATE__`, `__TIME__`, `__FILE__`,
`__VERSION__` were readable, so a program could verify facts false in the compiled program; Audit BL, three, and its
re-read, one: gaps in the lint, which guards against a lowering bug: a regrouped row, a ghost no binding wrote, dropped
call rows, a regrouped negation in rows NEW-B and NEW-Q). After the fixes no audit found a wrong program that verifies
at either commit. One fail-closed limit is pinned for you (§8: a caller with several two-string calls is slow). **2 of 9 sessions used; the row still expects 9.**

## 1. State

- **Git.** Branch `m4.6` (worktree `.claude/worktrees/m4.6`) = `main` (`7246a705`, pushed) + Commit 1 `7f1b1e35` +
  Commit 2 `f6d265da` + the close. Nothing of session 2 is pushed (§2).
- **CI.** Run 49706477416 (the push of `7246a705`) and run 49650195510 (macOS of `ba090a85`): both green on every job (`profiles`, `macos-27`, `windows-wsl2`, `ubuntu-26.04`); the nightly 49704684345 was cancelled at GitHub's 6 hours (question 176: yours).
- **Pins:** EDG `f6ef17b29e`, Silicon `6b540aa45e`, vlibc `1636715f`, unchanged. vlibc's `main` is `c0b172f` (the side
  session's `<string.h>` drafts; pushed): Part V rewrites them to record 0075 item 14 and moves the pin.
- **The full check** at `f6d265da`: green (`CERASTES_LONG=1`, on the box at 24 jobs, 04:02 to 06:35 New York): 27,296 tests passed, 0
  failed, 12 skipped (as before), native-ok runs clang 5,309 and GCC 5,309; 9,667 headers ok; the harness self-tests OK;
  the Viper lint 11,073 files clean; the VIR self-test 4,474 passed, its lint clean; the token table OK; the walker
  oracle 136 goldens, 0 failed; the docs (547 blocks) clean; `check.sh: all green`.
- **Machines.** The box (`matt@clang4.cpp.al`): no container or process of the session left (the check's
  `m4.6-s2-check` removed), 0 zombies before and after, 392G free; the lane `~/cerastes-e1e2/base` stays, detached at
  `f6d265da` with its build directory, for the next full check. This workstation: no process of the session left; the
  snapshot refs `refs/tmp/m4.6-s2-*` and the 6.2 GB of scratch in `build/m4.6/s2/` deleted (a report, Part B's design
  files and the briefings named by a saved briefing under `build/m4.6/s2/` are now under `internal/pending/m4.6/s2/`;
  the frozen binaries, the regeneration directories and the agents' state files were deleted, not moved); no container
  of the session (two exited containers from October are not the session's); the row's worktree stays.
- **What session 2 left:** record 0075 amended (Part A as built: items 1, 2; Part B as built after item 7, with the
  performance limit); `internal/questions.md` ("M4.6 session 2": 605 to 614, for your review); `internal/notes/m4.6.md`
  ("Session 2": facts for Parts C, H, V); `internal/pending/m4.6/s2/` (the audits, Part B's design, the lint and proof
  reports, the performance reports with the unsplit reproducers and the M1 spike's Viper).

## 2. Owner steps

1. **Merge and push:** on `main`, `git -C /home/mborland/Documents/cerastes/cerastes merge --ff-only m4.6`, then push
   `main`.
2. **Answer §8** (or let its default stand: it is fail closed).
3. **Start M4.6 session 3:** `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6 && claude --agent
   orchestrator --model opus --effort xhigh`, first message `M4.6, session 3, from Part V
   (.claude/plans/m4-6-chars-and-strings.md; internal/handoff.md §3)`.
4. **Review** the ten points session 2 settled without you (`internal/questions.md`, 605 to 614) and the deviations in
   `internal/status.md` (forms refused and homed in M8 that the plan's §1 did not list: a C23 `u8` literal, a C++ raw
   literal, a macro-produced or parenthesized string initializer, a `char8_t` string).
5. **Later in the row, the push order** (the plan's §0): after Part V, vlibc's `main` first, then cerastes with the new
   vlibc pin. The cerastes side of `<string.h>` on macOS is seen only in the CI run after that push.
6. Optional, unchanged from session 1: the worktree `.claude/worktrees/m4.5f3` and the branch `m4.5f3`; the old refs
   `refs/tmp/e2-s4-frz4`, `refs/tmp/f1-s1-freeze` in the main repository (not this row's).

## 3. The next session's first steps

- **CI first:** `gh run list --branch main`: the run of your push (Commits 1 and 2 add tests in both modes; a red macOS
  job on a `char_*` or `str_*` test is Part A's or B's: fix it before the baseline).
- **Read:** the plan's §1, §4 (Part V), §7 to §9; record 0075 (items 12 to 15 closely, and "As built" of items 1 to 7);
  this file; `internal/notes/m4.6.md` "Session 1" (the Part V bullet) and "Session 2"; the vlibc side session's report
  `internal/pending/m4.6/s1/vlibc-side/m4.6-string-report.md`.
- **The baseline** at the branch tip into `build/m4.6/s3/base` (`regen_vpr.py`, the VIR self-test, `rejections.py`,
  `rejtexts.py`): the rejection texts of 11 existing tests quote `include/cerastes.h`'s line numbers, which Part B
  moved; a new baseline absorbs them (Part V adds to the header again).
- **Part V's Step 0, before its own work:** your answer to §8 (default: the spike of a verified prelude method for the
  ghost, `internal/pending/m4.6/s2/il-analyst-b3-report-3.md`, timed on `strcmp`'s callers). Then Part V as the plan's
  §4 and record 0075 items 12 to 15 say: first the lift of question 597 with its own audit round, then V1 (Commit 3)
  and V2 (Commit 4); the vlibc-owner takes vlibc's `main` (`c0b172f`). The handoff's §5 lint note for Part H stands.
- S61's fixtures (b) and (d) enter `tests/viper-smoke/memory/s61_*.vpr` with Parts C and H; (c) with Part V after the
  lift; (e) with Part M. (a) entered with Part B (`s61_a_*.vpr`).

## 4. Rules for every session

- **The rules live in three places:** `CLAUDE.md` (invariants, commands, conventions), `plan.md`'s "Session protocol"
  (planning, running and cleanup rules; the consumer rule in M4), `.claude/agents/orchestrator.md` (the execution
  session's standing rules: reading, questions, audits, commits, stopping, cleanup, document budgets).
- **The owner's 15-minute rule (2026-12-09):** "In the future if it's more than 15 minutes waiting on me for an answer
  just proceed with the recommended one and log it": a question that waits on the owner more than 15 minutes gets its
  recommended (fail-closed) answer, built and logged in `internal/questions.md` and the status entry for review; a
  stop with no fail-closed option still waits.
- **Machine limits (owner, 2026-12-06, after the workstation was OOM-killed):** at most **12 concurrent verifier runs
  across all agents together** (a `cerastes verify`, a Silicon JVM, a `run_tests.py` or `viper_mutate.py` worker each
  count); batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`, never a bare `&` loop; the orchestrator gives
  each agent its share in every briefing and watches `pgrep -c java`. **One `run_tests.py` runner at a time.** A
  mutation lane keeps its Viper in a private `--vpr-dir`. **`scripts/lint_viper.py`'s token check starts up to
  `$CERASTES_JOBS` JVMs: run every lint with `CERASTES_JOBS=1`** (corrected in session 1). **No-Silicon probes go
  through the regeneration hook** (`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py`):
  `CERASTES_JAVA=/bin/false` is ignored by the driver. If the desktop dies, resume with `--resume`.
- **Pre-approved** (owner): a session may retire or re-expect exactly the rejection pins its plan lists (its "Flips"),
  and no others; a pin whose construct stays rejected keeps its `expect:` line. A new test's `expect:` line may be
  corrected after its first run, each listed in the status entry (question 160).
- **The ensemble:** the orchestrator (Opus at `xhigh`), the soundness-auditor (Fable at `xhigh`, a fresh instance per
  round), Sonnet agents with disjoint files (edg-backend: `src/backend`, `src/driver`, build, `internal/encoding.md`,
  `internal/il-inventory.md`; il-analyst: `src/vir`, `src/viper`, one holder of `lower.cpp` at a time; test-mutator:
  `tests/`, the doc examples, the harness, `scripts/viper_mutate.py`; the lint-owner, a test-mutator instance: the
  lint; M4.6's vlibc-owner from Part V). Only the orchestrator calls the advisor. Agents write reports to
  `build/<session>/<role>-report-<n>.md` too. Replace an agent at about 350k tokens of context, from its state file;
  **brief a fresh instance per phase of a large part** (M4.6 session 2: Part B's design agents reached 280k to 430k on
  design alone; the build and proof went to fresh instances). Auditors write their report to a scratch file and hand
  back only the verdict and the blocking list.
- **Questions:** the advisor first; a question that blocks a commit or a part goes to the owner the moment it blocks
  (a push notification, then the dialog); the 15-minute rule above; the rest at the close, each in full: whether it is
  fail closed or unsound first, the facts, every option with its consequence, a recommended default.
- **Tests:** on this workstation or the box, whichever is faster; the plan lists every run; `check.sh` once, after the
  last code change; the box has no job cap from 21:00 to 05:00 UTC (24 jobs outside it); the recipe:
  `internal/pending/m4.6/s1/briefings/full-check.md` (a bundle into the lane `~/cerastes-e1e2/base`, `docker run -d
  --init`, `scripts/bootstrap.sh --build-only`, then `CERASTES_LONG=1 scripts/check.sh`); before it, the session's new
  VIR self-test `lc` cases through `run_tests.py --expect-passed <n>`; clean up wherever it ran.
- **The EDG fork:** edited only in a worktree of `~/Documents/compiler` (the clone's own checkout is the owner's); a
  build against it with `CERASTES_EDG_SRC` only in a cerastes worktree of its own (it rewrites `build/env.sh`); the
  EDG suites on the box by `internal/notes/side-sessions.md` lines 59 to 125, never beside a box full check; never
  rebase or force-push; the upstream merge is M5b's (question 579; `internal/notes/m5.md`); the owner pushes.
- **vlibc:** edited only in its working clone `/home/mborland/Documents/cerastes/vlibc` (the submodule's `local`
  remote), by one owner at a time: from Part V on the plan's vlibc-owner (the side session's work is on `main`,
  `c0b172f`); a build against an unpinned vlibc with `CERASTES_VLIBC_SRC` only in a cerastes worktree of its own
  (`.claude/worktrees/m4.6-vlibc`); commits local and without attribution; the owner pushes vlibc before a cerastes
  commit that pins it (`scripts/vlibc_tree.py check`).
- **Audits and commits by snapshot** (`internal/notes/process.md`): each item's snapshot cut through a temporary
  index, its audit on an audit worktree (`git worktree add --detach`, `third_party/*` and `build/edg`, `build/tools`
  symlinked to the main worktree's, the frozen binaries and a `build/env.sh` pointing at them). A lint audit's oracle
  is the base lint. Audits first, the mutation lane after.
- **Proofs of a reworded refusal:** `rejections.py --base` sees tag and line only; compare the raw outputs of every
  rejection run (`internal/pending/m4.5f5/s4/tools/rejtexts.py`; `internal/notes/process.md`).
- **Worktrees and builds:** each execution session works in its row's worktree, serializes builds with `flock
  build/<row>/build.lock cmake --build build/cmake`, and freezes binaries per proof.
- **Containers** are started with `docker run --init`, named for what they are, and removed at the close unless this
  file names them for the next session.
- **Commits:** local, without asking; no Claude attribution trailer or session line (`CLAUDE.md`); the owner pushes; a
  retired test is deleted in the working tree and its deletion staged only in the commit that lands its feature; a new
  `.inc` under `src/` keeps its `git add -N`.
- **The close:** the cleanup on every machine and the document budgets (`.claude/agents/orchestrator.md`, "Closing the
  session"); this file rewritten within 250 lines.

## 5. Known gaps carried

`internal/notes/m8.md` (its last two blocks), `internal/notes/s14.md`, `internal/notes/s15.md`, `internal/notes/m4.8.md`,
`internal/notes/s12.md`, `internal/notes/s13.md`, `internal/notes/s9.md`, `internal/notes/m5.md`,
`internal/notes/m4.5f3.md`. M4.6's own "Not built" list with its homes is record 0075's (session 2 added: a C23 `u8`
or C++ raw literal, a macro-produced or parenthesized string initializer, `char8_t` strings, all M8).
`internal/notes/m4.6.md` "Session 2" holds what Parts C, H and V must know: Part C needs item 2's written-literal test
at every value site; the lint refuses a string call that shares a full expression with another call (Part V fixes it
first); Part H's lint work; three pre-existing fail-closed findings (a `(void)s;` pointer parameter's `lifetime`
error, `owning(n)`'s double read, EDG's AArch64 signed-`char` entry).

## 6. Process notes

`internal/notes/process.md`. From M4.6 session 2: [a part as large as Part B exhausts an agent's context in design
alone (280k to 430k tokens): brief a fresh instance per phase, design, build, proof, each from the previous one's
files]; [a part can be written in a source-only worktree while the previous part's fix is audited, then ported with
`git apply --3way` after staging the audited files in the index: Part B gained about an hour]; [auditors write their
report to a scratch file and hand back only the verdict: retyping long reports costs the orchestrator's context];
[check a reported wrong verdict yourself before acting: one was a misreading of "accepted"].

## 7. Acceptance

Each session's acceptance is in its plan; the results of finished sessions are in `internal/status.md`. Session 2 met
its acceptance (Commit 2) and session 1's moved one (Commit 1).

## 8. Questions for the owner

1. **A caller with several string calls over the same arrays is slow. Build the fix in Part V's Step 0?**
   **Fail closed:** a timeout never verifies anything; no wrong program is involved.
   - *The facts.* Since Part B, a function that calls a string function twice or three times, each time with two
     strings that live in the same arrays (`eq(x, y)` then `eq(x, x)`), took 212 s to over 900 s in Silicon, where one
     call on one array takes 10 to 20 s and three `my_strlen(x)` calls 22 s (`internal/pending/m4.6/s2/il-analyst-b3-report-2.md`).
     The variants that finish are those without the quantified read permission that the prelude function `str_fz`
     requires, so the cost tracks that function's applications. The tests split such callers into one caller per call,
     so the suite stays fast; a user writing them unsplit would wait minutes or time out.
   - *What was tried.* A prelude **method** in place of the function, with a body that Silicon verifies (nothing
     trusted), took two calls from 496 s to 54 s and three from over 300 s to 104 s, with no slowdown elsewhere
     (`il-analyst-b3-report-3.md`). It is not linear, and it changes record 0075 item 7 (a method, not a function),
     the map id at the call (`call.precondition`), the lint's fixed block, and needs a permission amount where the
     function takes a wildcard (a cell held at exactly that amount would lose its value after the call).
   - *Options.* (a) **Default:** Part V's Step 0 spikes the method on `strcmp`'s callers (the first consumer that writes
     such calls), and builds it with its own audit round only if it brings two-call callers under about 30 s; else the
     limit stays pinned and the tutorial says to split callers. Cost: about half a session inside Part V, which may
     push the row to a tenth session (I will ask the moment that is foreseen). (b) Leave the limit pinned for the row,
     document it in Part D's pages, and home the fix in M8. Cost: none now; users meet the limit. (c) Spend session 3
     on a deeper diagnosis before Part V (Z3 profiling of the remaining cost). Cost: a session.
   - *Recommendation:* (a).
