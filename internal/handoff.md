# Handoff after M4.6 session 5 (2026-12-18): Commit 5 (Part C1, string literals) and its self-test fix, questions 633 and 634 built; Part C2 built, audited and parked; next: M4.6 session 6 (Commit 6, then Parts P and H)

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**M4.6 Chars and strings** (`.claude/plans/m4-6-chars-and-strings.md`, approved 2026-12-15; record 0075 wins over the
plan) builds the string atoms, string literals and `const` arrays as read-only storage, vlibc's `<string.h>`, heap
`char` buffers, `main(argc, argv)`, three VeriFast ports and the tutorial chapter "Strings". **Session 5** committed:
- **The macOS harness fix** (`5f4c44b5`): CI run 50163119973's `check (macos-27)` failed in `scripts/test_run_tests.py`
  (one class read `/proc`; two of question 628's tests picked the SDK's libc++ directory, which lies inside another
  system directory). The fix is not yet proven on macOS.
- **Questions 633 and 634** (`96cf3b3e`, your "a" answers; decision 0011 item 4): the driver gives
  `/usr/local/include` to the front end as an ordinary directory, so a header there that your code includes is verified
  as your own (one reached through a system header is still refused); `line_directive_in_verify` walks the front end's
  source-file records, so a linemarker on a quoted header's last line is refused.
