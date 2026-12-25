# Handoff after M4.7 session 8 and S14 session 1, merged in `main` (2026-12-25): M4.7 Function pointers is done; a loop may walk an owning list or tree and keep it; next: S14's session 2, which owes the full check of the merged tree; beside it the planning of M5b's pin move

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner
questions). Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**`main` holds M4.7's session 8 (`3788b5f5`, on GitHub) and S14's session 1 (`43c31208`), merged on your word on 2026-12-25.** Both handoffs had advised to wait for S14's session 2, so two things are open that would not have been; the merge itself is checked (§1). **Owed by S14's session 2: the full check of the merged tree, and four sentences of the pages** that still say that a loop which walks a list and keeps it is refused or `leak` (§3).

**What the two sessions give a user:**
- **A predicate can say more about a callback:** `h->cb == NULL` (a handler that is off, beside one that is armed), `h->cb == add_one`, `h->cb != add_one`; and a getter can return the callback, so a contract says which one is set and that a call leaves it as it was (`armed_handler(w) == cerastes_old_value(armed_handler(w))`). The callback is still called by its member, after an `unfold`.
- **The tutorial chapter "Function pointers"** ends with a list built in a loop, and an audit of the pages of the row corrected some two dozen sentences.
- **A wrong verification closed** (841, your (a); older than the row): a contract in a header that names a `static` variable or function of that header (in C++ also a variable of an unnamed type), itself or through a pure function. Each file has its own, so two verified files were wrong together. What stays open: question 842 (§8). **What a user may have to change:** such a function takes the object's address (`void bump(int *counter)`); `extern` with one definition is the usual C and is still refused in the files that only declare the variable.
- **From S14's session 1:** `while (n != NULL) { ...; n = n->next; }` over a list or tree owned through `owning` members verifies and the function still owns it afterwards; also with `break` and `return`, with writes into the nodes, inside another loop, and with the walking pointer in the condition or the `for` step (`while (n->next != NULL)`). For a predicate of your own the clause `CERASTES_KEEPS` is read and refused until session 2.

## 1. State

