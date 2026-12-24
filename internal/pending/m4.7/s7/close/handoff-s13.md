# Handoff after M4.7 session 6 and S13 (2026-12-24, UTC): S13 is built, its full check is owed as the joint one with M4.7 and S17 (cerastes closes every node a function opened and opens a node reached through links), on the branch `s13`; M4.7: the full check runs in parallel; question 738 and three holes of its kind are closed, a fourth (824, unsound) is session 7's first part; arguments beside a list and tables in callback types; two lists in one contract; next: M4.7 session 7 (a list built in a loop)

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner
questions). Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**This version is written on the branch `s13`** (which holds `main` as of `0becf236`); M4.7's session 7 writes its own on `m4.7`: whoever merges second keeps both sides' news. M5b's fork half is done (its session 3, 2026-12-24, documents of `main`); its pin move comes after M4.7's session 8 (§3).

**What session 6 gives a user:**
- **A wrong verification closed** (738, unsound; and 821, 823, 827, found beside it): a `static` local that this file hands out is refused where a function of another file could return it as something else. The way out is a file-scope variable. One neighbour is closed in session 7: 824 (§5).
- **`push(&head, -1)`, `f(list, i - 1)`, `f(list, p->value)`, `f(list, a[i])`, `nodes_dispose(n->next)`:** an argument beside a list may be a value that is only read (no call, no address, no pointer arithmetic; the page has the list).
- **A callback type may take a table of callbacks** (`step_fn *const *table`).
- **Two lists in one contract,** each by value or by reference (`append(&a, &b)`, `swap(&a, &b)`); both may be empty. Over places both are of one predicate.
- **For developers:** `scripts/run_selftests.py` in place of the twelve self-test lines of `check.sh`; the Viper lint in a pool; the times: §1.

**S13 is built (2026-12-24, one session); its full check is owed,** on the branch `s13` (worktree `.claude/worktrees/s13`), which holds `main` as of `0becf236`: §1 "S13", §2 step 3, §8. **The parts of this file on M4.7 are as its session 6 left them;** its session 7 ran the same day and rewrites them on `m4.7`. **S17 is planned** (2026-12-24) and can run at any time: §2 step 3, §3 "S17".

## 1. State

