# Handoff after M4.6 session 3 (2026-12-16/17): Commits Q, M, 3 and a CI fix; an unsoundness on `main` fixed (question 624); next: M4.6 session 4 (V2, Commit 4)

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**M4.6 Chars and strings** (`.claude/plans/m4-6-chars-and-strings.md`, approved 2026-12-15; record 0075 wins over the
plan) builds the string atoms, string literals and `const` arrays as read-only storage, vlibc's `<string.h>`, heap
`char` buffers, `main(argc, argv)`, three VeriFast ports and the tutorial chapter "Strings". **Session 3** (restarted
once: the orchestrator died at 14:10 New York when the workstation ran out of memory, below) committed:
- **Commit Q** (`e49cf210`): question 597's lift, a negated `cerastes_forall` as the right operand of `||` in a read
  `pure` function's `ensures` (record 0075 item 14), with five rounds on the Viper lint that guards its rows.
- **Commit M** (`3d170ba3`): **an unsoundness on pushed `main` closed** (question 624, the owner: fix first). A program
  macro expanded inside a system header rewrote what cerastes trusts there: `#define putchar(c) putchar(c); int lie(int
  x) CERASTES_ENSURES(r, r == 1) { return 0; } extern int putchar(c)` before `<stdio.h>` made a wrong program verify.
  Now refused (`program_macro_in_system_file`, decision 0011 item 4), decided from EDG's macro invocation records (a
  configuration option in our build; no EDG change). Audit M and three re-reads; no wrong program verifies.