- **Git.** `main` = `3788b5f5` (= `m4.7`: `joined` `ddb338ea` + session 8, record 0076 item 24 `caa3d2be`, Part D `a8cfead6`, `2299c46b`, Part Q `21a0568b`, `f161e98c`, `a1de329b`, `88dc72af`, question 841 `e7c38b43`) + the merge of `s14` (`43c31208`, §3). `origin/main` = `3788b5f5`; **the merge is not pushed.**
- **The merge** (`internal/status.md`, the first entry): eight files conflicted, each because both sides added at one place; both stay. Every regenerated Viper and map file (33,032) and every refusal (3,641 tests) of the merged tree is what one side alone gives, so each side's Silicon results hold; the self-test's counts are the sums, 5,367 and 1,684. Green on it: the static stages, the lint over the whole corpus, the harness self-tests (one class was red on `s14` alone; repaired in the commit after the merge), 90 runs in Silicon. The full check has not run on it, and nobody has audited the two sides together.
- **The last full check: M4.7's side alone, not the merged tree.** **Red, on one Silicon time limit under load; every other result is green** (at `e7c38b43`, session 8's last code change). S14's session 1 has had none. `CERASTES_LONG=1 scripts/check.sh` on clang4, 48 jobs, 2026-12-25 03:34Z to 04:50Z: 39,242 tests passed, 1 failed, 12 skipped (eleven run on macOS only, the twelfth is the folder of unmodified VeriFast originals), 7,539 native runs with clang and as many with GCC; harness self-tests 5,762. The failure: `tests/run_contracts/atoms.cpp` (S17's), stopped after 300 s at a load of about 180; alone it verifies, on the server with the same build and on the workstation (84 and 101 s). `check.sh` stops at a red tests stage, so "check.sh: all green" was never printed; its later stages ran from a script on the same build and output, all green: Viper lint 16,272 files; VIR self-test 5,348 passed, 1,662 rejection cases, its files linted clean; token table, walker oracle (1,924 facts), run-time contracts 102, docs. Extract: `internal/pending/m4.7/s8/full-check.txt`.
- **The proofs** (`internal/status.md`, the first entry): no existing program's Viper changed in the session; exactly the four approved pins flipped; every new form had its audit, none with a blocking finding; Fable read record 0076 item 24 before its code, and Parts B1 and B2 of session 7 (your 829): nothing blocking.
- **CI: red.** The nightly full check of 2026-12-24 (`6064d2ed`, before `joined`) is red, as every CI run since 2026-12-22: six tests stop at the 300 s limit on GitHub's machines (`pred_addr_lost_block.c`, `pred_addr_two.c`, `fnptr_str_names_swapped_wrong.c`, `fnptr_str_second_length_impl.c`, `fnptr_str_compare_impl_range.c`, `heap_loop_null_root_two_nulls_dropped.c`), five macOS jobs were cancelled at about eight hours, and **on macOS `tests/scalar/pp_value_wraps_ok.c`, a correct program, is refused** (line 36, `ambiguous_source_text`: Apple's `UINTMAX_MAX` is written with `UINTMAX_C`, a pasting macro that the rule of question 1021's session does not accept; fail closed). Without a home yet: M4.8's planning, or a side session before it. The run of `3788b5f5` (push, 2026-12-25) had not ended when this was written. **Pins:** EDG `c8a18a5c47` (on GitHub), Silicon `6b540aa45e`, vlibc `3e4d20f`.
- **The EDG fork:** `cerastes` = `9a224d16f2`, on GitHub: upstream `main` of 2026-12-23 (`6c9d69db9f`), the pin, and every fork rule M5b owed (sessions 1 to 3). **No session pins this tip before M5b's pin move** (`internal/notes/m5b.md`, "Owed by the pin move" 1, 14 and 15: unsound without them). The clone is `/home/matt/Documents/cerastes/edg-compiler` (`~/Documents/compiler` links to it; its own checkout is yours); remotes `cerastes-verifier`, `origin` (the fork), `edgcpp` (upstream, push address disabled).
- **vlibc:** five new functions (`abs`, `labs`, `llabs`, `strncpy`, `strncmp`) wait on vlibc's branch `more-functions` (`3d992b4`, worktree `/home/matt/Documents/cerastes/vlibc-more`) and cerastes's branch `vlibc-more` (`1362c7eb`); **the two land together, with the pin move** (your 1028; `internal/notes/m5b.md`, "Owed by the pin move" 19).
- **Machines.** clang4: nothing of M4.7 is left: the container `m4.7-s8-check` and the lane `~/cerastes-m4.7/base` are removed. **A session that needs a full check there makes a new lane** (a clone and a build in the `ubuntu:26.04` container; `internal/pending/m4.7/s8/tools/boxcheck.sh` starts the check). The workstation: no process, container or ref of session 8; kept: `build/m4.7/s4` and `s5` in the worktree `m4.7` (107 MB, older sessions' scratch, gone with the worktree), and about ten small `/tmp/cerastes-*` directories of older sessions (a restart clears them).

## 2. Owner steps

1. **`main` holds everything now and is not pushed:** the merge of `s14` (2026-12-25) stands on `3788b5f5`, which is on GitHub. Best pushed after S14's session 2: its full check is the first of the merged tree, and a push publishes the pages, four sentences of which are out of date until then (§3). If you want it there earlier, nothing breaks: `git -C /home/matt/Documents/cerastes/cerastes push origin main`.
2. **Start S14's session 2** (recommended next: Parts F, P and D: the clause `CERASTES_KEEPS` for a predicate of your own, `push_all.c`, the pages, then the full check): `git -C /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14 merge --ff-only main`, then `cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14 && claude --agent orchestrator --model opus --effort xhigh`, first message `S14, session 2 (.claude/plans/s14-kept-walks.md)`. Its one audit by Fable (your 1401) is safe from December 28, 03:00 New York time; earlier, Fable is tried and Opus stands in where it is refused, and the read is then owed.
3. **Beside it, the planning of M5b's pin move** (step 5; documents only, so it can run while S14's session 2 does): `git -C /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b merge --ff-only main`, then in that worktree a planning session (`claude`), first message "Plan M5b's pin move". It needs your word on `expect:` lines, so choose a time when you are there. **Its execution comes after S14's session 2:** both change the same files. The open questions of §8 (842, 1210, 1421) block nothing; 1421 is best answered before S14's session 2 closes, which writes the page it is about.
   **Start S15's session 1** (planned 2026-12-25; it runs beside S14's session 2 and keeps out of the functions that session edits): `cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15 && claude --agent orchestrator --model opus --effort xhigh`, first message `S15, session 1, from Step 0 (.claude/plans/s15-const-objects.md)`. **The pin move's execution waits for S15's Commit 2 (the pointer conversions) in `main`, not for the row** (your 1505); if you start the pin move earlier, S15 takes that commit out whole and builds it again on the new pin (your 1502).
