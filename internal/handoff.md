# Handoff after S16 session 2 (2026-12-23): S16 is closed, two unsound verdicts are fixed on its branch and wait for your fast-forward of `main`; M4.7 session 4 and M5b session 1 were running on their branches at this close

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**This file is written on the branch `s16` and becomes `main`'s when you fast-forward `main` to it** (§2, step 1). Two rows run on branches of
their own: **M4.7** (branch `m4.7`, session 4; `git show m4.7:internal/handoff.md`) and **M5b** (branch `m5b`, session 1; `git show
m5b:internal/handoff.md`; `.claude/plans/m5b-edg-fork.md`: three sessions in the EDG fork, likely four, no cerastes code, then the pin move).

**S16 fixed three defects older than the rows that found them, and one more it found itself.** All are on `s16`:
- **Question 727 (unsound, Commit 1 `d3665a8f`):** a caller that dropped a block handed back by a function without a body, beside an
  `owning` parameter of the same type, was reported as verified. It is reported now.
- **Question 792 (unsound since 2026-11-09, found by S16, Commit 1):** a fact about `*r` in the contract of a function without a body
  was stated about another variable where the result may be one of several `owning` arguments, so a caller's false check verified.
- **Question 763 (fail closed, Commit 2 `597cf2af`, 2m `6073101b`):** a loop beside a structure pointer that may be null no longer reports a
  false `permission`.
- **Question 671 (fail closed, Commit 3 `c820ad4f`):** a wrong program whose callee keeps a lent string or constant-array cell gets its
  `permission` error instead of an internal check, where the program declares a predicate or tests the alias first.
- **Commit 1m (`aab829c3`, `1d112605`):** six tests for rows of Commit 1 that no test guarded, and a gap closed in the lint's rule against 792's form.

**`main` and `m4.7` report wrong programs of the first two kinds as verified until they take this branch.**

