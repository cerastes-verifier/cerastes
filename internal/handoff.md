# Handoff after M4.6 session 7 (2026-12-19): Part M (Commit 9), question 657's fix, the lint's grouping (654), the PR tier in parts (656); macOS CI red on `<string.h>` (fortify); next: M4.6 session 8 (the macOS fix first, then Part D and the row's close)

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**M4.6 Chars and strings** (`.claude/plans/m4-6-chars-and-strings.md`, approved 2026-12-15; record 0075 wins over the
plan) builds the string atoms, string literals and `const` arrays as read-only storage, vlibc's `<string.h>`, heap
`char` buffers, `main(argc, argv)`, three VeriFast ports and the tutorial chapter "Strings". **Session 7** committed,
on the branch `m4.6`:
- `98316ff2`: the push and pull-request jobs in parts (your answer 656; decision 0016 item 15): each reference profile
  runs `static` and `tests-1-of-4` to `tests-4-of-4` with `CERASTES_CHECK_BASE` set; Windows one job; 11 jobs a push.
- `2b679a72`: the lint compares trusted rows with their grouping (your answer 654). **It landed over Audit G's BLOCKING
  verdict, which was against the claim "closed", not the code:** the change is a strict tightening and closes the three
  families and the views, but its wider pass still accepts some regrouped clauses of declared functions' contracts on
  real output (§8 question 1).
- `0ef16977`, **Commit 9** (Part M, record 0075 item 17): `main(int argc, char **argv)` as the entry, `ARGV_LIVE`
  (your 596), the lint rows that pin it; four audit rounds on the code and three on the lint rows.
- `f7524d0b`, **question 657's fix** (your answer (a); record 0075 item 9): a loop over `argv` (or over a parameter's
  place) beside a string literal or a read-only `const` array no longer ends in an internal error.
**7 of 10 sessions used** (question 627: ten accepted). Session 8: the macOS fix, then Part D (Commit 10) and the
row's close, as the plan's §6 has them; if Part D and the close do not fit after the macOS work, a session 9 (the
tenth would be its overflow: a question to you the moment it is foreseen).

## 1. State

- **Git.** Branch `m4.6` (worktree `.claude/worktrees/m4.6`) = `main` (`021d01d2`: your side session's advisor-agent
  commits) + session 7's four commits and the close. Nothing of session 7 is pushed. **The main checkout has an
  uncommitted edit of `internal/handoff.md`** (your "a" answers to session 6's §8, now recorded as questions 654 to
  656): put it aside before the merge (§2 step 1).