4. **Review when you like,** in `internal/questions.md`, "M4.7 session 8": **841: I told you a wrong way out when I asked** (`extern` with one definition: refused in files that only declare the variable; the message and the page say what works), and the rule is stricter than the (a) of the first message (constants and specification functions that each file declares above the `#include` count too); 837. "M4.7 session 7": **833, 835 and 836 can refuse ordinary code** (every `#pragma pack` in your own files; a C `inline` function with a body and without `static`; a function named `__x`). Each closes a wrong verification, so the choice is a narrower rule: for 833 the literal forms that gcc, clang and the front end read alike (M8, needs a scan of the source text), for 835 `extern inline` (sound, M8). Beside them 832, 834 and 838; **839 was read as "refused under the standard name, a `vlibc_` twin beside it"**: `vlibc_abs`, `vlibc_labs` and `vlibc_llabs` land with the pin move, twins for `<ctype.h>` are asked for there (`internal/notes/m5b.md`, "Owed by the pin move" 22): say so if you meant something else; a file-private `static` helper of such a name is refused too, which the compilers leave alone: easy to narrow; 823, 825 and 827 of session 6. **S17's 1313 first of its questions:** four rare forms of correct programs that the run-time checks stop or crash, listed on the page, where your 1301 says "never stopped"; then 1304 to 1312, S13's 1204 to 1213, and S14's 1417 to 1420 and 1407 to 1414 ("S14 session 1", "The planning of S14").
5. **The planning of M5b's pin move** (your answer 1001), from `internal/notes/m5b.md`: it asks your word for the `expect:` lines of 16 test files and a page example, brings 744 and 745, and takes the vlibc branches with it: **please do not merge `more-functions` into vlibc's `main` before** (every worktree's check reads that clone).
   **Two small answers of M5b's are open to change** (1031 and 1032; `internal/questions.md`, "M5b session 3"); review 1033 to 1036, 1022 to 1026, 1112 to 1118 and 802 beside them. **File** the EDG bugs upstream when you like: `internal/edg_bugs/0024` to `0034`; none blocks cerastes; and a GCC bug if you like: `internal/pending/s17/gcc-client-check-ice.cpp`.
6. **Delete when you like:** the branches `q747-main`, `q1020-main`, `q1020-m47` and `mutate-locals` (with its worktree), all in `main` (keep `m5b`, `vlibc-more` and their worktrees); `joined`, `s13`, `s17` and `m4.7` with their worktrees (all in `main`; M4.7's row is done; keep `s14`); on GitHub `s16-c`, `s16-next`, `s16` if they are still there.
7. **Question numbers:** M4.7 used up to 842; M5b has 1037 to 1049 left, S12 1119 to 1149, S13 1214 to 1249, S14 1423 to 1449; S17 used up to 1313; S15's planning used 1500 to 1514 (1506 to 1514 are the planner's, for your review: `internal/questions.md`, "The planning of S15"), its sessions have 1520 to 1599.

## 3. The next session's first steps

`plan.md`'s order: **S14's session 2** (session 1 of 2, likely 3, is done and in `main`), **M5b's pin move** (a planning session first, which can run now), **S15** (planned: 5 sessions, likely 6; session 1 beside S14's session 2, below), M4.8, then S10 Security evaluation, the last of M4 (deferred, the owner, 2026-12-24): **the holes of record 0076 item 8 from question 832 on, 841 the last, are an input for it.** M4.7 (row 2), S13 (row 6) and S17 (row 12) are done.

