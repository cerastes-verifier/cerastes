# Handoff after M4.7 session 5 (2026-12-23): every planned part of M4.7 Function pointers is built, after five sessions of nine; S16's and M5b's `main` are in it; next: M4.7 comes into `main` with `m5b` and `s12` (§2); then M4.7's sessions 6 to 8, planned on 2026-12-24 (`.claude/plans/m4-7-sessions-6-to-8.md`)

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner
questions). Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**This file is written on the branch `m4.7`** and reaches `main` with it (§2, step 1); where `s12`'s or `q1020-m47`'s own handoff differs, that one is newer. Two rows run on branches of their own: **S12** (branch `s12`: a `return` inside a loop) and **M5b's session 2** (the EDG fork; branch `m5b`).

**What M4.7 gives a user:** C callbacks are verifiable. A function type carries a contract on its typedef; a call through a pointer is checked against it; the place where a function becomes a pointer proves that it meets the type. The tutorial chapter "Function pointers" shows it; the rule is record 0076 (accepted). This session built:
- **arrays of function pointers** in every storage, `const` dispatch tables (`table[op](x)` needs an index in range, no null test), quantifiers over a table, functions that return a callback (`a40a667e`); a `const` table passed to a function, your 749 (`93c75ed0`);
- **a list taken by reference**: `cerastes_owns(*n) && nodes(*n)` for `struct node **n` (`017e865e`), with `&node->next`, `&s->head` and a local's `&head` as the argument (`8fa828d7`);
- **VeriFast's `byref.c` and `functions.c`** ported (`79df8bde`); the chapter (`e29ce979`).
- **Two merges of `main`** closed three wrong verifications on this branch: 727 and 792 (`8f347dde`), 1010 (`4121e306`, with the EDG pin `23c58997bf`). `accbd32e` is S12's longer time limit for the harness's Silicon runs (`3a7d461d`).

## 1. State

- **Git.** `m4.7` = session 4's close + this session's commits (`git log --first-parent 58d8bcb6..m4.7`). It holds `main` as of `a2c6abbe`. **Not pushed** since `ea9af945`.
- **The full check:** of `e29ce979` (the last code change; the box, 24 jobs, the long tier in; 2026-12-23, 19:38Z to 23:42Z): **red on one Silicon time limit under load, every other result green.** Tests: 36,732 passed, 1 failed, 12 skipped (native-ok: clang 7,070, GCC 7,070); the one is `tests/memory/negative/fnptr_str_compare_claims.c` in C23 (300 s; it passed alone on the box and on the workstation, 151 s for both modes). `check.sh` stops there, so the later stages ran from a script on the same output: the lint 15,248 files clean, the VIR self-test 5,144 passed and its files lint clean, the token table, the walker oracle, the docs: all green (`internal/pending/m4.7/s5/full-check/`). S12's session built the same code on its own: the same 15,248 Viper files, byte for byte.
- **The proofs**, commit by commit: no existing program's Viper changed but where a merge or the plan says so (the status entry); no wrong program is known to verify through this row's forms.
- **CI:** nothing of this branch has run there. **Pins:** EDG `23c58997bf` (on GitHub in the fork's `cerastes`), Silicon `6b540aa45e`, vlibc `3e4d20f`.
- **Machines.** This workstation: nothing of this session runs; `build/m4.7/s5` holds notes only. The box: the lane `~/cerastes-m4.7/base` stays (at `e29ce979`, built, EDG `23c58997bf`) for sessions 6 and 7; the container and every other file are gone.

## 2. Owner steps

1. **M4.7 comes into `main` through two other sessions, on your word to each of them** (as they report it; look at `git log main` to see how far they are):
   - **M5b's session first:** `main` fast-forwards from `a2c6abbe` to `m5b`, which holds `q1020-m47` (`876c57f6`: this row's checked code and the fixes of questions 1020 and 1021), when its own full check is through.
   - **S12's session second:** `s12` holds all three (`2107d8544d`), and its joint full check runs on the box since 2026-12-23, 23:09Z.
   - The EDG fork is pushed (GitHub has `707518db`, which holds the pins `23c58997bf` and `c8a18a5c47`; checked). Do not merge `m4.7` by itself: it lacks question 1020's fix.
   - If neither has happened: `git -C /home/matt/Documents/cerastes/cerastes merge --ff-only s12`, once `s12`'s handoff says that its check is green, then `git -C /home/matt/Documents/cerastes/cerastes push origin main`.