- **The full check:** **not completed, stopped on your word** (2026-12-20 about 01:24Z: "If the only failures are
  timeouts just end the session"). The local run (8 jobs) was killed by Claude Code's memory reaper when the long tier
  ran eight `strcmp`-heavy Silicon runs (3,611 passed, 0 failed by then; locally the suite would now take most of a
  day). The box run (`CERASTES_LONG=1`, 64 jobs, `--init` container, from 21:00Z, under a load of 1,750 to 2,800 from
  others' CI) passed its stages before the tests (build, lint, EDG configuration, harness self-test) and was stopped at
  about 75% of the tests (in `tests/scalar`): **22,005 passed, 87 failed, 13 skipped; all 87 failures timeouts** (86
  Silicon at their limits, one front-end at 600 s), none a verdict (log: `internal/pending/m4.6/s7/box-check-partial.log.gz`).
  Not run: the tests after `tests/scalar`, the Viper lint of the tests' output, the VIR self-test and its lint, the token
  table, the walker oracle, the docs (each but the walker oracle ran in this session's proofs on the final code). **The
  last green full check is still session 5's (`dc7d606b`)**; session 8's is the first over sessions 6 and 7: run it on
  the box when its load is low (`uptime`), with as many jobs as memory allows.
- **CI.** Run 50435915072 (your push of `506c145d`): Windows green; Linux cancelled at six hours (the PR tier's single
  job, fixed by `98316ff2`); **macOS red: 18,786 passed, 32 failed**: 29 C23 `<string.h>` runs refused with
  `call_without_contract` on `__builtin___memset_chk`-style calls, 2 C++ `restrict` pins that verify, 1 native GCC build
  (§3, first step). Nightly 50490091122 (the first split run, 12:57Z): `macos-27-static` failed (unread; likely
  the same cause); Windows and two Linux `static` parts green; the rest unread at the close.
- **Pins:** EDG `f6ef17b29e`, Silicon `6b540aa45e`, vlibc `3e4d20f`: unchanged.
- **Machines.** This workstation: no process or container of the session's (the watchdog stopped); worktrees and
  `refs/tmp/m4.6-s7-*` removed; `build/m4.6/s7` (13 GB) and the scratchpad (1.7 GB) deleted after the reports went to
  `internal/pending/m4.6/s7/`; zombies 0 before and after; disk used/free 259/176 GB at the start, 272/163 before the
  cleanup, 259/175 after. The box: container `m4.6-s7-check` (`--init`) removed, no process of ours, the bundle, the
  lane's ref and logs deleted, the lane `~/cerastes-e1e2/base` at `f7524d0b`; zombies 0 after; 346 GB free.
- **What session 7 left:** record 0075 items 9 and 17 amended (with (a) to (f) and the listed limits); decision 0038
  item 9 and decision 0016 item 15 amended; `internal/questions.md` 654 to 658; `internal/notes/m4.6.md` "Session 7";
  `internal/notes/m8.md` "From M4.6 session 7"; `internal/pending/m4.6/s7/` (`ci/`, `g/`, `m/`, `l1/`, `mac/`,
  `status-details.md`, the state log).

## 2. Owner steps

1. **Merge and push:** put the main checkout's edit aside (`git -C /home/mborland/Documents/cerastes/cerastes checkout --
   internal/handoff.md`), then `git -C /home/mborland/Documents/cerastes/cerastes merge --ff-only m4.6`, then push
   `main`. The push is what lets session 8 see the macOS fix's effect (it is checked only on GitHub's macOS runner).
2. **Review** `internal/questions.md` 654 to 658 ("M4.6 session 7").
3. **Answer §8** (or let each default stand).
4. **Start M4.6 session 8:** `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6 && claude --agent
   orchestrator --model opus --effort xhigh`, first message `M4.6, session 8, the macOS fix then Part D
   (.claude/plans/m4-6-chars-and-strings.md §6; internal/handoff.md §3)`.
5. **When you like, a side session: the parallel lint** (§3, last item).

## 3. The next session's first steps

- **CI first:** the run of your push and the nightly 50490091122 (every part's duration; `macos-27-static`'s failure).
- **The macOS fix, before anything else** (a red job is fixed first): read
  `internal/pending/m4.6/s7/mac/edg-backend-mac-report-1.md`. (1) The driver passes no `-D_FORTIFY_SOURCE=0` on any
  platform (record 0075 item 14 and P93 (b) assumed it; P93 ran on Linux only); Apple's `<_types.h>` defines
  `_FORTIFY_SOURCE` 2 by default and `<_string.h>` then includes `<secure/_string.h>` in C, which turns `memcpy`,
  `memset`, `strcpy` into `__builtin___*_chk`. Fix: a macOS-only `-D_FORTIFY_SOURCE=0` in `build_edg_command`
  (`src/driver/verify_main.cpp`, beside `-D__CERASTES__=1`), after record 0075 item 14's amendment (invariant 6); not on
  Linux (`string_reject_fortified.c`, `platform: linux`). (2) The two `string_cxx_reject_user_restrict*.cpp` pins verify
  on macOS: xnu's `<sys/cdefs.h>` empties `__restrict` in C++ (sound: native compilers see the same); §8 question 2.
  (3) `macro_channel_feature_posix.c`'s native GCC C++ build: `_POSIX_C_SOURCE` hides `quick_exit`; §8 question 3. The
  fix is confirmed only by a macOS CI run after your push: land it as its own commit, ask for the push, and read the
  macOS job before the session's close if it finishes in time (else the next session reads it).
- **Then Part D** (the plan's §6: the pages and the tutorial; `internal/notes/m4.6.md` "Session 6" and "Session 7" for
  what each page gains) **and the row's close** (record 0075 accepted with its As built; `plan.md`'s row; the notes; the
  worktree `m4.6-vlibc` removed).
- **The baseline** at the tip into `build/m4.6/s8/base` (`internal/pending/m4.6/s7/m/briefings/edg-backend-base.md`);
  before every commit lint the self-test's Viper and the regenerated corpus; never pass `--help` to the self-test.
- **Side session: the parallel lint** (your request, 2026-12-19). The corpus lint takes about 25 minutes and the lint's
  unit tests about 30, one job each. (1) Measure how the time splits between the token stage and the rules stage. (2)
  The token stage already shards Java processes by `CERASTES_JOBS` (`scripts/viper_tokens/token_check.py`); sessions cap
  it at 1 only by the workstation's memory rule: allow 4 to 8 when no verifier runs are going. (3) The rules stage is a
  sequential loop in `scripts/lint_viper.py`'s `main()` (about line 21803): a process pool over files, problems in
  input order, cross-file state per process; proof: serial and 8-worker output byte-identical over the corpora and
  `scripts/testdata`, then a short read. (4) `scripts/test_lint_viper.py` sharded by class. About 2 to 3 hours.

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
- **Questions:** the advisor first; a question that blocks a commit or a part goes to the owner the moment it blocks;
  the rest at the close, each in full: whether it is fail closed or unsound first, the facts, every option with its
  consequence, a recommended default. **Never the question dialog (`AskUserQuestion`): it blocks the whole session
  until answered** (session 7 lost seven hours to one at 05:43Z while the owner slept). Always, present or away: a push
  notification, the question in text in the session, a 15-minute background timer (`sleep 900` with
  `run_in_background`), work on meanwhile; at the timer, build the recommended fail-closed answer and log it (the owner,
  2026-12-19: "I still like the push notifications ... I just want them to expire after 15 minutes").
- **Tests:** on this workstation or the box, whichever is faster; the plan lists every run; `check.sh` once, after the
  last code change; the box has no job cap from 21:00 to 05:00 UTC (24 jobs outside it) and is shared with others'
  CI (its load reached 1,300 on 2026-12-17/18 and 1,500 to 2,600 on 2026-12-19 from 29 drone containers: choose the
  machine by load, not cores; check `uptime` and `free -g` first; the owner, 2026-12-18: in the uncapped window use as
  many jobs as memory allows, not just 24; 2026-12-19: more than 24 at the weekend if the load is low; session 6 ran 80 of 172 cores (251 GB) and three `strcmp`
  long-tier runs passed 900 s, though they finish within 459 s on a quiet machine and session 5's check at 48 jobs was
  green: the cause is not confirmed; their limit is now 1800 s); the recipe:
  `internal/pending/m4.6/s6/briefings/full-check.md` (a bundle into the lane `~/cerastes-e1e2/base`, `docker run -d
  --init`, `scripts/bootstrap.sh --build-only`, then `CERASTES_LONG=1 scripts/check.sh`);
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

`internal/notes/m8.md` (its last blocks, "From M4.6 session 7" the newest), `internal/notes/s14.md`, `s15.md`, `m4.8.md`,
`s12.md`, `s13.md`, `s9.md`, `m5.md`, `m4.5f3.md`. M4.6's own "Not built" list with its homes is record 0075's.
`internal/notes/m4.6.md` "Session 2" to "Session 7" hold what later parts must know. From session 7 (all fail closed but
the first two; details in `internal/pending/m4.6/s7/status-details.md`):
- **The lint's grouping pass** (`lint_grouping_forms`) still accepts some regrouped clauses of declared functions'
  contracts on real output (§8 question 1): not fail closed at the lint layer (no wrong verdict: the encoder writes the
  right rows).
- **A trusted contract that states a pointer identity is unsound, before and apart from Part M** (§8 question 4).
- **Part M:** a function other than `main` cannot use `argv[i]` (its first use fails `lifetime`): `parse_args(argc,
  argv)` does not verify; the argument strings are not modelled (581); an `ensures` of the entry deeper than the
  encoder's limit is refused with an untrue text (`main_args_reject_ensures_argc_deep.c`: a pre-approved flip for the
  session that fixes it).
- **Question 657's fix** covers formal and entry places only: a place through a loaded pointer or a global pointer
  beside a held group in a loop, and a parameter's place lent to a callee beside a literal, still end in an internal
  check (exit 3); a wrong program's same-field store beside a group prints an internal check beside its error.
- **The checker crashes** on an `ensures` nested about 205 levels deep in an ordinary function (on the tip too).
- **The lint's rule for question 657's snapshots** (Audit L1L's should-fix, `internal/pending/m4.6/s7/l1/`; lint layer
  only: every text it wrongly accepts is refused by Silicon, because a snapshot cannot create permission): a blank line
  in a loop header switches the rule off; the `blank_ok` companion covers one of 14 readers of the blanked view; the
  rule claims a line by its first token (`none`, `write`, a plain `perm` through the formal's copy still admitted, as
  before); `_cap_local_ok` is not tied to the capped dividend; a loop may drop a whole group kind. For the
  parallel-lint side session or M4.8.
- **From session 6, still open:** `internal/pending/m4.6/s6/status-details.md`, "Limits listed" (Audit G's S1 to S3 add
  to its lint items).

## 6. Process notes

`internal/notes/process.md`. From M4.6 session 7: [never the question dialog: it blocks the session until answered,
and it cost seven hours]; [when one lint change holds `lint_viper.py`, build the next lint rules in a private copy of
`scripts/` and port the diff after the first lands]; [two commits from one worktree: cut each from per-path source refs
(`refs/tmp/...`) and a file copy of the record without the later item's paragraph, and grep the commit object for the
later item's names before landing]; [`land.sh`'s index reset drops `git add -N`: re-add new `.inc` files after it];
[lint audits found more blocking holes than code audits: give a new trusted-text rule a full round with escapes];
[a local full check no longer fits a session (8 jobs: most of a day; the long tier overruns memory): use the box].

## 7. Acceptance

Each session's acceptance is in its plan; the results of finished sessions are in `internal/status.md`. Session 8's: the
macOS fix committed and the push asked for; Commit 10 (Part D); record 0075 accepted; the row closed in `plan.md`; the
notes written; or, if the macOS work leaves no room, Part D opens session 9 (reported against ten).

## 8. Questions for the owner

1. **Question 654's remainder: close the lint's grouping pass for declared functions' contracts?** **Not fail closed
   at the lint layer** (no wrong verdict: the encoder writes the right rows), on `m4.6`.
   - *The facts.* Commit G (`2b679a72`) closed the three families session 6 found and the views, and is a strict
     tightening (no text the tip refuses is accepted; 31,266 mutants, 0 regressions). Audit G
     (`internal/pending/m4.6/s7/g/auditor-g-report-1.md`, B1) ran the commit's own rotation class over 32 real
     declared-function files: 44 of 315 rotated clauses accepted (the tip 246), one turning a guarded row into "the result
     is never null" for every result. The pass counts written forms instead of reading each clause's tree.
   - *Options.* (a) **Recommended:** read each bodiless method's clause by `canon_viper`'s tree (or count the composite
     guard as its own form), probe the rotation classes over `base/vpr` and `base/st`, in the parallel-lint side
     session or early in session 8 (about 1 to 2 hours with a full audit round). (b) M4.8 with the lint's other listed
     limits. (c) Leave it.
   - *Recommendation:* (a). *If you say nothing:* (a), in the side session.
2. **The two C++ `restrict` pins that verify on macOS: change their bodies or mark them Linux-only?** Not a soundness
   matter (on macOS the program really has no `restrict`).
   - *The facts.* `tests/vlibc/negative/string_cxx_reject_user_restrict.cpp` and `..._definition.cpp` expect
     `unsupported_type` at L9 for a user's `__restrict`; xnu's `<sys/cdefs.h>` defines `__restrict` as nothing in C++.
   - *Options.* (a) **Recommended:** spell it `__restrict__` in both bodies (no `expect:` change; the Linux verdict should
     stay). (b) `; platform: linux` twins (they need your word).
   - *If you say nothing:* (a).
3. **The native GCC failure of `macro_channel_feature_posix.c` on macOS.** Not a soundness matter.
   - *Options.* (a) **Recommended:** `#define _DARWIN_C_SOURCE 1` after the test's `_POSIX_C_SOURCE` (body only; if the
     macro channel refuses it, guard the `_POSIX_C_SOURCE` define off for C++ on `__APPLE__`). (b) `; platform: linux`.
   - *If you say nothing:* (a).
4. **A trusted contract that states a pointer identity.** **Unsound, independent of Part M** (no wrong verdict found in
   the suite).
   - *The facts.* A user's bodiless declaration such as `bool same(char *a, char *b) CERASTES_ENSURES(r, r == (a ==
     b));` is trusted (decision 0012 item 1), and its `==` is the model's identity with no comparison row (decision 0037
     item 12): it hands the caller equalities the model decides and C does not (`&a + 1 == &b`), and with Part M it can
     hand `main` the equality from which `ARGV_LIVE` of another block follows (Audit M0's note 1; `internal/notes/m8.md`).
   - *Options.* (a) **Recommended:** refuse a pointer `==`/`!=` in a trusted (bodiless) contract's `ensures` unless the
     comparison row's condition is also stated, a small encoder rule with pins, in session 8 after the macOS fix (about
     1 hour with its audit). (b) M4.8. (c) Document it as the user's obligation.
   - *If you say nothing:* (a), fail closed.