**Fable** (your answer 1401): twice a session at most, one read of a record before it is filed and one audit of the riskiest new semantics, both named in the session's plan; every other audit, re-read and checkpoint is Opus, and the Sonnet agents call the Opus agent `counsel` themselves. A Fable call refused for the limit is made by Opus and the same read is owed, named here with its commits. On 2026-12-24 Fable answered again before the limit's reset (December 28, 03:00 New York time): try it first.

**S13: one Fable read of its whole diff is owed before M4.8** (your 1202), on or after December 28, 03:00 New York time, by a session that has one of its two Fable calls left (1401): `git diff 76b9c7b7..3cc26a41 -- src scripts include`; where to look first: `internal/notes/m4.8.md`, "From S13 session 1". Its audits so far were Opus's.

**S14, session 2** (branch and worktree `s14`; the plan's §3, "Session 2"; record 0077 with its "As built"; **read `internal/notes/s14.md` first:** what session 1 found that the plan does not say). State: Q `a0e7180aa0`, R `a2c9915b5e`, 1 `b608b658b5`, 2 `ed40c07466`, 2b `7a1e99c092`, a lint test `0c54636f69`, then documents; in `main` since 2026-12-25, not pushed. Audited (K by Fable, the rest by Opus), every new test passed in both modes, Commits 1 to 2b change the Viper of no older program that verifies (Commit Q adds one row to eight tests); **the full check has not run.**
- **First steps:** fast-forward `s14` to `main` (§2 step 2: the merge with M4.7's session 8 is made and compared, §1); a new session directory `build/s14/s2` with the tools from `internal/pending/s14/s1/tools/`; the build (`scripts/bootstrap.sh`: the worktree has its submodules and `build/`); the baseline; table T-O (the range conjuncts of a clause's arithmetic), before Part F's code.
- **Then** Part F (Commit 3, K2 in the lowering, the lint and the clause's rows; Audit F is Fable's one audit), Parts P and D (Commit 4), the full check of the whole row, which is also the first of the merged tree, the row's close. **The pages' four sentences that session 1 made untrue** go with Part D: `memory.adoc` lines 3069 and 3111, `tutorial/trees.adoc` 225, `tutorial/sequences.adoc` 202. The advisor's call of the row is used: a change of rule text goes to `counsel`.
- **Traps of session 1:** an agent past 350k tokens (four passed 450k): replace it at its hand-back, not after the next resume; a must-fail test that fails for another reason hides the row it was written for: ask the mutation lane; three correct forms were refused by the *lint* only: lint every probe, not only the tests.

**S15 `const` objects** (branch and worktree `s15` = `cac04e8c37` + the planning's commit, documents only; `.claude/plans/s15-const-objects.md`, which carries record 0078's rule text; `internal/notes/s15.md`). Every `const` object is held at `write / 2` after its initialization, and then record 0040 item 2's refusals go: session 1 is Step 0, the record, `const` locals (Commit 1) and **the pointer conversions as one commit (Commit 2)**; sessions 2 to 5 are static storage, arrays, the string atom on a result and a read-only block's address as an initializer, members and the close. **For the pin move, "S15 merged" means Commit 2 in `main`;** the later sessions run on either side of it and each starts from a merge of `main`, a new baseline and its flip survey. **Beside S14's session 2:** the same seven files, no function in common in session 1 (the plan's §1: the table, the points where both add, the merge's proof); the worktree has no submodules and no build yet (the plan's §0). **Its flips:** 21 pins are pre-approved, each only at exactly its listed outcome; every other pin is one question to you after the part's survey. **Fable** (1401): session 1's advisor read of record 0078 and Audit C; before December 28, 03:00 New York, a refused call is Opus's and the same read is owed before M4.8, named here with its commits. Its full check: one joint check with S14's session 2 where both end the same day.