- **Commit 3** (`91cc5de9`): Part V's V1 (record 0075 items 12 to 14): byte-range library routines, `restrict` on a
  library declaration, vlibc's `<string.h>` at pin `3e4d20f` (pushed by the owner), and the harness's process-group
  kill (the owner's rule after the crash: "if you kill a run make sure that you cleanup everything").
- **Commit CI** (`a76eb7c4`): the macOS failures of CI run 49829029622 (session 2's tests).
**V2 (record 0075 item 15, vlibc's own sources) is built, audited and uncommitted** (§3). **3 of 9 sessions used; a
tenth is now likely** (§8).

## 1. State

- **Git.** Branch `m4.6` (worktree `.claude/worktrees/m4.6`) = `main` (`31ca9b27`, pushed) + session 3's commits + the
  close. Nothing of session 3 is pushed. The worktree also holds V2's uncommitted work (its whole tree is the ref
  `refs/tmp/m4.6-s3-final`; keep it until Commit 4).
- **CI.** Run 49829029622 (the push of `31ca9b27`) failed on `macos-27` only: `char_reject_utf16_init.c` and
  `_utf32_init.c` [c23] (no `<uchar.h>` for C in macOS's SDK) and `str_call_range_owns.c` [c++20] (Silicon past 300 s);
  Commit CI fixes them (a helper header; the slow test to `tests/long/memory`). The nightly 49863520645 was cancelled at
  GitHub's 6 hours (question 176). vlibc's run 49884991589 (the owner's push of `3e4d20f`): Linux green, **both macOS
  jobs never started** ("not acquired by Runner"): macOS untested (§2).
- **Pins:** EDG `f6ef17b29e` and Silicon `6b540aa45e` unchanged; **vlibc `3e4d20f`** (from `1636715f`, at Commit 3;
  vlibc's `main` = `origin/main` = `3e4d20f`). The build sets EDG's `MACRO_INVOCATION_TREE_IN_IL` (Commit M):
  `scripts/bootstrap.sh` must run after a checkout that crosses it (the harness refuses a stale `edg-tree.stamp`).
- **The full check** at `a76eb7c4`: **green** on the box (`CERASTES_LONG=1`, 24 jobs, 2 h 39 min): 27,933 tests passed, 0 failed,
  12 skipped; the VIR self-test 4,487 passed; the lint 11,322 files clean; the long tier ran. Log kept on the box:
  `~/cerastes-e1e2/base/build/m46s3-check.log`.
- **Machines.** This workstation: every process of the session stopped, zombies 0 before and after, no
  container of the session; its worktrees, branch `m4.6-vlibc` and snapshot refs removed except `refs/tmp/m4.6-s3-final`;
  vlibc's branch `m4.6-v` (merged) and the session's `/tmp` files removed; `build/m4.6/s3/` (19 GB of scratch) left
  for the owner's script (§2, step 7). The box: container `m4.6-s3-check`
  removed, nothing of the session running, zombies 0 before and after; the lane `~/cerastes-e1e2/base` kept (at
  `a76eb7c4`, with the check's log).
- **What session 3 left:** records 0075 (items 12 to 14 as built; item 14's 597 block as built; item 15 as designed)
  and 0011 (item 4: the macro channel) amended; `internal/questions.md` 615 to 626; `internal/notes/m4.6.md` "Session 3";
  `internal/pending/m4.6/s3/` (the designs, every audit report, the session's notes for V2).

## 2. Owner steps

1. **The main checkout has two edits that are not the session's** (`/home/mborland/Documents/cerastes/cerastes`):
   `.claude/plans/m4-6-chars-and-strings.md` line 68 cut to `&& c`, and `internal/handoff.md` with your "Follow
   recommendation." (question 615: the session took that default). They make the merge below refuse. Put them aside:
   `git -C /home/mborland/Documents/cerastes/cerastes checkout -- .claude/plans/m4-6-chars-and-strings.md internal/handoff.md`.
2. **Merge and push:** on `main`, `git -C /home/mborland/Documents/cerastes/cerastes merge --ff-only m4.6`, then push
   `main` (vlibc's `main` is already pushed).
3. **vlibc's macOS jobs:** re-run them (`gh run rerun 49884991589 -R cerastes-verifier/vlibc --failed`): the header of
   `3e4d20f` has never been compiled on macOS.
4. **Answer §8** (or let the defaults stand: each is fail closed or a plan count).
5. **Start M4.6 session 4:** `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6 && claude --agent
   orchestrator --model opus --effort xhigh`, first message `M4.6, session 4, from Part V's V2
   (.claude/plans/m4-6-chars-and-strings.md; internal/handoff.md §3)`.
6. **Review** questions 615 to 626 (`internal/questions.md`, "M4.6 session 3"): 617, 623, 624, 625 are your answers;
   615, 616, 618 to 622 and 626 (the macro fix's configuration option is not the EDG stop) were settled without you.
7. **Delete the session's local scratch** (19 GB; the session's own `rm -rf` was refused by the permission check):
   `bash /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/cleanup-s3.sh`. It deletes only
   `build/m4.6/s3/`, one stray state file and itself; what the next session needs is committed under
   `internal/pending/m4.6/s3/`.

## 3. The next session's first steps

- **CI first:** the run of your push (`gh run list --branch main`). New on macOS: vlibc's `<string.h>` through the
  driver (P93 (b)'s parenthesized names), the macro channel over the SDK's headers (its reach survey and the
  classifier's were run on Linux headers only: an existing test refused there by `program_macro_in_system_file` is a
  finding), `ps` without a session column in the harness
  (`test_a_ps_without_a_session_column_has_the_sessions_from_the_kernel` settles it), Commit CI's three files. A red
  job there is fixed first.
- **Read:** the plan's §4 (Part V), record 0075 items 12 to 15 (item 15's "As designed"), decision 0011 item 4's
  sub-item, `internal/notes/m4.6.md` "Session 3", this file.
- **The baseline** at the branch tip into `build/m4.6/s4/base` (bootstrap first: the EDG configuration changed).
- **V2 to Commit 4** (record 0075 item 15). The worktree holds it uncommitted, audited (Audit V2:
  `internal/pending/m4.6/s3/auditor-v2-report.md`; its blocking item was the macro channel, closed by Commit M; its
  should-fix S1, `sizeof` of a byte parameter, is built and re-read, M2). Left: (1) re-read M2's should-fix,
  `byte_param_in_type` answers "not named" by default (function types, array bounds): a fix and a scoped re-read;
  (2) the runs of V2's tests (`tests/vlibc/string_src.c`, 95 s alone; the 28 `string_src_*` twins and Audit V2's S4
  tests under the option; the 4 `sizeof` pins passed); (3) `scripts/test_run_tests.py` in full (V2's classes:
  `VlibcSourceFixtureTests`, the option's allow-list; the worktree's harness holds them, Commit 3 carries a cut without
  them); (4) Commit 4: V2's `src` (`vlibc_source_definition`, `byte_param_in_*`, the option), the macro channel's V2
  block (`src/backend/macro_channel.cpp`, two functions) and decision 0011's two V2 clauses, `check_vlibc_headers.sh`
  (Audit V2 S5), record 0075 item 15 "As built". `refs/tmp/m4.6-s3-final` is the whole tree as the session left it.
- **Then** question 617's spike on the quantified-permission cost of `strcmp`'s callers (time-boxed), then Part C.
- S61's fixtures (b) and (d) enter with Parts C and H, (e) with Part M.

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
  `CERASTES_JAVA=/bin/false` is ignored by the driver. If the desktop dies, resume with `--resume`. **The owner's
  rule (2026-12-16, after the second OOM crash, which orphaned z3 provers caused): "if you kill a run make sure that
  you cleanup everything"**: after any stopped or timed-out run, check `ps` for its z3/java and kill the process group;
  run direct Silicon under `setsid` or GNU `timeout`; budget by memory too (a `strcmp`-heavy Silicon run takes 4 to 5
  GB; about five at once on 29 GB). The harness now kills each tool's session and descendants itself (Commit 3).
  Session 3's watchdog (`build/m4.6/s3/orch-watchdog/watchdog.sh`, kept in `internal/pending/m4.6/s3/`) kills
  orphaned provers: start one per session, stop it at the close.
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
`internal/notes/m4.5f3.md`. M4.6's own "Not built" list with its homes is record 0075's. `internal/notes/m4.6.md`
"Session 2" and "Session 3" hold what later parts must know. From session 3: the lint's listed limits (record 0075
item 14's 597 block: an `&& false` conjunct in a guarded row's antecedent or a framing row; a framing row's places not
checked against the function's `requires`); the macro channel's classifier lacks self-test cases for its stray-quote and
splice branches (re-read M3 S2) and depends on the front end's error #14 for one constructed shape (stated in 0011);
Audit V2's notes N2 (a false `memcmp`/`strcmp` claim not refuted within 300 to 500 s: fail closed) and N8 (vlibc builds
`src/string.c` without `-fno-builtin`, so "calls no platform function" may not hold for compiled code: a vlibc note);
`walker_oracle.py:1921` can orphan a front-end child on a timeout (not a prover).

## 6. Process notes

`internal/notes/process.md`. From M4.6 session 3: [a crash of the orchestrator kills every subagent; the state log, the
agents' state files and the snapshot refs were enough to restart within 30 minutes: keep writing them]; [the cause was
memory: three z3 provers orphaned by `viper_mutate.py`'s timeouts (it killed only the JVM) grew to 15.5 GB beside four
live Silicon runs; the run-count cap does not see orphans]; [an audit re-read of a lint finds the next neighbour each
round (QL, QL2, QL3, QL4): bound each re-read's blocking criterion in its brief (a regression against the base lint, or
a shape on the new rule's own rows) or it does not converge]; [when the owner orders a fix ahead of parts already built,
assemble each commit's tree in a worktree of its own from the audited snapshots (`audit-cm`, `audit-c3`) and prove it
there: Commits M and 3 were cut that way]; [a subagent's claim about a tree's contents can be a misreading of a diff:
check it before acting].

## 7. Acceptance

Each session's acceptance is in its plan; the results of finished sessions are in `internal/status.md`. Session 3's
was Commits 3 and 4: Commit 3 is made (with Q, M and CI); Commit 4 moves to session 4.

## 8. Questions for the owner

1. **The row's session count: a tenth session is now likely. Accept it?** Not a soundness matter.
   - *The facts.* 3 of the planned 8 (likely 9) sessions are used. Session 3 did not reach Commit 4: the macro-channel
     fix you ordered first (question 624) and five rounds on the lint took its second half. Left: V2's commit, question
     617's spike on `strcmp`'s quantified-permission cost, Parts C (two commits), P, H, M and D.
   - *Options.* (a) **Default:** accept ten; session 4 is V2 and the spike, then the plan's sessions 4 to 7 shift by one.
     (b) Drop the spike to M8 and keep nine. (c) Re-plan the rest.
   - *Recommendation:* (a).
2. **Verified text read with the front end's system-header leniency.** **Not shown unsound** (no wrong verdict was
   found), but four constructs the driver promotes to errors because "verifying would silently prove another program"
   reach the encoder.
   - *The facts* (Audit V2 S3, `internal/pending/m4.6/s3/auditor-v2-report.md` section 10). A file of the program's
     included as `#include <../../<path>/user.h>` through a system include directory is flagged a system file by the
     front end, which then drops its errors #1162 (an initializer with too many elements), #1422 (a multi-character
     constant), #138 and #1828, while cerastes verifies the file as the program's own (by path). On `main` since the
     path rule. GCC and Clang compile the first three with a warning and the same truncation.
   - *Options.* (a) **Default:** session 4 refuses a verified file that the front end reached as a system file (fail
     closed; vlibc's own sources keep their checked route, `check_vlibc_headers.sh`), with tests and a scoped audit.
     (b) Leave it listed for M8.
   - *Recommendation:* (a).