- **Commit 5** (`e51c70e7`, Part C1; record 0075 items 8 to 10 with "Amended before C1's code" and "Amended after
  Audit C1"): a string literal read as a value is an object of static storage that no program may write; one block per
  occurrence; the value sites exactly; your own macros' literals accepted (answer 637); `#embed` and the written
  `__has_include`, `__has_include_next`, `__has_embed` refused (answer 642).
- **The self-test fix** (`dc7d606b`): Commit 5's first full check was red at the lint over the VIR self-test's Viper
  (one C1 case passed a literal written as an `owns(*s)` argument, a program the encoder refuses); the case now has the
  shape C reaches (`char *q = "abc"; own(q);`), its expectation unchanged; re-read FIX5 PASS.
- **Part C2** (`const` arrays, record 0075 item 11) is built and audited but **not committed**: the orchestrator's
  context was compacted at 04:54Z, and the session closed at Commit 5 (question 645, the 15-minute rule).
**5 of 10 sessions used** (question 627: ten accepted). Session 6 is Commit 6, then the plan's text for Parts P and H
(Commits 7 and 8), each commit a split point; Parts M and D follow as the plan's §6 has them.

## 1. State

- **Git.** Branch `m4.6` (worktree `.claude/worktrees/m4.6`) = `main` (`1c9b5526`, pushed) + `5f4c44b5`, `96cf3b3e`,
  `e51c70e7`, `dc7d606b` + the close. Nothing of session 5 is pushed. **The worktree also holds C2 uncommitted** (its
  `src`, tests, the `internal/encoding.md` paragraph, `src/viper/selftest_cases69.inc` with `git add -N`); the same
  tree is the snapshot **`refs/tmp/m4.6-s5-c2park`** (`0d5fe6cb`, on `dc7d606b`; delete it after Commit 6).
- **C2 as parked** (`internal/pending/m4.6/s5/status-details.md`, "Part C2, parked"): `src` = frozen/c2c (`c4f4b102`)
  plus `dc7d606b`'s self-test case (`73ad289e`); Audit C2 and re-read C2c PASS, nothing blocking; 463 test runs passed
  on c2c (three twins were added after that run); every old program's Viper identical; rejections 0 mismatches; its
  mutation lane done (`mutation-c2-report.md`). Owed: the lint's read-only rows, their audit, Commit 6.
- **CI.** Run 50163119973 (your push of `1c9b5526`): Linux and Windows green; macOS failed in the harness self-test
  (fixed by `5f4c44b5`), so **none of sessions 3 to 5's tests has run on macOS yet**. The nightly: see §8 question 1.
- **Pins:** EDG `f6ef17b29e`, Silicon `6b540aa45e`, vlibc `3e4d20f`: unchanged.
- **The full check is green at `dc7d606b`** (its third run, question 646: exit 0, 2 h 48 min; 28,670 tests passed, 0
  failed, 12 skipped; the corpus lint 11,624 files clean; the VIR self-test 4,536 and its lint; token table, walker
  oracle, docs; the long tier). At `e51c70e7` it was red at the self-test lint (`lit_param_owned_fail`); the second run,
  at `dc7d606b`, only on five Silicon timeouts, cause not confirmed (all five passed on a rerun; §3, "Timeouts").
- **Machines.** This workstation: `fix5-wt`, the frozen builds and `build/m4.6/s5/` deleted; no container of the
  session's; zombies 0; disk 277 GB used, 157 GB free. The box: `m4.6-s5-check` removed, no other of ours; the bundles,
  ref and logs deleted; the lane `~/cerastes-e1e2/base` at `dc7d606b`; zombies 0. Kept: the c2park ref, the C2 tree.
- **What session 5 left:** records 0075 (items 8 to 11 amended; "Not built") and 0011 (item 4) amended;
  `internal/questions.md` 633 to 646; `internal/notes/m4.6.md` "Session 5"; `internal/pending/m4.6/s5/` (the designs,
  every audit report, the proofs, the mutation reports, the evidence of 633 and 634, C2's lint brief).

## 2. Owner steps

1. **The main checkout has your uncommitted edit** of `internal/handoff.md` (the "a" answers to 633 and 634, logged).
   It makes the merge refuse. Put it aside: `git -C /home/mborland/Documents/cerastes/cerastes checkout --
   internal/handoff.md`.
2. **Merge and push:** on `main`, `git -C /home/mborland/Documents/cerastes/cerastes merge --ff-only m4.6`, then push
   `main`.
3. **Review** questions 633 to 646 (`internal/questions.md`, "M4.6 session 5"): 633 to 638 and 642 are your answers;
   645 and 646 took their recommended answers after 15 minutes; 639 to 641, 643 and 644 were settled by me.
4. **Delete session 3's scratch** if you have not: `bash
   /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/cleanup-s3.sh` (19 GB).
5. **Answer §8** (or let each default stand).
6. **Start M4.6 session 6:** `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6 && claude --agent
   orchestrator --model opus --effort xhigh`, first message `M4.6, session 6, Commit 6 (Part C2), then Parts P and H
   (.claude/plans/m4-6-chars-and-strings.md §5; internal/handoff.md §3)`.

## 3. The next session's first steps

- **CI first:** the run of your push (`gh run list --branch main`). macOS runs sessions 3 to 5's tests for the first
  time, and `5f4c44b5` there first. Watch: the harness self-test (`NothingLeftBehindTests`, `SystemIncludeRouteTests`);
  vlibc's `<string.h>` through the driver; the macro channel over the SDK (an existing test refused there by
  `program_macro_in_system_file` is a finding); `tests/vlibc/string_src.c` (43 s here, predicted 288 s on macOS against
  300 s: if it times out, move it to `tests/long/vlibc` with a `timeout:` header); question 628's and 633's rules over
  the SDK's paths; C1's `lit_*` tests (the 256-byte pair takes 30 to 41 s here). A red job is fixed first. The moved
  `tests/long/memory/forall_not_memcmp_like_no_stop.c` (900 s) runs only in a nightly that finishes (§8 question 1):
  if it times out there, give it a faster seeded fault.
- **Read:** the plan's §5 (Part C: C2's text; Parts P and H), record 0075 item 11 with "Amended before C2's code",
  item 18, `internal/pending/m4.6/s5/status-details.md`, `internal/notes/m4.6.md` "Session 5", this file.
- **Check the parked work:** in the worktree, the uncommitted tree must equal `refs/tmp/m4.6-s5-c2park` (a temporary
  index from `HEAD`, `git add -A src scripts tests internal/encoding.md`, `git write-tree --prefix=src/` =
  `73ad289e...`). Then the baseline at the branch tip (`dc7d606b` plus the close) into `build/m4.6/s6/base`, built from
  a worktree of the tip, not from the session worktree (which holds C2).
- **Commit 6:** build the worktree (C2), freeze it, and prove it against the baseline (every old program's Viper
  identical, rejections, the VIR self-test). Then, in parallel:
  - a lint-owner for the read-only rows (RO1 to RO7, the `ro-*` mutation classes; the brief
    `internal/pending/m4.6/s5/briefings/lint-owner-c3.md`, whose `build/m4.6/s5/` paths are gone: regenerate first);
  - a test-mutator re-running the C2 tests on the freeze.
  Then a bounded lint audit (45 minutes, Audit CL's criterion for the `ro-*` rows), and Commit 6 with the C2 tests,
  `lit_recursion_own_literal_keeps_alarm.c`, the four `s61_b_table*` fixtures, the deletion of
  `array_reject_const_array.c` and the C2 paragraph of `internal/encoding.md`. Cut it from explicit paths.
- **Before every commit, lint the VIR self-test's Viper** (`build/cerastes-vir-selftest <dir>`, then
  `lint_viper.py <dir>/*.vpr`), as `check.sh` does: Commit 5's targeted checks linted only the corpus, and its full
  check was red there.
- **Timeouts** (question 646, `full-check-2-timeouts.txt`; cause not confirmed: the box's `sar -q` load was like the
  green run's). Commit Q's `forall_not_memcmp_like_inverted.c` and `forall_not_or_chain_wrong.c` take 179 and 160 s of
  300 on a quiet box: move them to `tests/long/` or give them faster faults (test-mutator). `array_struct_init_zero.c`
  and `string_memcpy_string_wrong.c` take 52 and 76 s: if either times out again, investigate (Silicon, Z3), not load.
- **Re-read FIX5's two should-fix items** (`internal/pending/m4.6/s5/auditor-fix5-report.md`; fail closed or sound),
  with C1's lane below: (1) question 640's refusal sees only an atom on `*p`: with `owns(s[0])`, `owns(s[1])` or
  `owns(*(s + 1))`, `f("abc")` is accepted and fails `permission`; with `reads(s[1])` it verifies (a read share of an
  existing cell: sound). Settle whether 640 covers these (advisor first), then refuse or pin them. (2) Pin the `owns`
  side in C: `own("abc")` refused, `char *q = "abc"; own(q);` failing `permission`.
- **C1's small mutation lane, owed:** the seven `lit_offset_past_end_*` pins (written after C1's lane) through
  `viper_mutate.py`, to settle `mutation-c1-report.md` §2's claim that the constant-offset bound row cannot be killed
  (the pins show it fires).
- **Then Parts P and H** as the plan's §5 says. A test with `strcmp` over local arrays goes to `tests/long/` at once.
  S61's fixture (d) enters with Part H, (e) with Part M.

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
  mutation lane keeps its Viper in a private `--vpr-dir`. **Run every lint with `CERASTES_JOBS=1`.** **No-Silicon
  probes go through the regeneration hook** (`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py`).
  If the desktop dies, resume with `--resume`. **The owner's rule (2026-12-16): "if you kill a run make sure that you
  cleanup everything"**: after any stopped or timed-out run, check `ps` for its z3/java and kill the process group; run
  direct Silicon under `setsid` or GNU `timeout`; budget by memory too (about five `strcmp`-heavy runs at once on 29
  GB). The watchdog in `internal/pending/m4.6/s3/` (`watchdog.sh`) kills orphaned provers: start one per session,
  stop it at the close.
- **Pre-approved** (owner): a session may retire or re-expect exactly the rejection pins its plan lists (its "Flips"),
  and no others; a pin whose construct stays rejected keeps its `expect:` line. A new test's `expect:` line may be
  corrected after its first run, each listed in the status entry (question 160).
- **The ensemble:** the orchestrator (Opus at `xhigh`), the soundness-auditor (Fable at `xhigh`, a fresh instance per
  round), Sonnet agents with disjoint files (edg-backend: `src/backend`, `src/driver`, build, `internal/encoding.md`,
  `internal/il-inventory.md`; il-analyst: `src/vir`, `src/viper`, one holder of `lower.cpp` at a time; test-mutator:
  `tests/`, the doc examples, the harness, `scripts/viper_mutate.py`; the lint-owner, a test-mutator instance: the
  lint). Only the orchestrator calls the advisor. Agents write reports to `build/<session>/<role>-report-<n>.md` too.
  Replace an agent at about 350k tokens of context, from its state file; brief a fresh instance per phase of a large
  part. Auditors cannot write files: they write their report to a scratch file and hand back its path, the verdict and
  the blocking list. **Give each pin set to one agent** (session 5 asked two test-mutators for the same re-read pins and
  got an exact duplicate).
- **Questions:** the advisor first; a question that blocks a commit or a part goes to the owner the moment it blocks
  (a push notification, then the question, as above); the rest at the close, each in full: whether it is fail closed or
  unsound first, the facts, every option with its consequence, a recommended default.
- **Tests:** on this workstation or the box, whichever is faster; the plan lists every run; `check.sh` once, after the
  last code change; the box has no job cap from 21:00 to 05:00 UTC (24 jobs outside it) and is shared with others'
  CI (its load reached 1,300 on 2026-12-17/18; check `uptime` first); the recipe:
  `internal/pending/m4.6/s1/briefings/full-check.md` (a bundle into the lane `~/cerastes-e1e2/base`, `docker run -d
  --init`, `scripts/bootstrap.sh --build-only`, then `CERASTES_LONG=1 scripts/check.sh`; 2 h 48 min in session 5);
  clean up wherever it ran.
- **The EDG fork:** edited only in a worktree of `~/Documents/compiler` (the clone's own checkout is the owner's); a
  build against it with `CERASTES_EDG_SRC` only in a cerastes worktree of its own; the EDG suites on the box by
  `internal/notes/side-sessions.md` lines 59 to 125, never beside a box full check; never rebase or force-push; the
  upstream merge is M5b's (question 579); the owner pushes. An EDG change in an M4.6 part is a stop (the plan's §9).
- **vlibc:** edited only in its working clone `/home/mborland/Documents/cerastes/vlibc`, by one owner at a time; a
  build against an unpinned vlibc with `CERASTES_VLIBC_SRC` only in a cerastes worktree of its own; commits local and
  without attribution; the owner pushes vlibc before a cerastes commit that pins it (`scripts/vlibc_tree.py check`).
- **Audits and commits by snapshot** (`internal/notes/process.md`): each item's snapshot cut through a temporary
  index, its audit on an audit worktree (`git worktree add --detach`, `third_party/*` and `build/edg`, `build/tools`
  symlinked to the main worktree's, the frozen binaries and a `build/env.sh` pointing at them). A lint audit's oracle
  is the base lint. Audits first, the mutation lane after. A cut script builds the commit object, the assembled tree is
  checked in a detached checkout (`scripts/format.sh --check`, `run_tests.py --check-headers`), then it lands.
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

`internal/notes/m8.md` (its last blocks), `internal/notes/s14.md`, `internal/notes/s15.md`, `internal/notes/m4.8.md`,
`internal/notes/s12.md`, `internal/notes/s13.md`, `internal/notes/s9.md`, `internal/notes/m5.md`,
`internal/notes/m4.5f3.md`. M4.6's own "Not built" list with its homes is record 0075's. `internal/notes/m4.6.md`
"Session 2" to "Session 5" hold what later parts must know. From session 5 (all fail closed but one;
`internal/pending/m4.6/s5/status-details.md`, "Limits listed"):
- **Not fail closed (your answer 642):** `__has_include`, `__has_include_next` and `__has_embed` built by token
  pasting in a verified file are evaluated, so a verdict can depend on which files exist on the verifying machine
  (§8 question 2).
- **Internal errors (exit 3):** a recursive function that holds a literal and lends it to a callee that keeps it
  (home: Commit 6, whose parked row maps it to `permission`); a group kept inside a loop body (M8,
  `internal/notes/m8.md`); C2 only: a pointer local tied to a `const` array passed to a function that holds it (M8).
- **C2 only:** a folded `K[c]` is read only at a single integer constant (home M8).
- **Speed:** long literals are slow (a 256-byte literal: 30 to 41 s; home M8).
- **The front end hangs** on `my_strlen("abc" + 4294967296)` (stock `cpfe` too; not chased, `internal/notes/m8.md`).
- **The lint's listed acceptances:** `ensures false` for a holder's group; a void holder's end run replaced by a
  mapped `assert false`.
- **Older (sessions 3 and 4):** the lint's limits in record 0075 item 14's 597 block; two branches of the macro
  channel's classifier without self-test cases; Audit V2's notes N2 and N8; `walker_oracle.py:1921` can orphan a
  front-end child; question 628's positions in some linemarker shapes; V2's five unevaluated positions;
  `/usr/local/include` is read only through containers (no write access here).

## 6. Process notes

`internal/notes/process.md`. From M4.6 session 4: [a cut script's content guard must match the new item's own tokens
only]; [a should-fix that turns an unknown shape into an internal error needs a reachability probe];
[`viper_mutate.py --rows expected` merges a body's postcondition mutants into a twin's designed error at the return
line: kill them through `--rows all`]; [after a compaction ask the owner whether to finish the parked item (questions
630 and 645): do not assume]. From M4.6 session 5: [an agent's first-draft fix was ported into the main tree before its
final cut: check `main + delta = final` line for line before relying on either]; [build a later part (C2) in the main
worktree while the earlier one (C1) is frozen in a side worktree, and cut the earlier commit from the frozen snapshot's
`src` and explicit test lists, guarded against the later part's files]; [look at `git status` for odd entries at the
worktree's root before a cut: an agent's regeneration once wrote 9,162 files into `./--help`]; [the lint's re-reads
converged in one round each because their briefs bounded the blocking criterion]. **For the owner to confirm:** a
question dialog holds the orchestrator's turn until it is answered, so the 15-minute rule cannot run through it while
the owner is away; session 5 asked questions 645 and 646 in text after a push notification, with a 15-minute timer,
against the orchestrator file's "with `AskUserQuestion`": confirm the text-and-timer form or say the dialog stays.

## 7. Acceptance

Each session's acceptance is in its plan; the results of finished sessions are in `internal/status.md`. The plan's
session numbers moved one later (question 627), and C2 moved to session 6 (question 645): session 6's acceptance is
Commit 6, then Commits 7 and 8 (the plan's text for Parts P and H), each a split point.

## 8. Questions for the owner

1. **The nightly full check has been cancelled at GitHub's six-hour job limit every night since 2026-12-12.** Not a
   soundness matter: a cancelled job reports no result, so it cannot report a false green.
   - *The facts.* Every scheduled run since 49037158884 (2026-12-12) has its Linux and macOS jobs cancelled at
     `timeout-minutes: 360` (`.github/workflows/ci.yml`, line 86), the maximum for GitHub-hosted runners. Windows is
     green. The pull-request tier (`CERASTES_CHECK_BASE`) still finishes on push. The full check with the long tier
     took 2 h 38 min on the box with 24 jobs. So for a week the only full checks have been each session's own run on the
     box or this workstation.
   - *Options.*
     - (a) **Recommended:** split the nightly's test stage into two jobs per platform (for example `tests/long` and the
       tree's halves by directory), each under the limit. This is a workflow change of about an hour, done in a side
       session or at the start of session 6.
     - (b) Drop the long tier from the nightly and keep it in each session's box check.
     - (c) Leave it as it is.
   - *Recommendation:* (a), because a nightly that never finishes hides a macOS-only regression for days. *If you say
     nothing:* (c), since a workflow change is yours to approve.
2. **When should the pasted form of `__has_include` be closed?** **Not fail closed**, on `e51c70e7` and on `main` before
   it (your answer 642 refused the written forms and listed the pasted ones).
   - *The facts.* A macro that builds the operator by pasting tokens (`#define H(x) __has_##x` then
     `#if H(include)("x.bin")`) is evaluated by the front end. A verdict can then depend on whether a file exists on
     the machine that verifies. Nothing in `tests/`, `doc/`, vlibc or `cerastes.h` does this. The fix is a hook in the
     EDG fork where it evaluates the three operators, which refuses them in a verified file. That is an EDG change,
     which the plan's §9 makes a stop for an M4.6 part.
   - *Options.*
     - (a) **Recommended:** a side session on the EDG fork (a small commit with its test, then a pin move and the
       tests' expectations), at any time, about 2 to 3 hours.
     - (b) M8, as listed.
   - *Recommendation:* (a): it is the one open item that is not fail closed. *If you say nothing:* (b).