**One more unsound form is open on `main` and on `s16`: question 747** (since decision 0043; found and closed by M4.7, commit `eeaa315d` on `m4.7`; run
again on `s16`'s build at this close). A call of a function that has **no contract** is refused, except where its signature has a structure (or a parameter has a marker): then
the caller keeps what it knew. With `void touch(struct pt *p);`, the program `a.x = 1; touch(&a); CERASTES_CHECK(a.x == 1);` is reported as verified. §2, step 3.

**A session that merges `main` after that expects exactly these older programs to change their Viper:** for S11, `internal/pending/s11/s1/`
`va-list.txt` (38), `vb-list.txt` (52); for S16, `internal/pending/s16/s1/` `va-list.txt` (5), `vb-list.txt` (106), `vc-list.txt` (none); and the
self-test cases of the `*-selftest.txt` files beside them. M4.6's sessions 10 and 11 change no Viper; a test newly refused by
`config_macro_read` or `ambiguous_source_text` is a finding for the owner, fail closed.

## 1. State

- **Git.** `s16` = the close (documents) over a merge of `main` (`6444c041`, documents only) over the session's records (`4f8d90c5`) over `1d112605` and `aab829c3` (Commit 1m) over `4a2a19c0`
  (Merge M: `ff30f999`, M4.6). `main` fast-forwards to `s16` as long as it stays at `6444c041`. **Nothing pushed by the session.** `origin` has older
  states of `s16`, `s16-c`, `s16-next`.
- **The full check:** **red, on two Silicon timeouts under load; every other result is green.** `CERASTES_LONG=1 scripts/check.sh` at `1d112605` (the last code change) on clang4, 64 jobs, load
  about 290, 03:40Z to 05:46Z: 32,101 passed, 2 failed, 12 skipped (11 macOS-only tests and VeriFast's unported originals). The two, `tests/long/vlibc/string_cxx_strcmp.cpp` [C++20] and
  `string_strcmp_equal.c` [C23], were stopped at their own limit of 900 s; run alone on the workstation they pass in 157 s and 219 s (the second in both modes). Their Viper is byte for byte the one of before S16.
  `check.sh` stops at a red test stage, so its later stages ran with a script cut from it, in the same lane on the same output (to 06:29Z): Viper lint (13,086 files), VIR self-test (4,890 and 1,418 cases),
  token table, walker oracle, docs: all green. Logs and the script: `internal/pending/s16/s2/full-check/`, `internal/pending/s16/tools/rest.sh`.
- **The merge's proof** (`internal/pending/s16/s2/edg-backend-report-13.md`): on the merged build every program that M4.6 did not edit has the
  Viper of S16's own build, byte for byte; every rejection is the same; M4.6's two new diagnostics refuse none of S16's tests.
- **CI, read on 2026-12-23 at 02:35Z through the public API** (the causes are in the job logs, which need a login; `gh` is not logged in on this
  machine): the push run of `ff30f999` (51188309442): 8 of 12 jobs passed, `macos-27-tests-3-of-4` **failed**, the other three macOS test jobs were
  cancelled after 23 to 28 minutes. The nightly of `119d3d93` (51086830365, before M4.6's merge): nine Linux test jobs, two macOS jobs and the WSL
  job failed, five macOS jobs cancelled. S11's own full check was red on seven Silicon timeouts under load; whether these are the same is not known.
- **Pins:** EDG `f6ef17b29e` (`m4.7` pins `0fb5ec0fc8`), Silicon `6b540aa45e`, vlibc `3e4d20f`: unchanged.
- **The EDG fork** is M5b's now: its state is in that branch's handoff.
- **Machines:** this workstation and the box are clean of S16: no process, container, zombie, lane or bundle. Kept: the worktree `.claude/worktrees/s16` with its `build/` (1.5 GB; until `main` holds `s16`: §2, step 4).
  M4.7's and M5b's worktrees, `refs/tmp/m4.7-*`, processes and containers are theirs; M5b runs EDG suites on the box since 06:30Z, M4.7's full check follows.
- **What S16 left:** records 0054 item 7, 0055 item 3, 0065 item 19d, 0075 item 9 (each "Amended by" or "in S16"); the Memory page;
  `internal/questions.md` "S16 session 1" and "S16 session 2"; the notes `m8.md`, `m4.8.md` ("From S16") and `m4.7.md` ("From S16, for Merge M");
  `internal/pending/s16/` (reports, audits, probes, lists, the saved lint patch).

## 2. Owner steps

1. **Take the fixes into `main` and push:** `git -C /home/matt/Documents/cerastes/cerastes merge --ff-only s16` (the main checkout is on `main`),
   then push `main`. If `main` has moved again and git refuses, say so to any session: it is a merge of documents.
2. **Then tell the M4.7 session to merge `main` again:** its branch merged the older `main` (`b0b4fb58`) and reports the wrong programs of 727 and 792 as
   verified until it does. What that merge needs is in `internal/notes/m4.7.md`, "From S16, for Merge M" (its branch's handoff names the list, and S16 told its session on 2026-12-23). M5b changes no cerastes code and only merges documents.
3. **Decide how the fix of question 747 reaches `main`** (§8, first question; unsound until it does), **and answer M5b's question 1010** (§5, second item; unsound too; its options: `git show m5b:internal/handoff.md`, §8).
4. **Delete when you like:** on GitHub the working branches `s16-c` and `s16-next` (all of it is in `s16`): `git push origin --delete s16-c s16-next`, and `s16` (an
   older state) once `main` is pushed;
   once `main` holds `s16`, the worktree `.claude/worktrees/s16` and the branch `s16`.
5. **Log `gh` in on this machine** (`gh auth login`), so that the next session can read why the CI jobs of §1 failed.
6. **Review** `internal/questions.md`: "S16 session 1", above all **789** (§8), and "S16 session 2"; "The planning of M5b", 1004 to 1009 and its last two
   items; "M4.6 session 11" (682, and the exact form of question 679's rule); "The planning of S16", 782 to 785.
7. **After each M5b session:** push the fork when the session asks (`git -C ~/Documents/compiler push cerastes-verifier cerastes`) and merge `m5b`
   into `main` (documents only).
8. **When M4.7 is in `main`:** a planning session for M5b's pin move (your answer 1001), from `internal/notes/m5b.md`.
9. **Question numbers:** M4.7 goes on from 800 once it passes 749 (S11 took 750 to 772, S16 780 to 798); M5b has 1000 to 1049.
10. **File** `internal/edg_bugs/0024` upstream when you like. It blocks nothing: cerastes refuses the text. M5b's session 2 runs 0023's and 0024's
   reproducers again on the new upstream.
11. **When you like, a side session: the parallel lint** (your request of 2026-12-19; `git show 119d3d93:internal/handoff.md`, §3, last item).

## 3. The next session's first steps

**S16 leaves no row open.** Running: M4.7 session 4 (resumed after the out-of-memory kill of 03:25Z, §4) and M5b session 1, each from its own branch's handoff. Then `plan.md`'s order: M5b's pin move once M4.7 is
in `main`; S12, S13, S14 and S15 at any time before M4.8, each with a planning session first; S10 after M4.7 and the pin move. **Whichever session reads this first:**
- **CI** (§1), macOS included: read the failed jobs. A macOS-only refusal of an existing must-verify test by `config_macro_read` or
  `ambiguous_source_text` is a finding for the owner (fail closed). If `merge_sort_array.c` is still refused there, the name clash was not the
  cause (inferred from the log, never seen on a Mac).
- **Raise two time limits** (tests only, no `expect:` line): `// timeout: 900` to `1800` in `tests/long/vlibc/string_cxx_strcmp.cpp` and
  `tests/long/vlibc/string_strcmp_equal.c`, as M4.6 did for their must-fail twins. They were the two failures of S16's full check (§1), and each
  full check at 64 jobs risks them again. Whichever session next runs `check.sh` does it before the run.
- **When a pin of EDG, gcc or clang moves:** run the comparison of the three front ends again (`internal/pending/m4.6/s11/compare/README`).
- **Carried should-fix items of M4.6** (none unsound): `git show f399732b:internal/handoff.md`, §3.
- **A frozen binary or a build directory from before 2026-12-22** names `/home/mborland` and does not run here: build again. Outputs (Viper, maps,
  logs) compare after the path change.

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
  down: run a batch of large programs inside a memory-limited slice (M4.7's tool: `build/m4.7/s4/tools/memrun` in its worktree). *The old computer*
  (`mborland@192.168.1.167`): **not used** (it crashed again at the start of the load test of 2026-12-22). *The box* as before.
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

`internal/notes/m8.md` (its last blocks, "From S16", "From S11" and "From M4.6 session 11", the newest), `internal/notes/s14.md`, `s15.md`,
`m4.8.md`, `m4.7.md`, `s12.md`, `s13.md`, `s9.md`, `m5.md`, `m4.5f3.md`. M4.6's "Not built" list with its homes is record 0075's; what M4.7
carries is in its branch's handoff. On this branch's code:
- **Unsound, open on `main` and `s16`:** a call of a function without a contract whose signature has a structure (question 747; closed on `m4.7`, §2 step 3).
- **Unsound, open on `main` and `s16`, and by M5b's handoff at `m4.7`'s pin (question 1010, found by M5b):** EDG drops the contract `P` of `bb` in `CERASTES_REQUIRES(P) void aa(void), bb(void) CERASTES_ENSURES(1);` when `aa` was already declared with `P`; a caller of `bb` that breaks `P` verifies (branch `m5b`, `internal/pending/m5b/s1/probes/lead-hole2/`; run again on `s16`'s build, C23 and C++20). Fixed in the EDG fork, so closed by M5b's pin move.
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

`internal/notes/process.md`. From M4.6 session 11: test a rule about text against a generated comparison before its code exists, and write it as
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

S16's, by its plan's §7: met but for one point: the full check did not end "all green" (§1: two timeouts under load, each passed alone; the later stages green, run on their own). Commits R, 1, 2 and 3 are on the
branch, each Viper list exact, each audit passed; C2 was built (the alias the caller tests first), beside the predicate case; all 92 new test files of the row passed in each of their modes; the two end-to-end programs, `owning_param_nobody_leak.c` (`leak`) and
`heap_loop_null_root_receiver.c` (verified), give their results in C23 and C++20.

## 8. Questions for the owner

**747: how does its fix reach `main`?** *Soundness:* **unsound** on `main` and on `s16` until it does. The defect is older than both rows (decision 0043). M4.7's session found it, closed it
on its branch (`eeaa315d`; its audit is M4.7's; `git show m4.7:internal/questions.md`, "747") and asked you on 2026-12-23; no answer had come at this close. A function without a contract may not be called,
since nothing says what it changes; where its signature has a structure, or a parameter has a marker, the refusal is skipped and the caller keeps what it knew, so a false check after the call verifies (the
program is above, before §1; run again on `s16`'s build).
- **(a) With M4.7's merge into `main`:** no extra work; `main` keeps the hole for as long as that row runs.
- **(b) Now, as a commit of its own on `main` (recommended):** a trial merge of `eeaa315d` onto `main` and onto `s16`, nothing committed, met one conflict, in the text of `verifying.adoc`.
  It needs its tests, a run of S16's 92 new test files against the new refusal, and a full check on that tree.
- *Default while you have not answered:* (a), because (b) puts a commit on `main`, which is yours to say.

**789 is taken by default, yours to change** (`internal/questions.md`, "S16 session 1"). *Soundness:* none either way; it is a question of time. Three calls, in one
caller, of a function without a body on the addresses of real cells take Silicon 121 seconds, against the 60 seconds the plan allowed (two calls 34 s; three calls with
`NULL` arguments 12 s; three calls where nothing can cover the result, accepted today, 40 s). You were asked on 2026-12-22 and did not answer within 15 minutes.
- **(a) The fix stays (taken, recommended):** the program verifies, slowly; it is parked with its time and listed for M8 (`internal/pending/s16/s1/parked/`).
- **(b) Such declarations are refused** with a diagnostic: also sound, and no slow case is left, but every correct program of that shape is refused, however few calls it makes.
