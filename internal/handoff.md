# Handoff after the planning of M4.8 (2026-12-29): M4.8 is four flat rows now, and S20, S21 and M4.8's session 1 can all start at once (§2 step 6, §3), **S19 is closed**; S15's session 7 and the C++ library row's session 3 are live; **the full check of `s15` is owed** (§1)
**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04 and 12-28: at most 250 lines and 40 KB; it holds the state, the next session's first steps, the owner's steps and the open owner questions). Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**What the four rows of M4.8 give a user:** the plan's Context (`.claude/plans/m4-8-c-parity-close-out.md`): no crash and no "cerastes bug" on the ordinary programs the notes list, loops that keep what they do not touch, calls that lend in seconds, `check(&s.x < &s.y)` as C has it, status 1 with a note beside the user's own error, `internal/differential.md`.
**S15's session 6** (arrays of structures with a `const` member; what stays refused there): the Memory page, "Structures with const members", and the first lines of `git show 6a648313a2:internal/handoff.md`.
**What the closes of 2026-12-26 to 12-28 told a user** (libstdc++ on Linux, `const` objects, quantifiers over structure members, headers' contracts, what is refused now and what to change): `internal/notes/owner-review.md`, last section, word for word.

## 1. State

- **Live sessions** (looked at 2026-12-29, 19:15 New York; look again): S15's session 7 (worktree `s15`; Part W's Commit 11 was near, then 11L and the row's close) and the C++ library row's session 3 (worktree `cxx-library`). Neither has a commit in this branch. M4.8's four rows: §3.
- **Git.** `origin/main` = `647a0f9f3f` (you pushed on 2026-12-29 at 09:01 New York, vlibc first). Local `main` = `ff9789120b`: M4.5e1f whole (last code commit `df7dc9c3ed`), then documents, the last the session rules of 2026-12-29. **`s15` = `main` and, on top:** the planning of session 6, Commit R6 `6240f3593b` (the record), **Commit 10 `cdf5b315d7`** (the tool), **Commit 10L `12e93700af`** (the lint), `e02a6c4aa1` (four tests), then documents. Nothing of session 6 is in `main`. **Never merge `cxx-library-rule6`** (its audits refused it). **`m4.8` = `6a648313a2` (`s15` after its session 6) and, on top, the planning of M4.8, documents only (`b0d1134c6d`). The branches `s19`, `s20` and `s21` are cut from the commit after it, the one that wrote this hash (`git merge-base m4.8 s19`): the four rows have one base.**
- **The full check of `s15` is OWED** (branch `s15`, last code commit `e02a6c4aa1`): not run. It joins the batch with the C++ library row's session; `main` takes `s15` only when it is green. What ran for `s15`: §7. **Owed by S19** (the row is closed): branch `s19`, last code commit `78b8d24174`, not run; what ran: `internal/status.md`, first entry. The four rows of M4.8 owe theirs as they close: one check of the joined tree, hosted by M4.8's last session (the plan's §6).
- **The last full check:** **green** at `df7dc9c3ed`, `m4.5e1f`'s last code commit, in ten parts on clang4 and this workstation, 3 h 21 min: 47,114 passed, 0 failed, 12 skipped (macOS only), self-test 6,201 cases (`internal/pending/m4.5e1f/s2/full-check.txt`). Only documents after it. Nothing ran on macOS or on GitHub.
- **CI:** the push of 2026-12-29 holds the fix for macOS (`404ac20508`; `main` as pushed before did not build there); its runs were not looked at by this session. Five older macOS failures: §5.
- **Pins:** EDG `9613577df0` (on GitHub), Silicon `6b540aa45e`, vlibc `8034236ed6` (on GitHub since 2026-12-29). A worktree that moves to this tree runs `scripts/bootstrap.sh`: the table of the C++ libraries is made there (g++-16 with libstdc++ 16 and libc++-21-dev).
- **The EDG fork's clone** is `/home/matt/Documents/cerastes/edg-compiler` (`~/Documents/compiler` links to it; its own checkout is yours); remotes `cerastes-verifier`, `origin` (the fork), `edgcpp` (upstream, push address disabled).
- **Machines.** Nothing of this session is left on clang4 or runs here; the check's scripts: `internal/pending/m4.5e1f/s2/check/`. **`/tmp` on this workstation is a memory disk of 30 GB with a limit of 24 GB for our user:** comparisons go under `build/`. At most 20 verifier runs in all sessions together. 86 folders `/tmp/cerastes-readings-*` (0.5 GB) are of drivers that other sessions' tools killed since 12-24: whoever closes last may delete those older than a day. **While the four rows of M4.8 run** (the plan's §2 binds them): a row has 2 small verifier runs in a 12 GB slice here and a lane of its own on clang4 (`~/cerastes-lanes/<row>`, `--memory 40g`, 4 jobs by day) for everything larger; a run that a memory or time limit kills is "not measured", never an outcome.
- **The old computer (192.168.1.167) hard-reset again on 2026-12-27 at 19:54 New York,** a minute into a build of ours, after four idle days, with your power limits set and nothing in its journal: **no session uses it until you say so** (power supply or board first). `~/cerastes-lanes/base` is there, and a partial `~/cerastes-lanes/s18`.
- **A lane beside the critical path was opened on 2026-12-27: MF, formalizations and the oracle** (`plan.md`, section MF; `internal/notes/formalizations.md`). It changes nothing in cerastes's code, tests or pins. Two things a session should know: a cerastes bug found from outside is a numbered file in `internal/cerastes_bugs/` (none yet); and the research left a dated note in `m5.md`, `m6-m7.md`, `m8.md`, `ma.md`, `m4.8.md` and `s10.md`, with its corrections to the references in `references.md` section 14.

## 2. Owner steps

1. **Look at CI's run of your push** of 2026-12-29 (09:01 New York; Actions, the pull-request tier): macOS should build again, and its first run is the only evidence there for the last week's work: bootstrap's table has one row (libc++), `scripts/shim_fingerprint.py` runs there for the first time and may list differences, `--stdlib=libstdc++` is refused. Not pushed: `main`'s one commit of documents since (`ff9789120b`), and `s15`, which waits for the full check (§1).
2. **Not started: the one full check of the two references on GitHub** (your 1705; possible now: the macOS fix is pushed): `gh workflow run CI --ref main -f profiles="macos-27 ubuntu-26.04"`, or tell a session to. 26 jobs, about ten hours (13 macOS jobs, five at a time). **How to read it:** `internal/notes/side-sessions.md`, last section.
3. **The re-run workflow's first use:** the first run of `CI` on `main` in which a job finds no runner should get a second attempt by itself within minutes (Actions, the workflow `Re-run CI`). The run of 2026-12-28 had three jobs without a runner and two real failures and got no second attempt, as the rule says. If a run with a real failure is ever re-run, that is against record 0016 item 19: disable that workflow in the Actions tab and say so.
4. **The stash entry `822300fb1f`** ("Auto stash before checking out origin/main", VS Code, 2026-12-25) is an earlier state of what is committed now: delete it when you like (`git stash list`, then `git stash drop stash@{<its number>}`). Please switch branches only in the main checkout while a session runs.
5. **S15's session 7 is live** (started 2026-12-29); nothing to start there.
6. **To start, all four at once or as you like** (your 2203; none waits for another row, for S15 or for the library row): in four terminals `cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/<row> && claude --agent orchestrator --model opus --effort xhigh`, with `<row>` and the first message: (`s19` is closed); `s20`, `S20 session 1 (.claude/plans/m4-8-c-parity-close-out.md, §4)`; `s21`, `S21 session 1 (.claude/plans/m4-8-c-parity-close-out.md, §5)`; `m4.8`, `M4.8 session 1 (.claude/plans/m4-8-c-parity-close-out.md, §6)`. A new worktree has no build: begin with a full `scripts/bootstrap.sh`. **M4.8's last session** (the join, the one full check, M4's acceptance) is started when S19, S20 and S21 are closed: first message `M4.8, the last session (.claude/plans/m4-8-c-parity-close-out.md, §6)`.
7. **Review when you like: the answers taken without you,** newest first in `internal/notes/owner-review.md`, each in full in `internal/questions.md`. **New from S19: 2226, 2238 to 2240** (fail closed, but for two forms under 2239, which your 2243 (c) closes). **New from the planning of M4.8: 2204 to 2213;** the two to look at are **2211** (the exit row over every cell of a `const` array, yours by S15's session 3, is not built: an input for S10) and **2213** (MA A1 now waits for the close of the last of the four rows). From S15's session 6: **1560** (heap blocks of several structures stay refused), 1561, 1562; from its planning: 1553 to 1559. From M4.5e1f session 2: 1921 to 1925. S18's 1738, 1737 and 1732 stand in the same file.
8. **File** the EDG bugs upstream when you like: `internal/edg_bugs/0024` to `0050` (from 12-28: `0046` and `0047`, a header that is `/dev/null` or cannot be opened, with their branches on the organization's fork; `0048` to `0050`, notes without a fix); none blocks cerastes; and a GCC bug if you like: `internal/pending/s17/gcc-client-check-ice.cpp`.
9. **Delete when you like:** the fork's branch `cerastes-keep-written` in your clone; the branches `q747-main`, `q1020-main`, `q1020-m47` and, with their worktrees, `mutate-locals`, `joined`, `s13`, `s17`, `m4.7`, `s14`, `ci`, `m5b`, `s18`, `m5b-keep-written`, all in `main`; `s15-part-p` (its content is in `main` as `76ce1aea34`: `git branch -D`); `m4.5e3` with its worktree (7 GB of scratch go with it): `git -C /home/matt/Documents/cerastes/cerastes worktree remove --force .claude/worktrees/m4.5e3 && git -C /home/matt/Documents/cerastes/cerastes worktree prune && git -C /home/matt/Documents/cerastes/cerastes branch -d m4.5e3`; `m4.5e3-texts` and `m4.5e1f` with its worktree (both in `main`). Keep `s15` and `cxx-library`. On GitHub `s16-c`, `s16-next`, `s16` if they are still there.
10. **Question numbers:** the older ranges and the two reserved record numbers (0079, 0080: MA): `internal/notes/standing.md`, last item. **M4.8's planning used 2200 to 2213 (2214 to 2219 are free); S19 has 2220 to 2259, S20 2260 to 2299, S21 2300 to 2339, M4.8's sessions 2340 to 2399. Records 0085 (S20), 0086 (S19), 0087 (S21) and 0088 (M4.8) are taken; the next free one is 0089. Self-test files: 119, 120 S19; 121, 122 S20; 123, 124 S21; 125, 126 M4.8 (S15's session 7 has 118).**
11. **The assembly lane MA:** A1 starts after M4.8's close, which is now the close of the last of its four rows (2213), A2 after A1's, A3's planning any time; the commands and what each needs of you: `internal/notes/ma.md`, section 6.

## 3. The next session's first steps

`plan.md`'s order now: the C++ library row's session 3 and S15's session 7 (live), **beside them rows 9 and 14 to 16 (M4.8, S19, S20, S21), all at once**, then S10 Security evaluation, the last of M4: **the holes of record 0076 item 8 from question 832 on, 841 the last, questions 1607 to 1617 and those of 2026-12-27 and 12-28 (2011 to 2043, 1547, 1549) are an input for it.** Done: M4.7 (row 2), S13 (row 6), S14 (row 7), the pin move (row 11), S17 (row 12), S18 (row 13), M5b "keep what was written", M4.5e3, **M4.5e1f**.

**Fable** (your answer 1401): twice a session at most, one read of a record before it is filed and one audit of the riskiest new semantics, both named in the session's plan; every other audit, re-read and checkpoint is Opus, and the Sonnet agents call the Opus agent `counsel` themselves. A Fable call refused for the limit is made by Opus and the same read is owed, named here with its commits.

**M4.8, four rows from one plan** (`.claude/plans/m4-8-c-parity-close-out.md`; every entry's home: `internal/notes/m4.8-triage.md`, section 12; the surveys behind every function and line, and the cold read: `internal/pending/m4.8/planning/`). Each orchestrator reads the plan's Context, §1, §2, its own row's section, §7 and §8. All four start from one commit and merge nothing before the join. **A row's session replaces only the passage under its own name here** (and its line in §1), adds its open questions to §8, and leaves the rest of this file as it is.
- **S19 Repairs at calls** (branch and worktree `s19`; the plan's §3; record 0086; questions 2220 to 2259, used up to 2243). *State: CLOSED on 2026-12-30 after 2 sessions; only the full check is owed (§1).* Commits: 1 `69e4885832` and 1L `9d881c00e4` (the amounts a call lends), 2 `1965ce83ee` (quantifiers at calls and under `||`), 3 `74e82f06a9` (structures by value, conditional arguments, moved pointers), `94cfb7a76a` (tests), `78b8d24174` (the lint of 2 and 3). **For the join:** `internal/notes/s19.md`. **M4.8's last session first builds your 2243 (c)** (not fail-closed: two forms with a dead pointer; the note says where). Your answers: §8.
- **S20 Loop values** (`s20`; §4; record 0085; questions 2260 to 2299): Step 0, record 0085, Part 1 (the crash E1/E18), Part 2 (rules A to C; Audit V is Fable's), Part 3 (the index rule). *State: not started.*
- **S21 Loop owners** (`s21`; §5; record 0087; questions 2300 to 2339): Step 0, record 0087, Part 1 (three internal errors of loops), Part 2 (F3 and F4; Audit O is Fable's), Part 3 (F5). *State: not started.*
- **M4.8 Close-out** (`m4.8`; §6; record 0088; questions 2340 to 2399): session 1: Part P (the order of two members; Audit P is Fable's), Part N (the driver's note with the harness rule), the lanes V, F, M and A. The last session, when the other three rows are closed: the join, texts, pages, lists, the one full check, M4's acceptance. *State: not started.*

**S15's session 7 and the C++ library row's session 3 are live.** Their first steps are in their own branches' handoffs (`git show s15:internal/handoff.md` and `git show cxx-library:internal/handoff.md`, each §3). No row of M4.8 edits their functions (the plan's §2, the table) or merges their branches before the join; the C++ library row's sessions used 2 of 5 (likely 6), S15 6 of 5 (likely 6).

**S17 Contracts that also run** (record 0008, "Amended by S17"; the page "Building annotated code with ordinary compilers"; what it leaves: `internal/notes/m8.md`, "From S17"). A session that adds a macro or a function to `cerastes.h` adds it to `cerastes_run.h` too: `scripts/test_run_contracts.py` fails otherwise. `scripts/run_contracts.py --sweep --level 1` and `--level 2` run every verified program that has a `main` with its contracts on (minutes, no Silicon): **a verified program that stops there is a mistake of that header or a wrong verification**; M4.8 and S10 can use it.

**M5b "keep what was written"** is done and joined (record 0084; `internal/notes/m5b.md`). A new refusal that names record 0084 on another branch's test is that branch's to look at, not an `expect:` line to change.

**MA, the assembly lane** (`plan.md`, "MA"; `internal/notes/ma.md`, its section 6 the text that stood here). Two rules reach the other sessions: every planning of M5 and M6 reads the table of the lane's places in shared files (`ma.md`, section 2, rule 1) and routes around them; a session of the lane closes on its branch and reaches `main` with the next green full check of a joined tree (1803). The lane never moves the EDG pin.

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
  cleanup everything"**: after any stopped or timed-out run, check `ps` for its z3/java and stop them **only through `stopours.sh`** (`internal/pending/s15/s6/tools/`; copy it and set `OURS` to your worktree; it refuses an empty id and every other group. Never `kill` with a value from `pgrep` or `ps`: on 2026-12-29 an empty one ended the owner's desktop and both sessions); run
  direct Silicon under `setsid` or GNU `timeout`; budget by memory too (about five `strcmp`-heavy runs at once on 29
  GB). The watchdog in `internal/pending/m4.6/s3/` (`watchdog.sh`) kills orphaned provers: start one per session
  (its argument is its life in seconds: a session that spans days restarts it; session 9's ended unnoticed),
  stop it at the close.
- **The machines since 2026-12-22** (the owner moved the work to a new workstation; this bullet wins over every older number, in
  this file and in the plans): *this workstation* (32 threads, 58 GB, `/home/matt`; read `/home/mborland` as `/home/matt`): at most **20
  concurrent verifier runs across all sessions and agents together, or 10 `strcmp`-heavy ones**. **The count does not bound the memory:** one Silicon JVM may
  take 14.7 GB (a quarter of the RAM), and four of M4.7's at 12 to 14 GB each got this machine an out-of-memory kill on 2026-12-23 at 03:25Z, which took that session
  down: run a batch of large programs inside a memory-limited slice (`internal/pending/m4.7/s5/tools/memrun`: 34 GB for a session, 12 GB a run, no swap; give each session its own slice name). *The old computer* (**not used since 2026-12-27, §1, until the owner says so**)
  (`mborland@192.168.1.167`; 16 threads, 31 GB): it reset under S12's full check on 2026-12-23 at 21:37Z (all cores at 5.0 GHz, 98 to 100 C, no power limit set). The owner then set PL1 to 125 W and Adaptive Boost off, and it passed
  **a full check in 13 h 48 min** (`a2c6abbe`, long tier in, 10 jobs, 24 GB; 2026-12-23, 18:07 to 07:55 EST; mean 72 C, no reset; green after a rerun of three tests killed at the memory cap): **use it for targeted test runs in development** (owner, 2026-12-24; about 60 results a minute at 10 jobs); a full check there only as a fallback, about 14 h, and
  never run `long` beside the normal tests there (together they filled the 24 GB). The lane `~/cerastes-lanes/base`; at most 12 concurrent verifier runs, or 5 heavy, over all workers together. **Workers synchronize among themselves by
  checking its load, as on the box**: `uptime`, `free -g`, `pgrep -c java`, `docker ps` before a run and again a minute into it (the later one backs
  off), a memory limit on every run, a lane of one's own (`~/cerastes-lanes/<session>`). The cause of its resets was not found: compare
  `journalctl --list-boots` around a long run and discard a run that a reset cut. *The box* as before.
- **Pre-approved** (owner): a session may retire or re-expect exactly the rejection pins its plan lists (its "Flips"),
  and no others; a pin whose construct stays rejected keeps its `expect:` line. A new test's `expect:` line may be
  corrected after its first run, each listed in the status entry (question 160).
- **The ensemble:** the orchestrator (Opus at `xhigh`), the soundness-auditor (a fresh instance per round; Fable for the
  one audit a plan names, `model: opus` on the call for the others: 1401, §3), Sonnet agents with disjoint files (edg-backend: `src/backend`, `src/driver`, build, `internal/encoding.md`,
  `internal/il-inventory.md`; il-analyst: `src/vir`, `src/viper`, one holder of `lower.cpp` per worktree; test-mutator:
  `tests/`, the doc examples, the harness, `scripts/viper_mutate.py`; the lint-owner, a test-mutator instance: the
  lint). Only the orchestrator calls the `advisor` (Fable; where a plan names a call); `counsel` (Opus) is the orchestrator's for checkpoints and questions and the Sonnet agents' own, called by them. Agents write reports to `build/<session>/<role>-report-<n>.md` too.
  Replace an agent at about 350k tokens of context, from its state file; brief a fresh instance per phase of a large
  part. Auditors cannot write files: they write their report to a scratch file and hand back its path, the verdict and
  the blocking list. **Give each pin set to one agent** (session 5 asked two test-mutators for the same re-read pins and
  got an exact duplicate).
- **Questions:** `counsel` first (Opus), an unsound one to the owner at once; a question that blocks a commit or a part goes to the owner the moment it blocks;
  the rest at the close, each in full: whether it is fail closed or unsound first, the facts, every option with its
  consequence, a recommended default. **Never the question dialog (`AskUserQuestion`): it blocks the whole session
  until answered** (session 7 lost seven hours to one at 05:43Z while the owner slept). Always, present or away: a push
  notification, the question in text in the session, a 15-minute background timer (`sleep 900` with
  `run_in_background`), work on meanwhile; at the timer, build the recommended fail-closed answer and log it (the owner,
  2026-12-19: "I still like the push notifications ... I just want them to expire after 15 minutes").
- **Tests:** on this workstation or the box, whichever is faster; the plan lists every run; `check.sh` once for a
  batch of sessions (the owner, 2026-12-29: a session closes with it recorded as owed in §1; `main` takes code only when it
  is green; `.claude/agents/orchestrator.md`); the box has no job cap from 21:00 to 05:00 UTC (24 jobs outside it) and is shared with others'
  CI (its load reached 1,300 on 2026-12-17/18 and 1,500 to 2,600 on 2026-12-19 from 29 drone containers: choose the
  machine by load, not cores; check `uptime` and `free -g` first; the owner, 2026-12-18: in the uncapped window use as
  many jobs as memory allows, not just 24, always under `docker run --init --memory <n>g`: S11 filled the box once; 2026-12-19: more than 24 at the weekend if the load is low; 2026-12-23, for S16's one run: "the 64-job check is fine. It's a holiday week so there should be extra bandwidth": ask again for another; session 6 ran 80 of 172 cores (251 GB) and three `strcmp`
  long-tier runs passed 900 s, though they finish within 459 s on a quiet machine and session 5's check at 48 jobs was
  green: the cause is not confirmed; their limit is now 1800 s; S16's check at 64 jobs, load about 290, lost two more that had kept 900 s and finish alone in 157 s and 219 s: §3); the recipe:
  `internal/pending/m4.6/s11/briefings/full-check.md` (a bundle into the session's own lane, never another's; `docker run -d
  --init`, `scripts/bootstrap.sh --build-only`, then `CERASTES_LONG=1 scripts/check.sh`);
  clean up wherever it ran. **With the long tier: 24 jobs and 160 GB, not 48** (2026-12-25: the harness starts all of `tests/long` at once, 47 JVMs took 139 GiB and z3 23 within three minutes, and two starts were lost to memory kills).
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

- **Open and unsound, of the C++ library row, each on the page or in records 0011 and 0083:** macros that differ between the compilers' own headers or in the way they are written (`#ifdef _SIZE_T_DEFINED`, `INT_MAX` given to a paste; 2040, 2154): built three times and not approved, so nothing of it is in the tree; by 2157 (a) session 3 closes the names and the row's session 5 the rest; the names that `-O` makes macros too (`#ifdef toupper`); an explicit template argument of the library's in a contract (2043; three contrived forms); reserved names that a program defines itself (`__need_NULL`, `__GNUC_PREREQ`; 2130, 2148, 2150); a build with a switch that changes the library's classes (`-D_GLIBCXX_DEBUG`; 2136, session 4). With `-I`: an own `locale.h`, which `<libintl.h>` reads only in an optimized build; gcc's `.gch` files; clang's directory given to g++ (record 0011, last section).
- **On macOS, nightly run of 2026-12-27 (`1d95a36f9e`), read for the first time on 12-28; no session has them:** `register_asm_label_macos.c` and `register_asm_label_unread_body.c` in C (the front end's `unknown register name` where the tests expect our refusal: two `expect:` lines, your word), `pragma_gcc_target.c` in C (a warning more), `s61_c_memcmp_vacuity_fail.vpr` (Silicon over 7,200 s), one self-test of `test_check_parts.py`. The messages: `internal/notes/side-sessions.md`, last section.
- **Open and unsound, on the page** (record 0084): a type argument written out on one of `<cerastes.h>`'s own templates (`cerastes::old<T>(n)`), and three spellings of a library trait in a function pointer's parameter in a contract written twice (2043, answered (a): the C++ library row's session 3); functions of the C library that only one C++ library declares, with `--stdlib=libc++` (2041).

`internal/notes/m8.md` and `m4.8.md` (the newest blocks: "From M4.5e1f session 2", "From M4.5e3 session 5", "From S18 session 2"), `s14.md`, `s15.md`, `m4.7.md`, `s12.md`, `s13.md`, `s9.md`, `m5.md`, `m4.5f3.md`. The "Not built" lists with their homes: record 0075's (M4.6), record 0076's (M4.7).
- **Types of the C++ library that are no class** (question 1617, record 0020 item 6): `std::streamoff`, `std::ios_base::openmode` and three more are now the named library's types; with another library than the success line names, a program can pick another overload.
- **A file rewritten while a run lasts** (0017, 0074 item 18; M8); **a system header that ends in a whole `#pragma GCC ivdep`** binds it to the program's loop (0017; no installed header does); **the chain of a pragma operator's event has no operand** (0074; the gate of 0011 item 4 refuses it; the fork session); **two files that define one structure differently** are each verified (`verifying.adoc`, "The single-unit assumption"); front-end crashes with `noreturn` in odd places, fail closed (`m8.md`, "From M5b's pin move"); `cerastes-annotation_substitution_error` has no source test any more.
- **Ghost code and contracts can change real code in ways the front end does not refuse** (`internal/pending/m5b/record-drafts.md` 13; M5b session 3): an instantiation that a contract makes first, an attribute on `struct Y *` before `Y` is defined, a few more. No wrong program is known to verify through them (120 tried): the refusals of templates, of library globals, of a type with a computed template argument (record 0024 item 6) and of packed structures stand in the way. **M5 and M7 lift some of these: a rule is owed first** (`internal/notes/m5b.md`, "Owed by M5" 6 and 8).
- **What question 1020's comparison leans on and does not close:** record 0011 item 4, "What it does not close" and "What it leans on"; two of its failure paths (a signal, the time limit of 300 s) have no test (M4.8).
- **Unsound where another file breaks its contract, stated on the pages:** a `static` local handed out and seen from two files (726), also when the other file passes the local back in as an argument or to a callback, with a permission or without (P3 of record 0076, Table S3); a write of another file through an address it was given no right to; a `static const` array's address; a function typedef whose table parameter the two files spell with different element types (Audit T; `m8.md`; on the page since session 8); two `.c` files that each write one contract over a `static` of their own, one file built twice, and what is left of question 842 since S18 (files that open other headers or in another order, `-D` and other options, C against C++: record 0076 item 29; M8). 841, 824 and 828 are closed, 738, 821, 823 and 827 before.
- **What reaches the linker is compared with nothing:** the forms shown to give, take or replace a name, a register or a layout unseen are refused (832, 833, 835, 836, 838, 839: ten found in one day), and nothing shows that the list is complete. The lasting answer is M8's (`m8.md`, "From M4.7 session 7").
- **A `CERASTES_CHECK` in the body of a `pure` function that nothing applies is not proved, and the file is reported verified** (older; the page says that such a body is not checked): `m8.md`.
- **Contracts that nothing uses are not read** (older; no verdict rests on them, but the file prints "verified"): an ill-formed contract of a function without a body that nothing calls, a refused form in the contract of a function type that nothing uses: `m8.md`, "From M4.5e3 session 5".
- **Trusted in C++:** an `inline` function has one definition (a file that breaks the rule can run another body).
- **Termination:** a recursion that closes only through another file (by an earlier call, by name, or through a `const` table with an external name) is not detected (record 0076 items 8 and 10; the page).
- **Unsound in principle, stated:** two files can hold one `static` structure (question 726, found by M4.7: the page is M4.7's, the fix M6's contract manifest).
- **The two readings of a program** (decisions 0074 item 18 and 0011 item 4; **unsound in principle, no known case**): the refusals rest on a table of how the three compilers read and evaluate a text, found by a comparison, the lexers' sources and five audit reads. There is no proof that no other difference exists; the lasting fix is a scan of the front end's own tokens (M8).
- **Stated, not refused:** a `__LINE__` formed by pasting; two identical headers with `#pragma once` and one modification time; a build in a GNU mode (`-std=gnu23`) or with `-trigraphs`, which is another program than the one verified.
- **Configuration macros off the list** (decision 0011 item 4; unsound in principle, stated): the feature-test and instruction-set macros (your answer 672 (ii), M8); indirect macros a language-changing flag redefines through a system header (`CHAR_MIN`, `CHAR_MAX`, `math_errhandling`: question 678 (a)); the C++ library's own configuration macros (`_LIBCPP_STD_VER` ...); a system macro's paste fed by a program macro in a system `#if`.
- **The lint** (lint layer only; `m4.8.md`): a loop's instance rows can be dropped unseen (Audit L); Audit QL2's D1, D2, N1; two parked tests; the grouping pass (your answer 659); the read chains' range arms and the `offset_of == 0` terms (S11); S16's list, first of all: the lint refuses a legal read of a structure's member beside a result that may be an argument's cell (no test has one; the narrower rule is saved and is yours to allow, question 795).
- **What the CI side session leaves:** `m8.md`, "From the CI side session" (1716, `L'ab'`, the over-refusals); an older gap of the workflow guard (`internal/pending/ci/s1/auditor-report-1.md`, B8: `${{ }}` in a comment line of a `run:` block); `ci.yml`'s comment says 06:00 UTC, its cron line 07:00; the macOS pull-request tier keeps 4 parts.
- **What S12 to S14, S15's sessions 1 to 5, S16, S18, M4.5e3, half B and the C++ library row leave, and eight older false alarms, limits and exits 3** (all fail closed): `m8.md`, "Carried in the handoff until 2026-12-28", "until 2026-12-29" and its second part, word for word.
- **Unsound where a contract without a body contradicts itself** (`owns(*u)`, `reads(*v)`, `ensures(u == v)`): what follows its call verifies, over `const int *` now as over `int *` before.
- **What the lint does not see of a `const` local's freeze** (`s9.md`, the last section): a late freeze with only stores into members that are not `const` in front of it, and a tool that itself freezes late (S15 session 6); each takes a fault of the encoder or the lowering, and fails open.
- **The lint refuses two texts that the verifier takes** (`m4.8.md`): a ghost local whose value reads a cell; a function that holds a string literal and hands back a list node's block. No test has either; one that had would turn `check.sh` red.
- **What M4.5e1f leaves** (fail closed; record 0081 "Not built"; `m8.md` and `m4.8.md`, "From M4.5e1f session 1" and "session 2"; on the Memory page): after a callee kept a share, the false `permission` stays where a function reads several arrays or objects of one element type (1917, 1919), in loops besides by the time rule (1923, 1924), in dispatchers and kept walks, over a whole heap block; 394 is mended in part (0086); a wrong call over structures, rows or matrices hides later errors of its path (1918). *Slow:* two shapes of calls (1922). *Exit 3, older:* a loop in a function that holds a `const` array or a literal of which a callee kept a share (`m4.8.md`, with a prototype of the repair).

- **What S15's session 6 leaves** (all fail closed; `m8.md`, `m4.8.md`, `s9.md`, "From S15 session 6"): the refusals above; many arrays of structures in one function pass the time limit; the lint refuses four kinds of right texts over global arrays of structures (no test has one); one wrong program without an answer in 900 s. For the join: `verifying.adoc` line 666 (a jump past a declaration) should name an array of such structures too; the file is the C++ library row's.

## 6. Process notes

`internal/notes/process.md` holds them all. The newest, from this session (its block there): [decide a time rule by the hardest wrong program of several hands]; [ask first whether a form has a correct program at all]; [a prototype of the lowering, frozen, is the measuring tool]; [an agent that has not handed back may have finished: read from disk]; [prepare the full check's lanes while the audit runs].

## 7. Acceptance

The planning of M4.8: documents only; it owes no check. S19's two sessions: `internal/status.md`, first two entries. **Owed as before: the full check of `s15`** (§1). S15's session 6, by its plan's §7: Part E is met but for that check; Part W and the row's close are session 7's (`internal/status.md`, second entry).

## 8. Questions for the owner

None is open from S19. **Your answers of 2026-12-30, and who builds them:**
- **2243 (c), not fail-closed today:** in the new positions of `cerastes_forall`, two forms with a pointer whose object has ended are refused. M4.8's last session, before the join (`internal/notes/s19.md`).
- **2241 (b):** the driver gives Silicon `-Xss256m`. M4.8's last session, before the full check; it first tries the value, which nobody has run (the same note).
- **2235 (b), not fail-closed, older than S19:** every annotation asks that a pointer it uses points to a live object: the row **S23**, with S10. Until then a known gap on the annotations page.
- **2242 (b):** arrays of structures with many members: the row **S24**, after the join.
- **2233 (a):** the share that a function hands back with its own result stays uncapped: M8.

Answered or settled since 2026-12-29: `internal/questions.md`.
