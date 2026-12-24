# Handoff of `main` after M5b session 3 (2026-12-24, UTC): the EDG fork half is done; the pin moves after M4.7's sessions 7 and 8, with vlibc's new functions; M4.7 session 6 is closing on its branch

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner
questions). Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**This file is M4.7 session 5's, S12's and M5b session 2's with M5b session 3's lines.** M4.7 session 6 (branch `m4.7`; its last code commit `788cb96544`, its full check running on clang4 since 06:39Z, until about 10:00Z) writes its own: that one wins for its row.

**M5b session 3 changed the EDG fork only** (no code, test, page or pin of cerastes): ghost code can no longer change what real code calls, in every way three audit rounds could find (record drafts 10 to 13), an undeclared call before a lemma is an error in C, and one rule of session 2 now fires in 32-bit builds too. The fork is ready for the pin move but for what `internal/notes/m5b.md`, "Owed by the pin move", lists.

**What S12 gives a user:** a `return` inside a loop no longer reports a false `permission` when the function's `ensures` hands back something the loop does not carry: a block of the `requires`, a list, the place of a parameter the function assigns (record 0038, "Amended by S12").
**What M5b session 2 closed, both unsound on every earlier version** (1020, 1021 and 1027; record 0011 item 4): a macro of the program that can see that an annotation is nothing to another compiler (`verify` now compares the program's two readings, `annotation_changes_program`), and `#if` arithmetic at the width of `int` (three small fork commits in the pin, one a diagnostic that `verify` makes an error).

**What M4.7 gives a user:** C callbacks are verifiable. A function type carries a contract on its typedef; a call through a pointer is checked against it; the place where a function becomes a pointer proves that it meets the type. The tutorial chapter "Function pointers" shows it; the rule is record 0076 (accepted). This session built:
- **arrays of function pointers** in every storage, `const` dispatch tables (`table[op](x)` needs an index in range, no null test), quantifiers over a table, functions that return a callback (`a40a667e`); a `const` table passed to a function, your 749 (`93c75ed0`);
- **a list taken by reference**: `cerastes_owns(*n) && nodes(*n)` for `struct node **n` (`017e865e`), with `&node->next`, `&s->head` and a local's `&head` as the argument (`8fa828d7`);
- **VeriFast's `byref.c` and `functions.c`** ported (`79df8bde`); the chapter (`e29ce979`).
- **Two merges of `main`** closed three wrong verifications on this branch: 727 and 792 (`8f347dde`), 1010 (`4121e306`, with the EDG pin `23c58997bf`). `accbd32e` is S12's longer time limit for the harness's Silicon runs (`3a7d461d`).

## 1. State

- **Git.** `main` = S12 (`78f6abca` record, `b53510b4` lint, `3a7d461d` the 1800 s limit, `b1683511` lowering), `m4.7` (`f472e4b3`, merged in `b86eb423`), `q1020-m47` (`876c57f6`, merged in `0ec3a0de`), `2107d854` (the lint of the join), S12's close, and the branch `mutate-locals` (`bd9f17a1`: `mutate.py` reads typed locals; the tool, three tests, `tests/README.md` and the list of equivalents; not in the full check below, checked on the joined tree by itself).
- **The full check, one for S12, M4.7 and questions 1020 and 1021:** clang4, 64 jobs, the long tier in, 23:09Z to 01:46Z: **37,152 passed, 1 failed, 12 skipped.** The failure is `tests/memory/negative/pred_addr_two_alias.c` [c23] (M4.7's), Silicon's 300 s at a load of about 300; alone on the same build both modes pass. `check.sh` stops at a red stage and so never printed "all green"; its later stages ran from a script on the same build (`internal/pending/s12/s1/full-check/`), all green: the lint over a regeneration of all 15,364 programs, the VIR self-test (5,182 passed, 0 failed) and its lint, the token table, the walker oracle, the docs.
- **After that check,** documents only: S12's close, then M5b session 2's (`m5b`).
- **M4.7's own full check** at `e29ce979` (the box, 24 jobs, the long tier in): 36,732 passed, 1 failed, 12 skipped (`fnptr_str_compare_claims.c` [c23], Silicon's 300 s under load; it passes alone); every later stage green.
- **The proofs**, commit by commit: no existing program's Viper changed but where a merge or the plan says so (the status entry); no wrong program is known to verify through this row's forms.
- **CI:** the push of this `main` starts its first run of all three; read it. **Pins:** EDG `c8a18a5c47` (on GitHub in the fork: `cerastes` and `cerastes-1021-fntype`), Silicon `6b540aa45e`, vlibc `3e4d20f`. **Look at macOS first:** nothing of 1020 or 1021 has run there; if a header of its SDK defines `_Static_assert`, every program that includes it is refused (fail closed; `annotation_checks.cpp`, `fixed[]`).
- **The EDG fork:** `cerastes` = `9a224d16f2`, on GitHub: upstream `main` of 2026-12-23 (`6c9d69db9f`), the pin, and every fork rule M5b owed (sessions 1 to 3). EDG's six suites there show upstream's own differences only. **No session pins this tip before M5b's pin move** (`internal/notes/m5b.md`, "Owed by the pin move" 1, 14 and 15: unsound without them). The clone is
  `/home/matt/Documents/cerastes/edg-compiler` (`~/Documents/compiler` links to it; its own checkout is yours); remotes `cerastes-verifier`, `origin` (the fork), `edgcpp` (upstream, push address disabled).
- **vlibc:** five new functions (`abs`, `labs`, `llabs`, `strncpy`, `strncmp`) wait on vlibc's branch `more-functions` (`3d992b4`, worktree `/home/matt/Documents/cerastes/vlibc-more`) and cerastes's branch `vlibc-more` (`1362c7eb`, worktree `.claude/worktrees/vlibc-more`); **the two land together, with the pin move** (your 1028; `internal/notes/m5b.md`, "Owed by the pin move" 19).
- **Machines.** S12 and M5b left nothing running anywhere. M4.7 keeps `~/cerastes-m4.7/base` on clang4 (its full check). M5b keeps the worktrees `.claude/worktrees/m5b` and `m5b-fork` (branch `cerastes-m5b` = the fork's `cerastes`), for the pin move; its place on clang4 (`~/cerastes-m5b`) is gone.

## 2. Owner steps

1. **Done on your word (2026-12-23/24):** `main` holds S12, M4.7 session 5, the fixes of 1020 and 1021, `mutate-locals` and M5b's documents, and is pushed; the EDG fork too. A branch that merges this `main` expects these older programs to change their Viper: `internal/pending/s12/s1/v-list.txt` (127) and `v-selftest.txt` (37), each by a move that `tools/unland.py` there undoes. Look at "S12 session 1", 1112 to 1118, in `internal/questions.md`, when you like.
2. **Two small answers of yours are open to change, neither blocks anything** (`internal/questions.md`, "M5b session 3", 1031 and 1032: what two existing tests of the EDG fork record; built as the plan's default after 15 minutes): the simpler rule of 1032 is ten minutes of work, best in the pin move. Review 1033 to 1036 beside them, 802 ("M4.7 session 5") and 1022 to 1026 ("M5b session 2").
3. **After M4.7's sessions 7 and 8, the planning of M5b's pin move** (your answer 1001), from `internal/notes/m5b.md`. It asks your word for the `expect:` lines of 16 test files and a page example (the table there; one is a must-verify that question 744's rule refuses, `tests/memory/fnptr_typedef_repeated.c`), brings 744 and 745, and takes the vlibc branches with it: **please do not merge `more-functions` into vlibc's `main` before** (every worktree's check reads that clone).
   **File** the EDG bugs upstream when you like: `internal/edg_bugs/0025` to `0034`; 0032 to 0034 are new, none blocks cerastes (0033 binds M5, 0034 M7).
4. **Delete when you like:** the branches `q747-main`, `q1020-main`, `q1020-m47` and `mutate-locals` with its worktree (all in `main`; keep `m4.7`, `m5b`, `vlibc-more` and their worktrees); on GitHub `s16-c`, `s16-next`, `s16` if they are still there.
5. **Carried from `main`'s handoff** (`git show a2c6abbe:internal/handoff.md`, §2): the review of the questions it lists (step 6), macOS CI after the push (step 5), `internal/edg_bugs/0024` upstream (step 10), the parallel lint as a side session (step 11).
6. **Question numbers:** M4.7 used up to 827 (its handoff says); M5b has 1037 to 1049 left, S12 1119 to 1149.

## 3. The next session's first steps

`plan.md`'s order: **M4.7's sessions 6 to 8** (running; question 738, unsound, is in them), M5b's pin move, S10 Security evaluation, S13, S14, S15 at any time before M4.8 (each with a planning session first), M4.8. Whichever session reads this first:
- **`main` holds question 1020's and 1021's fixes and S12:** merge it before any proof.
- **S12 is joined with M4.7** (the lint admits `exm_P<n>__<m>` in a `return`'s landing; Audit J: pass).
- **CI** after the push, macOS included (`git show a2c6abbe:internal/handoff.md`, §1 and §2 step 5).
- **A full check on a loaded box** can still lose a test to `cerastes verify`'s own 300 s for Silicon (a `.vpr` self-test case has 1800 s since `accbd32e`): run such a test alone before you look further.
- **A user meets two limits of this row at once** (fail closed; `internal/notes/m8.md`, "From M4.7 session 5"): `push(&head, -1)` (a negative literal is no constant beside a list) and no list built by `push(&head, i)` in a loop. Both go to sessions 6 and 7 (question 803).

**M5b's pin move** (a planning session first, after M4.7's session 8; the last part of M5b in M4's order). It starts from `internal/notes/m5b.md`: "What the pin move changes" (made again on the tree of that day), "Owed by the pin move" 1 to 21, and `internal/pending/m5b/record-drafts.md` (thirteen drafts to file). Its size as seen now: the refusal of `#pragma GCC ivdep`, the reader of the fork's events with its audit, the flags of 744, 745 and commit Q, the flips, the vlibc pin; one session, likely two, with a full check.
- **Fable's limit** was reached on 2026-12-24 at 05:03Z and resets on December 28, 03:00 New York time; you allowed Opus in its place until then (M5b session 3's word; ask again for another session).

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

`internal/notes/m8.md` and `m4.8.md` (their last blocks, "From M4.7 session 5", the newest), `s14.md`, `s15.md`, `m4.7.md`, `s12.md`, `s13.md`, `s9.md`, `m5.md`, `m4.5f3.md`. The "Not built" lists with their homes: record 0075's (M4.6), record 0076's (M4.7).
- **Unsound for a program built with clang, found by M5b session 2, no test:** `sizeof(int __attribute__((mode(__QI__))))` is 1 for EDG and gcc and 4 for clang. EDG keeps nothing of an attribute on a type-id, nor in about thirty other places (`[[omp::directive(...)]];`, before `static_assert`, on `(void)`, of a `using`), so cerastes accepts
  each unseen. The fork reports them now; the pin move refuses them (`internal/notes/m5b.md`, "Owed by the pin move" 15).
- **Ghost code and contracts can change real code in ways the front end does not refuse** (`internal/pending/m5b/record-drafts.md` 13; M5b session 3): an instantiation that a contract makes first, an attribute on `struct Y *` before `Y` is defined, a few more. No wrong program is known to verify through them (120 tried): the refusals of templates, of library globals, of a type with a computed template argument (record 0024 item 6) and of packed structures stand in the way. **M5 and M7 lift some of these: a rule is owed first** (`internal/notes/m5b.md`, "Owed by M5" 6 and 8).
- **What question 1020's comparison leans on and does not close:** record 0011 item 4, "What it does not close" and "What it leans on"; two of its failure paths (a signal, the time limit of 300 s) have no test (M4.8).
- **Unsound where another file breaks the trust, stated on the pages:** a `static` local handed out and seen from two files (726); a function of another file that returns the wrong object through a `void *` (738; your "Fix it now": M4.7's session 6).
- **Termination:** a recursion that closes only through another file (by an earlier call, by name, or through a `const` table with an external name) is not detected (record 0076 items 8 and 10; the page).
- **A typedef of a function pointer declared twice, once over a contract type** (744): the second contract is asked of nobody; the pin move refuses it.
- **Slow or out of memory, fail closed:** many `static` locals beside functions without a body; ten by-reference calls on one list in one function (no answer in 290 s; `internal/pending/m4.7/s5/slow/`).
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
- **The lint** (lint layer only; `m4.8.md`): Audit QL2's D1, D2, N1; two parked tests; the grouping pass (your answer 659); the read chains' range
  arms and the `offset_of == 0` terms (S11); S16's list, first of all: the lint refuses a legal read of a structure's member beside a result that may be an argument's cell (no
  test has one; the narrower rule is saved and is yours to allow, question 795).
- **Part M:** `argv[i]` outside `main` fails `lifetime`; the argument strings are not modelled (581).
- **The checker crashes** on an `ensures` nested about 205 levels deep in an ordinary function.
- **What S12 leaves** (fail closed): a `return` in a loop that reads through a parameter the function assigns is still `permission` at the read (on the page). The lint only (`m4.8.md`, "From S12"): it refuses a plain block with an array of structures that ends in a `return`, `continue` or `break` in a loop with a `return`, and such arrays in
  braced `switch` cases there; it does not read a plain local's scope exit at a `return` outside every loop, nor an array's at a `break` (tests guard both). Silver's loop detector on an edge that leaves one loop and enters another (`m8.md`): one two-loop text would settle it.

## 6. Process notes

`internal/notes/process.md`. From M4.7 session 5 (its block there): [a cut of the whole tree takes other agents' half-written files]; [name in a merge's briefing the flag that has two meanings: git merges its readers without a conflict]; [prove a pin move in a tree with its own EDG checkout]; [let the auditor run the lint in progress over its probes]; [run VeriFast on an original before writing what it does]. From M4.6 session 11: test a rule about text against a generated comparison before its code exists, and write it as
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

M4.7's is in its own handoff. M5b session 3's, by its plan's §9: met (its status entry says what ran at which tip). The next session's is in its own plan.

## 8. Questions for the owner

None is open. Your answers of 2026-12-24 (1028 to 1030, on vlibc) are in `internal/questions.md`, "M5b session 3", with 1031 and 1032, which went to the plan's default without an answer (§2 step 2). M4.7's (738 to 827) are in its own files.