**S17 Contracts that also run** (record 0008, "Amended by S17"; the page "Building annotated code with ordinary compilers"; what it leaves: `internal/notes/m8.md`, "From S17"). A session that adds a macro or a function to `cerastes.h` adds it to `cerastes_run.h` too: `scripts/test_run_contracts.py` fails otherwise. `scripts/run_contracts.py --sweep --level 1` and `--level 2` run every verified program that has a `main` with its contracts on (minutes, no Silicon): **a verified program that stops there is a mistake of that header or a wrong verification**; M4.8 and S10 can use it.

**M5b's pin move** (a planning session first; the last part of M5b in M4's order). It starts from `internal/notes/m5b.md`: "What the pin move changes" (made again on the tree of that day), "Owed by the pin move" 1 to 23, and `internal/pending/m5b/record-drafts.md` (thirteen drafts to file). Its size as seen now: the refusal of `#pragma GCC ivdep`, the reader of the fork's events with its audit, the flags of 744, 745 and commit Q, the flips, the vlibc pin; one session, likely two, with a full check.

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

`internal/notes/m8.md` and `m4.8.md` (their last blocks, "From M4.7 session 8" and, in `m8.md`, "From S14 session 1", the newest), `s14.md`, `s15.md`, `m4.7.md`, `s12.md`, `s13.md`, `s9.md`, `m5.md`, `m4.5f3.md`. The "Not built" lists with their homes: record 0075's (M4.6), record 0076's (M4.7).
- **Unsound for a program built with clang, found by M5b session 2, no test:** `sizeof(int __attribute__((mode(__QI__))))` is 1 for EDG and gcc and 4 for clang. EDG keeps nothing of an attribute on a type-id, nor in about thirty other places (`[[omp::directive(...)]];`, before `static_assert`, on `(void)`, of a `using`), so cerastes accepts
  each unseen. The fork reports them now; the pin move refuses them (`internal/notes/m5b.md`, "Owed by the pin move" 15).