2. **No question is open** (§8). Look at 802 when you like, in `internal/questions.md`, "M4.7 session 5" (settled with the advisor).
3. **Then M4.7's sessions 6 to 8** (planned on 2026-12-24: `.claude/plans/m4-7-sessions-6-to-8.md`; three sessions, since your answer 806 takes both neighbours of 803). Start each in the worktree `m4.7` with `claude --agent orchestrator --model opus --effort xhigh` and the plan's name. Session 6 needs the joined tree: if `main` does not hold it yet, it tells you and after 15 minutes merges `s12`'s tip into `m4.7`. Review when you like the six points the planner settled (808 to 813, `internal/questions.md`). **After those sessions, the planning of M5b's pin move** (your answer 1001: right after M4.7), from `internal/notes/m5b.md`; it brings 744 and 745: a callback type that owns the structure it is a member of. Say so if you want the pin move first.
4. **Delete when you like,** once `main` holds this branch: the branches `q747-main` and `s16` (keep `m4.7` and its worktree for sessions 6 and 7); on GitHub `s16-c`, `s16-next`, `s16`.
5. **Carried from `main`'s handoff** (`git show a2c6abbe:internal/handoff.md`, §2): the review of the questions it lists (step 6), macOS CI after the push (step 5), `internal/edg_bugs/0024` upstream (step 10), the parallel lint as a side session (step 11).
6. **Question numbers:** M4.7 used up to 803; M5b has 1000 to 1049, S12 1100 to 1149.

## 3. The next session's first steps

`plan.md`'s order: **M4.7's sessions 6 to 8** (the plan `.claude/plans/m4-7-sessions-6-to-8.md`, whose §0 is the start: the merge of the joined tree, the bootstrap for the EDG pin `c8a18a5c47`, the baseline; then every stage of `check.sh` in parallel and question 738, unsound, before the rest), M5b's pin move, S10 Security evaluation, S12 (running), S13, S14, S15 at any time before M4.8, M4.8. Whichever session reads this first:
- **`main` holds question 1020's fix** if it came by `m5b` or `s12` (§2 step 1); if not, merge that first (§5).
- **S12 and this row are joined on `s12`** (`2107d8544d`, 2026-12-23; its lint admits this row's snapshot in a landing, read by an auditor there): sessions 6 and 7 start from the `main` that holds it.
- **CI** after the push, macOS included (`git show a2c6abbe:internal/handoff.md`, §1 and §2 step 5).
- **A full check on a loaded box** can still lose a test to `cerastes verify`'s own 300 s for Silicon (a `.vpr` self-test case has 1800 s since `accbd32e`): run such a test alone before you look further.
- **A user meets two limits of this row at once** (fail closed; `internal/notes/m8.md`, "From M4.7 session 5"): `push(&head, -1)` (a negative literal is no constant beside a list) and no list built by `push(&head, i)` in a loop. Both go to sessions 6 and 7 (question 803).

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
  (`mborland@192.168.1.167`; 16 threads, 31 GB): **not usable for a long run: on 2026-12-23 it reset twice under load, at about 19:51Z and at 21:36Z, the second time with overclocking off, five minutes into S12's full check. It boots again by itself or by hand and answers; the cause is not found.** Before that (owner, 2026-12-23: reinstalled, passed a one-hour load test, bootstrapped in
  `~/cerastes-lanes/base`), at most 12 concurrent verifier runs, or 5 heavy, over all workers together. **Workers synchronize among themselves by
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
- **Unsound on every version, being fixed: question 1020** (found by M5b's session on 2026-12-23): an annotation passed to a macro of the program that can see that it is empty for other compilers (`#define OPT(...) __VA_OPT__(+ 1)`, `return 1 OPT(CERASTES_CHECK(1));` verifies `r == 2`, the binary returns 1). The fix is on `q1020-m47` (with this branch's code) and is not in this branch.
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

## 7. Acceptance

M4.7's, by its plan's §10: record 0076 accepted, the row's planned parts closed in `plan.md` (sessions 6 and 7 are the owner's addition), the notes written, both extra worktrees gone (`m4.7-fork` removed at this close, its branch `cerastes-fntype` stays; `m4.7-edg` was not moved to this computer), the full check: §1. The next session's is in its own plan.

## 8. Questions for the owner

None is open. Your answers of 2026-12-23 to 738, 740, 789, 800, 801 and 803 are in `internal/questions.md`, "M4.7 session 5"; all but 789 are built in M4.7's sessions 6 to 8. The planning of 2026-12-24 asked you four more, all answered (804: the 24 `expect:` changes of 738's fix; 805: 801's two flips, and two different predicates too; 806: 803 with both neighbours; 807: the auditors' models), and settled six itself for your review (808 to 813): `internal/questions.md`, "The planning of M4.7's sessions 6 to 8".