- **Git.** `m4.7` = `main` (`5c0ca056`) + this session's commits (`git log --first-parent 1bce471d..m4.7`): Part S `fa3dcfe7`, `21de9762`, `86a8ba2b`; A `2cd4eb1b`; T `24d3c678`; K `192a661e` to `e2565f05`; tests `ca07ae71`; L `788cb965`; a page fix `ade5b775`. **Not pushed.**
- **The full check:** **all green** at `ade5b775` (Part L's commit and one page fix; after it documents only): clang4, 24 jobs, the long tier in, 2026-12-24, 06:50Z to 09:07Z: **37,525 passed, 0 failed, 12 skipped** (native-ok: clang 7,235, GCC 7,235); the lint 15,534 files clean, the VIR self-test 5,200 passed and 1,597 rejection cases, the token table, the walker oracle, the docs. **2 h 17 min; session 5's took 4 h.** By stage: lint and configuration 1 min, the self-tests 7 min 54 s (68 min before), the tests 1 h 40 min, the Viper lint 2 min, the VIR self-test with its Silicon runs and lint 25 min, the rest 1 min (`internal/pending/m4.7/s6/full-check/check.txt`).
- **The proofs**, commit by commit: no existing program's Viper changed but Part L's 15, each by the one row replacement of record 0076 item 22 (`rowdiff.py`); the wrong programs known to verify through this row's forms all need another file that breaks its contract or declares a type differently: 824, 726, an address handed out without a permission (828), 744, and a function typedef whose table parameter has another element type in the other file (Audit T; `m8.md`).
- **CI:** nothing of this branch has run there; `main`'s first run after S12's push is the one to read, macOS first (`annotation_checks.cpp`, `fixed[]`: if a header of its SDK defines `_Static_assert`, every program that includes it is refused, fail closed). **Pins:** EDG `c8a18a5c47` (on GitHub), Silicon `6b540aa45e`, vlibc `3e4d20f`.
- **The EDG fork:** `cerastes` = `9a224d16f2`, on GitHub: upstream `main` of 2026-12-23 (`6c9d69db9f`), the pin, and every fork rule M5b owed (sessions 1 to 3). EDG's six suites there show upstream's own differences only. **No session pins this tip before M5b's pin move** (`internal/notes/m5b.md`, "Owed by the pin move" 1, 14 and 15: unsound without them). The clone is
  `/home/matt/Documents/cerastes/edg-compiler` (`~/Documents/compiler` links to it; its own checkout is yours); remotes `cerastes-verifier`, `origin` (the fork), `edgcpp` (upstream, push address disabled).
- **vlibc:** five new functions (`abs`, `labs`, `llabs`, `strncpy`, `strncmp`) wait on vlibc's branch `more-functions` (`3d992b4`, worktree `/home/matt/Documents/cerastes/vlibc-more`) and cerastes's branch `vlibc-more` (`1362c7eb`, worktree `.claude/worktrees/vlibc-more`); **the two land together, with the pin move** (your 1028; `internal/notes/m5b.md`, "Owed by the pin move" 19).
- **S13** (branch `s13`): Commit R `6d1f43fe` (record 0073 items 17 and 18), Commit 1 `ef2ed867` (the fold on demand closes every open node), Commit 2 `ef4b2dab` (a node reached through links is opened), Commit 3 `3cc26a41` (record "As built", four tests, one lint rule), then documents and the merge of `main`. **The full check:** owed: the joint one with M4.7 and S17 on the tree M4.7's session merges (your 1213). S13's own was stopped at 19:49Z on your word: the first six stages and 12,753 test lines passed, none failed, no `own_*` test reached; what stands in for it until then: `internal/status.md`.
  What a user gets: rotations, a swap of two nodes, `n->next->value = 3`, `s->head->value`, `free(t->left)`, `switch (n->value)` with nothing written but the contracts. What it leaves: `m8.md` and `m4.8.md`, "From S13 session 1". Reports, probes and tools: `internal/pending/s13/s1/` (`tools/unnest.py`: the inverse transform; `tools/fullcheck.sh`: a full check on clang4 by one command; `tools/oldpc.sh`: a test run on the old computer).
  Kept for a red joint check: the worktree `s13` with its build. Nothing of S13 is left on clang4 or the old computer.
- **Machines.** M4.7 keeps `~/cerastes-m4.7/base` on clang4 (7.4 GB, at `ade5b775`, built) for sessions 7 and 8; nothing of session 6 runs or lies anywhere else. M5b keeps the worktrees `.claude/worktrees/m5b` and `m5b-fork`, vlibc's functions `vlibc-more`, all for the pin move; nothing on clang4.

## 2. Owner steps

1. **Push `main`** when you like (`m4.7` is in it since 2026-12-24, a fast-forward): `git -C /home/matt/Documents/cerastes/cerastes push origin main`. Session 7 can start before or after it.
2. **828 is answered (a) and built on `m4.7`** (its session 7).
3. **M4.7's session 7 is running** (2026-12-24; do not start it again; its own handoff names session 8). For the record, it was started in the worktree `m4.7`: `claude --agent orchestrator --model opus --effort xhigh`, first message "M4.7 session 7".
   **`s13` reaches `main` with the joined branch** that M4.7's session merges from `m4.7`, `s13` and `s17` and checks once for all three (your decision of 2026-12-24): bring that branch in when its check is green, not `s13` by itself. For who merges: both sides change `src/vir/lower.cpp`, `vir.cpp`, `check.cpp`, `src/backend/encode.cpp`, `scripts/lint_viper.py`, `src/viper/selftest.cpp` (its case files: S13's is `selftest_cases100.inc`, M4.7's are 95 to 97) and the two
   floors in `scripts/check.sh`: `VIR_CASES_MIN` is 5200 plus both sides' additions (S13: 35), `VIR_REJECTIONS_MIN` 1597 plus both (S13: 8); M4.7's session 7 named 5247 and 1634 for its side, which would make 5282 and 1642: read both files at the merge.
   **S17 is running** (2026-12-24, worktree `s17`; do not start it again). Review its 1304 to 1310 when you like (`internal/questions.md`, "The planning of S17").
4. **Review when you like,** in `internal/questions.md`, "M4.7 session 6": 823, 825 and 827 (settled with the advisor or by an audit; you can reverse 823 with 824), and 808 to 813.
5. **After M4.7's session 8, the planning of M5b's pin move** (your answer 1001), from `internal/notes/m5b.md`: it asks your word for the `expect:` lines of 16 test files and a page example (one is a must-verify that question 744's rule refuses, `tests/memory/fnptr_typedef_repeated.c`), brings 744 and 745, and takes the vlibc branches with it: **please do not merge `more-functions` into vlibc's `main` before** (every worktree's check reads that clone).
   **Two small answers of M5b's are open to change** (1031 and 1032; `internal/questions.md`, "M5b session 3"); review 1033 to 1036 beside them, 1022 to 1026 ("M5b session 2"), 1112 to 1118 ("S12 session 1") and 802 ("M4.7 session 5"). **File** the EDG bugs upstream when you like: `internal/edg_bugs/0024` to `0034`; none blocks cerastes.
6. **Delete when you like:** the branches `q747-main`, `q1020-main`, `q1020-m47` and `mutate-locals` (with its worktree), all in `main` (keep `m4.7`, `m5b`, `vlibc-more` and their worktrees); `s13` and its worktree once `main` holds it; on GitHub `s16-c`, `s16-next`, `s16` if they are still there.
7. **Question numbers:** M4.7 used up to 827 in session 6; M5b has 1037 to 1049 left, S12 1119 to 1149, S13 1213 to 1249.

## 3. The next session's first steps

**First of all: the joint full check of M4.7, S13 and S17** (your 1213): read its commit and its result in M4.7's handoff or `internal/status.md`. S13 closed without a full check of its own; a red `own_*` test, or a red Viper lint over one, is S13's to mend, in the worktree `s13` (kept with its build).

`plan.md`'s order: **M4.7's sessions 7 and 8** (`.claude/plans/m4-7-sessions-6-to-8.md`, §4), M5b's pin move, S14, S15 at any time before M4.8 (each with a planning session first), M4.8, then S10 Security evaluation, the last of M4 (deferred, the owner, 2026-12-24). At any time: S17 Contracts that also run (row 12, planned).

**M4.7 session 7: Part S2** (question 824, unsound: a promised heap block that is this file's `static` local; the plan's §4), **then Parts B1 and B2** (a list built by `push(&head, i)` in a loop; the loop in a function that holds `nodes(*n)`).
- **Start:** the plan's §0: merge `main` if it moved; the build; the frozen base and baseline (`internal/pending/m4.7/s6/tools/baseline.sh`; its tools name session 6's directory: copy and rename). The tools that let four parts be written at once: `sidecut.sh`, `land.sh`, `postland.sh`, `prove.sh`, `testwt.sh`, `devwt.sh`.
- **Part S2 first** (the plan's §4 has its facts, code places and tests): the table of block sites and the survey of the tests, doc examples and VIR self-test cases that change go to the owner before any code; **the 15-minute rule does not cover its flips:** while he reads the list, file item 23 and go on with B1. If the 10-hour point comes first, B2 moves, never S2: a fourth session of the three is likelier now (tell him so at the start).
- **Read beyond the plan's list:** record 0076 items 19, 20 and 22 (B2 leans on "the two lists name the same places"); `internal/pending/m4.7/s6/auditor-report-6.md`, item 12 (a loop that touches `*a` in a two-place function is a false `lifetime`: next to B2's form); S63's generators: `il-analyst-2/s63` there.
- **Then file record 0076 item 23** from the plan's §2 and spike S63 (`internal/pending/m4.7/s6/il-analyst-2-report-2.md`: the table of rows per form, the fixtures, the tests to write), with its open points decided: B2 refuses such a loop in a function that assigns `n` or takes `&n` (his recommendation); the separation row stands at the loop in B1 too; dropping it is killed by no program (a self-test case or a `.vpr` pin); a
  predicate loop that only reads `head` without `nodes(head)` in its invariant was not spiked. Not run by the spike: C++20, `do`, `break`, `continue`, nested loops.
- **Survey the VIR self-test's cases with the flips** (`src/viper/selftest_cases*.inc`), and put any that the plan's lists lack to the owner at the start: twice in session 6 a commit waited for that.
- **The watchdog:** `internal/pending/m4.7/s6/tools/watchdog-m47.sh` (this worktree's provers only; the plan's names one that would kill other sessions'). `tools/static-stages.sh` runs every stage of `check.sh` that needs neither Silicon nor a self-test: run it before the box; name the commit of the box's run, and look that its container is up.
- **Traps:** `run_selftests.py`, and `test_run_tests.py` whole, rebuild `build/`: only under `flock build/m4.7/build.lock`. Session 6's agents held 34 GB in the slice `cerastes-m47s6.slice`: give the session its own name.
- **A full check on a loaded box** can still lose a test to `cerastes verify`'s own 300 s for Silicon: run such a test alone before you look further.

- **Fable's weekly limit** was reached on 2026-12-24 at 05:03Z and resets on December 28 at 03:00 New York time. Session 7's audits of S2, B1 and B2 are Fable's by your answer 807: if session 7 starts earlier, ask first; your word for Opus in its place was for session 6.

**S13: one Fable read of its whole diff is owed before M4.8** (your 1202), on or after December 28, 03:00 New York time, by whichever session then runs: `git diff 76b9c7b7..3cc26a41 -- src scripts include`; where to look first: `internal/notes/m4.8.md`, "From S13 session 1". Its audits so far were Opus's.

**S17 Contracts that also run** (`.claude/plans/s17-contracts-that-also-run.md`; branch `s17`; no build there yet): one session, header, tests and page only, no `src/`. It has a full check of its own on clang4 and waits there for M4.7's and S13's.

**M5b's pin move** (a planning session first, after M4.7's session 8; the last part of M5b in M4's order). It starts from `internal/notes/m5b.md`: "What the pin move changes" (made again on the tree of that day), "Owed by the pin move" 1 to 21, and `internal/pending/m5b/record-drafts.md` (thirteen drafts to file). Its size as seen now: the refusal of `#pragma GCC ivdep`, the reader of the fork's events with its audit, the flags of 744, 745 and commit Q, the flips, the vlibc pin; one session, likely two, with a full check.

## 4. Rules for every session

- **The rules live in three places:** `CLAUDE.md` (invariants, commands, conventions), `plan.md`'s "Session protocol"
  (planning, running and cleanup rules; the consumer rule in M4), `.claude/agents/orchestrator.md` (the execution
  session's standing rules: reading, questions, audits, commits, stopping, cleanup, document budgets).
- **The owner's 15-minute rule (2026-12-09):** "In the future if it's more than 15 minutes waiting on me for an answer
  just proceed with the recommended one and log it": a question that waits on the owner more than 15 minutes gets its
  recommended (fail-closed) answer, built and logged in `internal/questions.md` and the status entry for review; a
  stop with no fail-closed option still waits. **An existing `expect:` line is not covered** (invariant 1): it changes on the
  owner's word only; design so that none has to.
- **Machine limits (owner, 2026-12-06, after the workstation was OOM-killed):** at most **12 concurrent verifier runs
  across all agents together** (a `cerastes verify`, a Silicon JVM, a `run_tests.py` or `viper_mutate.py` worker each
  count); batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`, never a bare `&` loop; the orchestrator gives
  each agent its share in every briefing and watches `pgrep -c java`. **One `run_tests.py` runner at a time.** A
  mutation lane keeps its Viper in a private `--vpr-dir`. **Run every lint with `CERASTES_JOBS=1`.** **No-Silicon
  probes go through the regeneration hook** (`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py`).
  If the desktop dies, resume with `--resume`. **The owner's rule (2026-12-16): "if you kill a run make sure that you
  cleanup everything"**: after any stopped or timed-out run, check `ps` for its z3/java and kill the process group; run
  direct Silicon under `setsid` or GNU `timeout`; budget by memory too (about five `strcmp`-heavy runs at once on 29
  GB). The watchdog in `internal/pending/m4.6/s3/` (`watchdog.sh`) kills orphaned provers: start one per session
  (its argument is its life in seconds: a session that spans days restarts it; session 9's ended unnoticed),
  stop it at the close.
- **The machines since 2026-12-22** (the owner moved the work to a new workstation; this bullet wins over every older number, in
  this file and in the plans): *this workstation* (32 threads, 58 GB, `/home/matt`; read `/home/mborland` as `/home/matt`): at most **20
  concurrent verifier runs across all sessions and agents together, or 10 `strcmp`-heavy ones**. **The count does not bound the memory:** one Silicon JVM may
  take 14.7 GB (a quarter of the RAM), and four of M4.7's at 12 to 14 GB each got this machine an out-of-memory kill on 2026-12-23 at 03:25Z, which took that session
  down: run a batch of large programs inside a memory-limited slice (`internal/pending/m4.7/s5/tools/memrun`: 34 GB for a session, 12 GB a run, no swap; give each session its own slice name). *The old computer*
  (`mborland@192.168.1.167`; 16 threads, 31 GB): it reset under S12's full check on 2026-12-23 at 21:37Z (all cores at 5.0 GHz, 98 to 100 C, no power limit set). The owner then set PL1 to 125 W and Adaptive Boost off, and it passed
  **a full check in 13 h 48 min** (`a2c6abbe`, long tier in, 10 jobs, 24 GB; 2026-12-23, 18:07 to 07:55 EST; mean 72 C, no reset; green after a rerun of three tests killed at the memory cap): **use it for targeted test runs in development** (owner, 2026-12-24; about 60 results a minute at 10 jobs); a full check there only as a fallback, about 14 h, and
  never run `long` beside the normal tests there (together they filled the 24 GB). The lane `~/cerastes-lanes/base`; at most 12 concurrent verifier runs, or 5 heavy, over all workers together. **Workers synchronize among themselves by
  checking its load, as on the box**: `uptime`, `free -g`, `pgrep -c java`, `docker ps` before a run and again a minute into it (the later one backs
  off), a memory limit on every run, a lane of one's own (`~/cerastes-lanes/<session>`). The cause of its resets was not found: compare
  `journalctl --list-boots` around a long run and discard a run that a reset cut. *The box* as before.
- **Pre-approved** (owner): a session may retire or re-expect exactly the rejection pins its plan lists (its "Flips"),
  and no others; a pin whose construct stays rejected keeps its `expect:` line. A new test's `expect:` line may be
  corrected after its first run, each listed in the status entry (question 160).
- **The ensemble:** the orchestrator (Opus at `xhigh`), the soundness-auditor (Fable at `xhigh`, a fresh instance per
  round), Sonnet agents with disjoint files (edg-backend: `src/backend`, `src/driver`, build, `internal/encoding.md`,
  `internal/il-inventory.md`; il-analyst: `src/vir`, `src/viper`, one holder of `lower.cpp` per worktree; test-mutator:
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
  many jobs as memory allows, not just 24, always under `docker run --init --memory <n>g`: S11 filled the box once; 2026-12-19: more than 24 at the weekend if the load is low; 2026-12-23, for S16's one run: "the 64-job check is fine. It's a holiday week so there should be extra bandwidth": ask again for another; session 6 ran 80 of 172 cores (251 GB) and three `strcmp`
  long-tier runs passed 900 s, though they finish within 459 s on a quiet machine and session 5's check at 48 jobs was
  green: the cause is not confirmed; their limit is now 1800 s; S16's check at 64 jobs, load about 290, lost two more that had kept 900 s and finish alone in 157 s and 219 s: §3); the recipe:
  `internal/pending/m4.6/s11/briefings/full-check.md` (a bundle into the session's own lane, never another's; `docker run -d
  --init`, `scripts/bootstrap.sh --build-only`, then `CERASTES_LONG=1 scripts/check.sh`);
  clean up wherever it ran.
- **The EDG fork:** edited only in a worktree of `~/Documents/compiler` (the clone's own checkout is the owner's); a
  build against it with `CERASTES_EDG_SRC` only in a cerastes worktree of its own; the EDG suites on the box by
  `internal/notes/side-sessions.md` lines 59 to 125, never beside a box full check; never rebase or force-push; the
  upstream merge and every fork rule still owed are M5b's (questions 579 and 1000; its plan); the owner pushes; nothing is
  ever pushed or filed upstream. An EDG change in any other session is a stop.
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
- **Differentials** (session 10): run from a tree nobody edits (cut the snapshot first, hold every agent off `tests/`
  until it reports); a check over another session's lane or container never touches it (three sessions shared this
  workstation and the box on 2026-12-21: count the machine limits across sessions). A replaced agent's last report is
  read against the record before its successor starts (session 10's first edg-backend changed a rule as it went). **A frozen build is
  ready when its README is there** (written last), not when its directory is.
- **Worktrees and builds:** each execution session works in its row's worktree, serializes builds with `flock
  build/<row>/build.lock cmake --build build/cmake`, and freezes binaries per proof.
- **Containers** are started with `docker run --init`, named for what they are, and removed at the close unless this
  file names them for the next session.
- **Commits:** local, without asking; no Claude attribution trailer or session line (`CLAUDE.md`); the owner pushes; a
  retired test is deleted in the working tree and its deletion staged only in the commit that lands its feature; a new
  `.inc` under `src/` keeps its `git add -N`, and so does any new source file (`format.sh --check` reads `git ls-files`).
- **The close:** the cleanup on every machine and the document budgets (`.claude/agents/orchestrator.md`, "Closing the
  session"); this file rewritten within 250 lines.

## 5. Known gaps carried

`internal/notes/m8.md` and `m4.8.md` (their last blocks, "From M4.7 session 6", the newest), `s14.md`, `s15.md`, `m4.7.md`, `s12.md`, `s13.md`, `s9.md`, `m5.md`, `m4.5f3.md`. The "Not built" lists with their homes: record 0075's (M4.6), record 0076's (M4.7).
- **Unsound for a program built with clang, found by M5b session 2, no test:** `sizeof(int __attribute__((mode(__QI__))))` is 1 for EDG and gcc and 4 for clang. EDG keeps nothing of an attribute on a type-id, nor in about thirty other places (`[[omp::directive(...)]];`, before `static_assert`, on `(void)`, of a `using`), so cerastes accepts
  each unseen. The fork reports them now; the pin move refuses them (`internal/notes/m5b.md`, "Owed by the pin move" 15).
- **Ghost code and contracts can change real code in ways the front end does not refuse** (`internal/pending/m5b/record-drafts.md` 13; M5b session 3): an instantiation that a contract makes first, an attribute on `struct Y *` before `Y` is defined, a few more. No wrong program is known to verify through them (120 tried): the refusals of templates, of library globals, of a type with a computed template argument (record 0024 item 6) and of packed structures stand in the way. **M5 and M7 lift some of these: a rule is owed first** (`internal/notes/m5b.md`, "Owed by M5" 6 and 8).
- **What question 1020's comparison leans on and does not close:** record 0011 item 4, "What it does not close" and "What it leans on"; two of its failure paths (a signal, the time limit of 300 s) have no test (M4.8).
- **Unsound where another file breaks its contract, stated on the pages:** a `static` local handed out and seen from two files (726); **a function of another file that promises a heap block (`cerastes_owns_block(r)`, an `owning` result) and returns such a local (question 824; your answer: close it, session 7);** an address handed out without a permission that comes back under one (828; 824 and 828 are closed on `m4.7`, not in this tree); a function typedef whose table parameter the two files spell with different element types (Audit T; `m8.md`; with 744 in the pin move). 738 and its three neighbours (821, 823, 827) are closed.
- **An over-refusal of 738's rule** (fail closed; 825; M8): a `static int` counter that nobody hands out, beside a function with a body that returns an `int *` and a declared-only function that returns another object.
- **Termination:** a recursion that closes only through another file (by an earlier call, by name, or through a `const` table with an external name) is not detected (record 0076 items 8 and 10; the page).
- **A typedef of a function pointer declared twice, once over a contract type** (744): the second contract is asked of nobody; the pin move refuses it.
- **Slow or out of memory, fail closed:** many `static` locals beside functions without a body; ten by-reference calls on one list in one function (no answer in 290 s; `internal/pending/m4.7/s5/slow/`; a diagnosis is session 8's).
- **"cerastes bug" (exit 3) on a correct program** (older; `m8.md`, "From M4.7 session 6"): a local array lent to a function while a `static` local of another type is in play.
- **Unsound in principle, stated:** two files can hold one `static` structure (question 726, found by M4.7: the page is M4.7's, the fix
  M6's contract manifest).
- **The two readings of a program** (decisions 0074 item 18 and 0011 item 4; **unsound in principle, no known case**): the refusals rest on a
  table of how the three compilers read and evaluate a text, found by a comparison, the lexers' sources and five audit reads. There is no proof
  that no other difference exists; the lasting fix is a scan of the front end's own tokens (M8).
- **Stated, not refused:** a `__LINE__` formed by pasting; two identical headers with `#pragma once` and one modification time; a build in a GNU
  mode (`-std=gnu23`) or with `-trigraphs`, which is another program than the one verified.
- **Configuration macros off the list** (decision 0011 item 4; unsound in principle, stated): the feature-test and instruction-set macros (your
  answer 672 (ii), M8); indirect macros a language-changing flag redefines through a system header (`CHAR_MIN`, `CHAR_MAX`, `math_errhandling`:
  question 678 (a)); the C++ library's own configuration macros (`_LIBCPP_STD_VER` ...); a system macro's paste fed by a program macro in a system `#if`.
- **Over-refusals a user can meet** (fail closed, on the page): a comment that runs on after `#include <x.h>`; every `__LINE__`; a logging macro
  with the GNU comma that calls another one; a pasting macro of the user's in a condition; `#elifdef` in C++20; characters outside ASCII beyond
  the listed letters; the paste limit of question 680.
- **What S16 leaves** (fail closed; `m8.md`, "From S16"): two arguments that can each cover one result end in the internal check; three calls,
  in one caller, of a function without a body on real cells take two minutes (789); the keeping callee of a lent cell still ends in the internal
  check outside the two built cases.
- **Rule P's homes** (fail closed, M8): a `pure` application mapped to its callee's atoms; the stated forms `n >= 1` and `owns(**pp)`; an ordering
  stated by atoms; a designation through a loaded pointer whose links are tied.
- **Question 668's listed limits** (exit 3, fail closed; record 0075 item 9): a pointer-local copy that is assigned, has its address taken or is
  copied again; a place through a loaded or global pointer; a structure with an array member lent whole; an owned range lent to a `reads_range`
  callee beside another read of the field; a `cerastes_live` site; two places lent in one call with no group; a slow wrong `strcpy` pair.
- **S11's false alarms left with M8** (`m8.md`, "From S11").
- **The lint** (lint layer only; `m4.8.md`): a loop's instance rows can be dropped unseen (Audit L); Audit QL2's D1, D2, N1; two parked tests; the grouping pass (your answer 659); the read chains' range
  arms and the `offset_of == 0` terms (S11); S16's list, first of all: the lint refuses a legal read of a structure's member beside a result that may be an argument's cell (no
  test has one; the narrower rule is saved and is yours to allow, question 795).
- **Part M:** `argv[i]` outside `main` fails `lifetime`; the argument strings are not modelled (581).
- **The checker crashes** on an `ensures` nested about 205 levels deep in an ordinary function.
- **What S12 leaves** (fail closed): a `return` in a loop that reads through a parameter the function assigns is still `permission` at the read (on the page). The lint only (`m4.8.md`, "From S12"): it refuses a plain block with an array of structures that ends in a `return`, `continue` or `break` in a loop with a `return`, and such arrays in
  braced `switch` cases there; it does not read a plain local's scope exit at a `return` outside every loop, nor an array's at a `break` (tests guard both). Silver's loop detector on an edge that leaves one loop and enters another (`m8.md`): one two-loop text would settle it.

- **What S13 leaves** (fail closed; `m8.md`): the two open questions of §8 (1208, 1210); an open deeper node's pointer after a call took the list and gave it back (`permission` at a read, a `lifetime` text at any other use; on the page); more than eight open nodes of a list, four levels of a tree; `termination` after a write into a node folded back in a loop (older, reached by more programs).

## 6. Process notes

`internal/notes/process.md`. From M4.7 session 6 (its block there): [a flip survey reads the VIR self-test too]; [ask of a soundness fix which addresses can still come back under what stays accepted]; [cut commits in side trees, tests as drafts, each part a patch against a named state]; [a front-end flag is evidence for a refusal, not for an acceptance]; [name the commit of a remote run, never `HEAD`, and look that its container runs]. From M4.7 session 5: [a cut of the whole tree takes other agents' half-written files]; [name in a merge's briefing the flag that has two meanings: git merges its readers without a conflict]; [prove a pin move in a tree with its own EDG checkout]; [let the auditor run the lint in progress over its probes]; [run VeriFast on an original before writing what it does]. From M4.6 session 11: test a rule about text against a generated comparison before its code exists, and write it as
what is accepted. From S16: [a rule that drops something on the caller's side needs one question before code: who holds it where the drop's reason
is TRUE? It found the plan's rule unsound]; [an audit of a changed rule must also attack the older readers the rule now leans on: that found a
six-week-old unsound form]; [a new category rule needs the correct program whose callee is right to keep, and the one whose path does not return];
[never export `GIT_INDEX_FILE` around a `git diff` of another tree: new files vanish from it; compare the result with the proved tree]; [a must-fail
test whose error also stands on another path does not pin the row it was written for: after the row is dropped, weaken it too];
[`main`'s handoff can list questions an unmerged branch has settled: read `internal/questions.md` of every live branch first]; [a `cd` into another
worktree in one Bash call moves the whole session there: `git -C` and absolute paths only]; [`main` can move during a session: look at it again before the
close]. From M5b's planning: [a table row added beside a row that a live branch edits makes that branch's merge conflict: write away from its lines]; [ask of each
interface "can its reader decide what the rule needs from what it is given?"]; [cite a line number only after reading it].
From M5b session 2: [before a rule that lists bad forms is built, try whether the two things can simply be compared: 1020]; [`format.sh --check` does not see a file git does not track: `git add -N` first]; [never move a tree under a running self-test]; [a macro that an interface shows to a header is one the program can test]. From M5b session 3: [before a rule is left out because "such a program does not compile", have someone write one that does: the orchestrator's ruling was wrong, the audit showed it]; [compare programs with and without their ghosts at random: it found a real function selected wrongly, which no refusal can see]; [a list of refused forms that grows in every audit round is the sign that two results should be compared instead]; [compare a test's whole output before and after, a pass/fail runner does not see a lost warning]. From S12: [an inverse transform proves that rows only moved, not that the cut is right: the tool must also say which rows may stand in the moved part]; [a rule about scope read from the order of a text is wrong behind a label: attack it with several rows dropped together]; [ask of each row a proof rests on "which test fails if the lowering drops it?"];
[run what a page or a plan says a program reports before writing it]; [rerunning one test empties `build/vpr`: regenerate before the lint stage]; [branches that will each owe a full check after merging one another: join them first and check once].

## 7. Acceptance

S13's, by its plan's §7: the ten approved programs verify in both modes with no written fold; every new kind of row is killed by a test or has its reason (record 0073, "As built (S13)"); the inverse transform is exact; Audits F, FL and U and two re-reads passed; **the full check is not met yet:** §1.
M4.7 session 6's, by its plan's §8: record 0016 item 16 and record 0076 items 19 to 22 filed; Commits K1 to K4, 11, 11b, 12, 13, 14 and `86a8ba2b` (823, 827) landed; S63's report; the full check: §1. The next session's is in the same plan.

## 8. Questions for the owner

**1210. A correct program that verified before S13 is refused now. Leave it to M8, or repair it earlier?** Fails closed; no wrong program is involved. It blocks nothing.
- **The facts.** A new node's link is written only under a flag (`if (have) { n->next = m; }`) and read later as `v = have && n->next->value > 0;`. Then the program writes `CERASTES_UNFOLD` or `CERASTES_FOLD` for **another** list `o` by hand. cerastes now opens `n->next` before the whole statement, without knowing `have`; an unwritten link may hold any address, that of `o` too, so `o` may be open when the written step needs it closed: `permission`, naming `o`. Without a hand-written step nothing
  is reported. No test, example or page has the form; two ways out are tested and on the page (write `n->next = NULL` when the node is made; put the read into an `if` of its own).
- **(a) Leave it to M8 (recommended;** the advisor settled it so, for your review). The page names it.
- **(b) Repair it before M4.8:** the condition in front of the inserted step where it reads plain locals only. New rule text, a new shape for the checker and the lint, an audit round: about half a session.
- Until you answer, (a) stands.

**1208. May the separation check of a record beside its list also stand where only one node can be open?** Fails closed; older than S13. It blocks nothing.
- **The facts.** A function hands back a list and, by a contract of its own, the record that the list's first node owns (`ensures(cerastes_owns_block(s) && cerastes_owns_block(r))`, `return h->rec;`). That is a mistake in the program, and it is never verified; but the report is a "cerastes bug" (exit 3) at a `return` and a false `lifetime` text at a call. Where a function can have two nodes open S13 gives the proper `permission`. With one node open the same check would change the Viper of eight tests (two older than S13: `fnptr_node_payload.c`,
  `fnptr_node_payload_untested.c`) and of four self-test cases. The verdicts should stay (by reading, not run) but for two pins of today's outcome: `own_deep_limit_root_payload_site.c` goes from `lifetime` to `permission`, and one self-test case that expects no such check is turned round.
- **(a) Yes, in S14 (recommended),** which works on the same function: one condition dropped, a new test for the `return`, the two pins changed by your word, a regeneration that may change these programs only.
- **(b) No:** the exit 3 stays, listed in `m8.md`.
- Until you answer, (b) stands as today.

Your answers of 2026-12-24 (820 to 822, 824, 826) are in `internal/questions.md`, "M4.7 session 6"; 824 is session 7's first part.