- **Ghost code and contracts can change real code in ways the front end does not refuse** (`internal/pending/m5b/record-drafts.md` 13; M5b session 3): an instantiation that a contract makes first, an attribute on `struct Y *` before `Y` is defined, a few more. No wrong program is known to verify through them (120 tried): the refusals of templates, of library globals, of a type with a computed template argument (record 0024 item 6) and of packed structures stand in the way. **M5 and M7 lift some of these: a rule is owed first** (`internal/notes/m5b.md`, "Owed by M5" 6 and 8).
- **What question 1020's comparison leans on and does not close:** record 0011 item 4, "What it does not close" and "What it leans on"; two of its failure paths (a signal, the time limit of 300 s) have no test (M4.8).
- **Unsound where another file breaks its contract, stated on the pages:** a `static` local handed out and seen from two files (726), also when the other file passes the local back in as an argument or to a callback, with a permission or without (P3 of record 0076, Table S3); a write of another file through an address it was given no right to; a `static const` array's address; a function typedef whose table parameter the two files spell with different element types (Audit T; `m8.md`; with 744 in the pin move; on the page since session 8); two `.c` files that each write one contract over a `static` of their own, one file built twice, and a header that means something else in each file (question 842; record 0076 item 8). 841, 824 and 828 are closed, 738, 821, 823 and 827 before.
- **What reaches the linker is compared with nothing:** the forms shown to give, take or replace a name, a register or a layout unseen are refused (832, 833, 835, 836, 838, 839: ten found in one day), and nothing shows that the list is complete. The lasting answer is M8's (`m8.md`, "From M4.7 session 7").
- **A `CERASTES_CHECK` in the body of a `pure` function that nothing applies is not proved, and the file is reported verified** (older; the page says that such a body is not checked): `m8.md`.
- **Trusted in C++:** an `inline` function has one definition (a file that breaks the rule can run another body).
- **An over-refusal of 738's rule** (fail closed; 825; M8): a `static int` counter that nobody hands out, beside a function with a body that returns an `int *` and a declared-only function that returns another object.
- **Termination:** a recursion that closes only through another file (by an earlier call, by name, or through a `const` table with an external name) is not detected (record 0076 items 8 and 10; the page).
- **A typedef of a function pointer declared twice, once over a contract type** (744): the second contract is asked of nobody; the pin move refuses it.
- **Slow or out of memory, fail closed:** many `static` locals beside functions without a body; ten by-reference calls on one list in one function (diagnosed in session 8: Silicon's permission terms grow fourfold per call; the smallest change, proposed for M4.8: `m4.8.md`).
- **Exit 3 on a correct program, found in session 8, older:** two results of a function without a body, then a call that lends one (Audit B, S1; `m4.8.md`); a getter whose never-taken arm reads memory (`m8.md`).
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
- **What S14's session 1 leaves** (fail closed; record 0077 items 8, 10 and "Not built"; `m8.md`, "From S14 session 1"): the list is lent until the last statement that uses the walking pointer (`if (p == NULL) insert(s, k);` after a search is `permission`: write `bool found = p != NULL;` first); a walk that writes the node it has just moved to is `termination`; a step that reads the pointer after moving it is `permission`; 1421; tree walks take 10 to 200 s (1420).
- **What S13 leaves** (fail closed; `m8.md`): the open question 1210 of §8 (1208 is repaired: S14's Commit Q); an open deeper node's pointer after a call took the list and gave it back (`permission` at a read, a `lifetime` text at any other use; on the page); more than eight open nodes of a list, four levels of a tree; `termination` after a write into a node folded back in a loop (older, reached by more programs).
- **What S12 leaves** (fail closed): a `return` in a loop that reads through a parameter the function assigns is still `permission` at the read (on the page). The lint only (`m4.8.md`, "From S12"): it refuses a plain block with an array of structures that ends in a `return`, `continue` or `break` in a loop with a `return`, and such arrays in
  braced `switch` cases there; it does not read a plain local's scope exit at a `return` outside every loop, nor an array's at a `break` (tests guard both). Silver's loop detector on an edge that leaves one loop and enters another (`m8.md`): one two-loop text would settle it.

## 6. Process notes

`internal/notes/process.md`. From M4.7 session 8 (its block there): [look where a new conversion is read against the point that closes the set]; [try the way out that a message or a question recommends before you write it]; [a rule about "where a thing is declared" needs every declaration and the name's own two positions]; [a helper that hides a crash looks green: print the count it ran]. From M4.7 session 7 (its block there): [ask "who else can call this, and by which name?"]; [write a closing rule as what is accepted: three that listed what is dangerous each missed one spelling]; [a second flip in a survey can mean that the rule is wrong, not the test]; [never `git commit -a` in a shared worktree]; [look at the test server's HEAD before the start]. From M4.7 session 6: [a flip survey reads the VIR self-test too]; [ask of a soundness fix which addresses can still come back under what stays accepted]; [cut commits in side trees, tests as drafts, each part a patch against a named state]; [a front-end flag is evidence for a refusal, not for an acceptance]; [name the commit of a remote run, never `HEAD`, and look that its container runs]. From M4.7 session 5: [a cut of the whole tree takes other agents' half-written files]; [name in a merge's briefing the flag that has two meanings: git merges its readers without a conflict]; [prove a pin move in a tree with its own EDG checkout]; [let the auditor run the lint in progress over its probes]; [run VeriFast on an original before writing what it does]. From M4.6 session 11: test a rule about text against a generated comparison before its code exists, and write it as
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

M4.7 session 8's, by its plan's §8: item 24 filed; Commits 17 to 19 (with step 0) landed; Part D in two commits (Commit 20); the slow programs diagnosed; record 0076 "As built"; the row closed in `plan.md` and `internal/notes/done.md`; the lane `~/cerastes-m4.7/base` removed; the full check: §1. Beyond the plan: question 841 and its commit. S14 session 1's (its plan's §7, Commits Q, R, 1 and 2): `internal/status.md`; Commits 3 and 4 and the full check are session 2's.

## 8. Questions for the owner

**842. How far should cerastes go against a header that means something else in each file?** Unsound where it happens; older than session 8; stated on the page "Verifying a program" since session 8. It blocks nothing.
- **The facts.** Since question 841 a contract in a header cannot name what each file has for itself. Left is a header whose text depends on where it is included: its contract says `r == N` and each `.c` file has its own `#define N` above the `#include` (or its own structure type, constant or `using` there; or one file is C and the other C++). Both files verify, and the program is wrong. One file's verification cannot see what the other file writes.
- **(a) State it, and close it in M8 (recommended)** by comparing the contracts of all files of a program; M6's manifest is the first step. The page says: a header should include or define everything that its contracts use.
- **(b) A refusal before M4 ends as well:** a contract in a header may use nothing that the `.c` file defines. It catches macros, types and constants, not an include that differs per file, and it refuses the common way of configuring a header by a `#define` above the include. About half a session.
- Until you answer, (a) stands.

b

**1210. A correct program that verified before S13 is refused now. Leave it to M8, or repair it earlier?** Fails closed; no wrong program is involved. It blocks nothing.
- **The facts.** A new node's link is written only under a flag (`if (have) { n->next = m; }`) and read later as `v = have && n->next->value > 0;`. Then the program writes `CERASTES_UNFOLD` or `CERASTES_FOLD` for **another** list `o` by hand. cerastes now opens `n->next` before the whole statement, without knowing `have`; an unwritten link may hold any address, that of `o` too, so `o` may be open when the written step needs it closed: `permission`, naming `o`. Without a hand-written step nothing
  is reported. No test, example or page has the form; two ways out are tested and on the page (write `n->next = NULL` when the node is made; put the read into an `if` of its own).
- **(a) Leave it to M8 (recommended;** the advisor settled it so, for your review). The page names it.
- **(b) Repair it before M4.8:** the condition in front of the inserted step where it reads plain locals only. New rule text, a new shape for the checker and the lint, an audit round: about half a session.
- Until you answer, (a) stands.

b

**1421. A function that takes the head of a list by its block (`h != NULL && cerastes_owns_block(h)`), and walks the list or hands it to a function that gives it back, is told at its end that it does not own the node. Leave it so, or repair it?** Fails closed: a correct program is refused, no wrong one verifies. It blocks nothing. Older than S14; no test had it before.
- **The facts.** That spelling asks for the first node *open* (its members one by one and the list behind it); after a walk, or after a call, the function holds the whole list *folded*, and cerastes does not open it again before the `return`: `permission`, "returns without owning the whole allocation `h` points to". Ways out: write `CERASTES_UNFOLD(cerastes_owns_block(h));` behind the loop, or state the contract as `h != NULL && (h == NULL || cerastes_owns_block(h))` (both tested for the walk; for the call the first was tried by hand, and no test pins that form), or read a member of `h` before the `return`. A function that must not get an empty list is an ordinary thing to write, so a user will meet it.
- **(a) Leave it to M8, and say it on the page (recommended):** Part D's page names the form with its two ways out. Nothing else changes.
- **(b) Repair it in S14's session 2:** cerastes inserts that `unfold` before every `return` of a function whose `ensures` has a block over a list node. The Viper of every such function changes (a guarded block, no new check), so it needs its own proof over the corpus, a lint shape and an audit round: about two hours, and a third session of S14 becomes more likely.
- **(c) The same, only in functions that hold a walk which keeps its list:** no older program changes, about one hour; the form with a call stays as it is, so the page has to explain a difference that looks arbitrary.
- **(b) and (c) need your word for one `expect:` line:** `tests/memory/negative/own_walk_limit_block_site_contract.c` (`permission`) becomes a program that verifies; a yes to either is that word. Both also need a new sentence in a record.
- Until you answer, (a) stands.

b

Your answers of 2026-12-24 (828 to 831, 839 to 841; 1213 to S13, 1303 to S17; 1208, as 1415, to S14's planning; 1416 to S14's session 1) are in `internal/questions.md`, "M4.7 session 7" and "session 8", "S13 session 1", "S17 session 1", "The planning of S14" and "S14 session 1".
