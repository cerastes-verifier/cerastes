# Handoff after M4.7 session 3 (2026-12-22): a function type can carry a contract (Commit 4), EDG pinned at the series that allows it (Commit 3), one wrong verification closed (Commit 3b); next: M4.7 session 4, Part C (function pointers in structures, globals and `static` locals)

**Who reads this:** every session of this row, all of it, after `CLAUDE.md`. It is kept short on purpose (owner,
2026-12-04: at most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner
questions). Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files),
`internal/questions.md` (every settled question) and in git. A session adds nothing here but its own state, steps and
open questions.

**This file is the branch `m4.7`'s.** `main` (`ff30f999`: M4.6 closed with its sessions 10 and 11, S11, the planning of S16) is merged into this branch since session 4's
first commit (Merge M). **S16** (branch `s16`) is not in `main` yet: it closes two unsound forms that `main` and this branch still have (questions 727 and 792); what its
merge needs here is in `git show s16:internal/notes/m4.7.md`, "From S16, for Merge M".

**M4.7 makes C function pointers verifiable**: a function type carries a contract, written on its typedef; a call
through a pointer is checked against it; the place where a function becomes a pointer is where cerastes proves that the
function meets it. The plan: `.claude/plans/m4-7-function-pointers.md` (nine sessions, likely eleven); the rule:
**`internal/decisions/0076-function-pointers.md`, which wins over the plan**. **3 sessions of 9 (likely 11) used**; the parts of the
plan's sessions 1 to 4 are done.
- **Commit 3, Part E** (`8d1a8f55`): EDG pinned at `0fb5ec0fc8`, a series of five commits that lets a registered attribute stand on a
  typedef of a function type. Nothing cerastes emits changed.
- **Commit 3b** (`b939e061`, question 736): a wrong program that verified, on `main` too, is refused: this file has two structures without a
  tag and with the same members, hands out a `static` one, and a function of another file returns it as the other.
- **Commit 4, Part B** (`3bf88bf8`): contract types. `typedef bool keep_if(int x) CERASTES_REQUIRES(x >= 0) CERASTES_ENSURES(r, !r || x > 0);`: a call
  through a `keep_if *` is checked against the contract, a function is proved to meet it where it becomes one, the user writes
  only `keep != NULL`. Page: "Annotations", "Contracts on function types".
- **Audits:** the fork series, 736 (two rounds) and Part B (190 programs): after the fixes no wrong program of theirs verifies but one form, question 738 (§8), older than this row.

## 1. State

- **Git.** Branch `m4.7` (worktree `.claude/worktrees/m4.7`) = session 2's close `d38b89dc` + `8d1a8f55` + `b939e061` + `3bf88bf8` + the
  close. **Not pushed.** `main` cannot be fast-forwarded to this branch before Merge M. The branches `m4.6` and `s16`, their worktrees and the main
  checkout were not touched.
- **The full check** (`CERASTES_LONG=1 scripts/check.sh`, on the box, 24 jobs, at `3bf88bf8`, 19:04Z to 21:20Z): **red on one Silicon timeout that is not this row's**: 32,723 passed, 1 failed, 12
  skipped (native-ok clang and GCC 6,317 each). The one is `tests/memory/negative/heldgroup_lend_strcpy_into_range_param_wrong.c` in C++20 (300 s on the loaded box): question 681, the same as in M4.6's session 10;
  your answer to it (move it to `tests/long`) is on the branch `m4.6` and arrives with Merge M. Its Viper is byte-identical to the one before this session; the test passes alone on the same build (both modes in 36 s together).
  `check.sh` stops at a red tests stage, so its later stages ran on their own on the same build: all green: the Viper lint 13,512 files clean; the VIR self-test 4,869 passed of 4,869, its
  lint clean; the token table, the walker oracle (136 goldens, 1,924 facts) and the docs clean; the harness's own tests had passed in the first part; the long tier ran.
  Logs: `internal/pending/m4.7/s3/box-full-check.log.gz`, `box-rest-stages.log.gz`.
  The close commit after it holds documents only.
- **The proofs** against the baseline at `c17d04a6`: 13,376 existing regenerated files byte-identical at each of the three commits; the rejection
  corpus differs by new tests, F3's flip and two reworded messages (named in Commit 4); the VIR self-test 4,869 lowering and 1,493 rejection cases, 0 problems.
- **CI:** nothing of this branch has run there.
- **Pins:** EDG `0fb5ec0fc8` (**moved by this session; you pushed the fork**), Silicon `6b540aa45e`, vlibc `3e4d20f`.
- **The fork.** `~/Documents/compiler` is on `cerastes` = `c7c4769bca` (the merge of `cerastes-fntype`; pushed; your checkout was fast-forwarded to
  it). The series' worktree `.claude/worktrees/m4.7-fork` is kept without its `build/` until the row's close (nothing planned needs it).
- **Machines.** *This workstation:* no container started, no process left. Removed: three side worktrees (`m4.7-edg` among them), seven refs under `refs/tmp/`, the frozen binaries, the agents'
  scratch (4 GB), the `build/` of `m4.7-fork`. Kept: this worktree's `build/` (session 4 builds there, at the new pin). A few small `/tmp/cerastes-*` directories cannot be told apart from the other
  sessions': left. *The box:* the container `m4.7-s3-check` (`--init`) and its predecessor removed, none kept; the EDG suites' directory (9.8 GB), the series' clone, bundles, logs and outputs deleted; no zombie before or after. Kept: the lane `~/cerastes-m4.7/base`, at `3bf88bf8`, built.

## 2. Owner steps

1. **Answer §8** (738, 740): neither blocks session 4; 740 decides which small forms it builds.
2. **Review** `internal/questions.md`, "M4.7 session 3" (733 to 743; the next free numbers are 744 to 749, then 800).
3. **Merge `m4.6` into `main`** when it suits you (that session's handoff, §2, says how): session 4 then opens with Merge M. Nothing of this branch to push: the fork is pushed.
4. **Start the next session:** `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7 && claude --agent
   orchestrator --model opus --effort xhigh`, first message `M4.7, session 4, from Part C
   (.claude/plans/m4-7-function-pointers.md)`.

## 3. The next session's first steps (session 4: Part C, the plan's §5 "Part C"; Commit 5)

- **Merge M first, if `main` holds M4.6's close** (`git log main`; on the branch `m4.6` it is `f399732b`): `git merge main` here, never a rebase; the plan's §0 says who resolves each file; then the build, the
  baseline at the merged tip, this row's tests. If `main` does not hold them yet, go on without the merge: the plan wants one.
  *Known already* (a trial merge with S11, session 2): conflicts in this file, `internal/questions.md`, `internal/status.md`, `plan.md`,
  `scripts/test_lint_viper.py`, `src/viper/selftest.cpp` and `src/viper/selftest_cases75.inc`, a name both branches took: ours becomes the next
  free number (`main` has 75 and 76). S11 and this row both changed `src/vir/lower.cpp`, and S16 changes it too (`closure_cover`, the lend rows): git merges it
  without a conflict, so the auditor reads the functions both changed. S11 changes emitted Viper: `internal/pending/s11/s1/` `va-list.txt`,
  `vb-list.txt`, `va-selftest.txt`, `vb-selftest.txt` (in `main`) say which files may differ; S16's close adds its own lists.
- **While another orchestrator is live** (`pgrep -af 'agent orchestrator'`, its directory in `/proc/<pid>/cwd`), the plan's §0 "Beside
  M4.6's session 10" binds: at most 5 verifier runs and never more than 12 minus `pgrep -c java`, no watchdog, no local
  `check.sh`, nothing of ours on the box beside another session's full check: **look at `docker ps` there before every run** (session 3 overlapped M4.6's).
- **Read** record 0076 (item 9; item 8's rules (A) to (C)), `internal/notes/m4.7.md` "Session 2" and "Session 3" (every line that says "Part C"), the plan's §5 "Part C",
  §7 to §9, F4 in its §1.
- **Part C is prepared:** the spike S62 (b) ran (every shape verifies, every twin fails; in C23 and edited Viper, not through the real encoder or lint), its tests are
  written (`internal/pending/m4.7/s3/part-c/tests/`, 135 files, all predictions), F4's list is made by rule, the open points have defaults (743): `internal/notes/m4.7.md`
  "Session 3", "Part C is prepared". **Its first step:** time six of the spike's programs on a quiet machine (742). What is left: the code (edg-backend, il-analyst, lint-owner), the
  runs, Audit C, Commit 5.
- **Part C also builds** the owner's 722 (b), a user predicate over a structure with a function-pointer member (half a session, sized in
  `internal/pending/m4.7/s2/il-analyst-report-2.md`): plan it as a commit of its own after Commit 5. Its shape in a recursive predicate is spiked too (the notes say what is missing among the tests).
  Your answer to 740 decides whether the C++ `auto` local goes into Part C (20 lines) and strings get a half session after it.
- **The baseline and the snapshots:** `internal/pending/m4.7/s3/tools/` (`mkwt.sh` builds a frozen worktree of a revision,
  `baseline.sh`, `snap.sh`, `cut2.sh`, `land.sh`; for the box `internal/pending/m4.7/s3/box/`): change the session's directory in them first.

## 4. Rules for every session

- **The rules live in three places:** `CLAUDE.md` (invariants, commands, conventions), `plan.md`'s "Session protocol"
  (planning, running and cleanup rules; the consumer rule in M4), `.claude/agents/orchestrator.md` (the execution
  session's standing rules: reading, questions, audits, commits, stopping, cleanup, document budgets).
- **The owner's 15-minute rule (2026-12-09):** "In the future if it's more than 15 minutes waiting on me for an answer
  just proceed with the recommended one and log it": a question that waits on the owner more than 15 minutes gets its
  recommended (fail-closed) answer, built and logged in `internal/questions.md` and the status entry for review; a stop
  with no fail-closed option still waits.
- **Machine limits (owner, 2026-12-06, after the workstation was OOM-killed):** at most **12 concurrent verifier runs
  across all agents together** (a `cerastes verify`, a Silicon JVM, a `run_tests.py` or `viper_mutate.py` worker each
  count); batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`, never a bare `&` loop; the orchestrator gives
  each agent its share in every briefing and watches `pgrep -c java`. **One `run_tests.py` runner at a time.** A
  mutation lane keeps its Viper in a private `--vpr-dir`. **Run every lint with `CERASTES_JOBS=1`.** **No-Silicon
  probes go through the regeneration hook** (`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py`).
  If the desktop dies, resume with `--resume`. **The owner's rule (2026-12-16): "if you kill a run make sure that you
  cleanup everything"**: after any stopped or timed-out run, check `ps` for its z3/java and kill the process group; run
  direct Silicon under `setsid` or GNU `timeout`; budget by memory too (about five `strcmp`-heavy runs at once on 29
  GB). The watchdog in `internal/pending/m4.6/s3/` (`watchdog.sh`) kills orphaned provers: start one per session when
  no other execution session runs, none otherwise (the plan's §0: **one per machine**, its emergency rule kills the
  largest Silicon of any session); its argument is its life in seconds; stop it at the close.
- **The machines since 2026-12-22 (the owner moved the work to a new workstation; this bullet wins over every older number, in this
  file and in the plans):** *this workstation* (32 threads, 58 GB, `/home/matt`; read `/home/mborland` as `/home/matt`): at most
  **20 concurrent verifier runs across all sessions and agents together, or 10 `strcmp`-heavy ones**; where a plan says "12 minus
  `pgrep -c java`", read 20. *The old computer* (`mborland@192.168.1.167`, 16 threads, 31 GB) is a permanent test machine: the
  bullet above holds there (12, or 5 heavy), in a lane of our own, never in the owner's checkouts. *The box* as before.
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
  the blocking list. **Give each pin set to one agent** (session 5 asked two test-mutators for the same re-read pins
  and got an exact duplicate).
- **Questions:** the advisor first; a question that blocks a commit or a part goes to the owner the moment it blocks;
  the rest at the close, each in full: whether it is fail closed or unsound first, the facts, every option with its
  consequence, a recommended default. **Never the question dialog (`AskUserQuestion`): it blocks the whole session
  until answered** (session 7 lost seven hours to one at 05:43Z while the owner slept). Always, present or away: a push
  notification, the question in text in the session, a 15-minute background timer (`sleep 900` with
  `run_in_background`), work on meanwhile; at the timer, build the recommended fail-closed answer and log it (the
  owner, 2026-12-19: "I still like the push notifications ... I just want them to expire after 15 minutes").
- **Tests:** on this workstation or the box, whichever is faster; the plan lists every run; `check.sh` once, after the
  last code change; the box has no job cap from 21:00 to 05:00 UTC (24 jobs outside it) and is shared with others' CI
  (its load reached 1,300 on 2026-12-17/18 and 1,500 to 2,600 on 2026-12-19 from 29 drone containers: choose the
  machine by load, not cores; check `uptime` and `free -g` first; the owner, 2026-12-18: in the uncapped window use as
  many jobs as memory allows, not just 24; 2026-12-19: more than 24 at the weekend if the load is low; session 6 ran 80
  of 172 cores (251 GB) and three `strcmp` long-tier runs passed 900 s, though they finish within 459 s on a quiet
  machine and session 5's check at 48 jobs was green: the cause is not confirmed; their limit is now 1800 s); the
  recipe: `internal/pending/m4.7/s1/briefings/box.md` (session 1's briefing, in phases: phase 1 made the lane, a later
  session starts at phase 2 with its own hashes and names; `internal/pending/m4.7/s2/briefings/box.md` is session 2's; a
  bundle into **this row's lane `~/cerastes-m4.7/base`**,
  `docker run -d --init`, `scripts/bootstrap.sh --build-only`, then `CERASTES_LONG=1 scripts/check.sh`); clean up
  wherever it ran.
- **The EDG fork:** edited only in a worktree of `~/Documents/compiler` (the clone's own checkout is the owner's); a
  build against it with `CERASTES_EDG_SRC` only in a cerastes worktree of its own; the EDG suites on the box by
  `internal/notes/side-sessions.md` lines 59 to 125, never beside a box full check; never rebase or force-push; the
  upstream merge is M5b's (question 579); the owner pushes. A fork change beyond record 0076 item 12 is a stop.
- **vlibc:** edited only in its working clone `/home/mborland/Documents/cerastes/vlibc`, by one owner at a time; a
  build against an unpinned vlibc with `CERASTES_VLIBC_SRC` only in a cerastes worktree of its own; commits local and
  without attribution; the owner pushes vlibc before a cerastes commit that pins it (`scripts/vlibc_tree.py check`).
- **Audits and commits by snapshot** (`internal/notes/process.md`): each item's snapshot cut through a temporary index,
  its audit on an audit worktree (`git worktree add --detach`, `third_party/*` and `build/edg`, `build/tools` symlinked
  to the main worktree's, the frozen binaries and a `build/env.sh` pointing at them). A lint audit's oracle is the base
  lint. Audits first, the mutation lane after. A cut script builds the commit object, the assembled tree is checked in
  a detached checkout (`scripts/format.sh --check`, `run_tests.py --check-headers`), then it lands.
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

`internal/notes/m8.md` (its last blocks are the newest), `m4.8.md`, `s9.md`, `s12.md` to `s15.md`, `m5.md`, `m4.5f3.md`; M4.6's "Not built" list with its homes is record 0075's. From `main`'s handoff (Merge M):
- **Unsound, S16's** (not in `main` yet): 727 (a dropped block beside an `owning` parameter of a function without a body) and 792; fail closed, S16's too: 763, 671.
- **The two readings of a program** (decisions 0074 item 18 and 0011 item 4; unsound in principle, no known case): the refusals rest on a table of how EDG, gcc and clang read a text; the lasting fix is a scan of the front end's tokens (M8). Stated, not
  refused: a `__LINE__` formed by pasting, two identical headers with `#pragma once` and one modification time, a build in a GNU mode or with `-trigraphs`; the feature-test, instruction-set and C++ library configuration macros.
- **Over-refusals a user can meet** (fail closed, on the page): `git show ff30f999:internal/handoff.md` §5 (every `__LINE__`, a comment that runs on after `#include <x.h>`, ...). Rule P's homes, question 668's limits, S11's false alarms, the lint's open items: the same place.

This row's
(details and probes: `internal/notes/m4.7.md` "Session 2" and "Session 3"):
- **Unsound in principle, older than this row:** a handed-out `static` local seen from two files (question 726: stated on the page "Verifying a
  program", fixed by M6's contract manifest); a function of another file that returns this file's `static` as another type through a
  `void *` (question 738, §8). A leak beside an `owning` parameter of a function without a body (question 727) is S16's.
- **Stated limits of record 0076 item 8:** a recursion that closes only through another file is not detected; two `owning` `static` locals over two
  declared-only calls that each return an owned object get no answer in minutes.
- **Older, fail closed, home M4.8:** two objects made and destroyed by declared-only functions end in an internal error (exit 3);
  a function that gives an object away beside a file-scope variable it holds is refused; four kinds of owned outputs in one
  function get no answer in 300 s.
- **What S62 (c) does not carry** (Part N1 spikes it or refuses it): two instances in one contract with a loaded pointer among
  them, two places with `*n == *m`, a predicate loop beside `owns(*n)`, the call through a pointer inside the by-reference filter.
- **For Part C, or it opens a hole:** rule (C) of item 8 tells two function-pointer types apart by identity, and another file sees one C type: widen the test
  (`vir.cpp` `same_for_output`) in the commit that accepts a cell of a function pointer, with its must-fail tests (`internal/notes/m4.7.md`, "For Part C").
- **Slow, older than this row:** a local `const` table of 16 integers read at a symbolic index takes 37 s (record 0075; `internal/notes/m8.md`); a table of 16 function pointers will cost the same.
- **The lint** refuses valid units that no test may have (else `check.sh` is red; `internal/notes/m4.8.md`); it cannot see a marked clause of a contract type that the typedef
  did not write, nor a wrong integer range on an unmarked line of a type without an implementer (Audit B did not reach the second: Audit C's list).

## 6. Process notes

`internal/notes/process.md`, "From M4.7 session 3". The ones session 4 needs: [a part's tests, lint and reader can be written while the last one is proved, in a
worktree of its own or outside the tree]; [the box proof of a commit object takes 12 minutes at 24 jobs: `box/README.md`]; [ask each audit for the open points
the last session left: one was a wrong verification]; [an agent that rebuilds `build/cerastes` breaks another's running comparison: copy the binary first].

## 7. Acceptance

Session 4's: Commit 5 (Part C) with S62 (b) read against the plan's table, the F4 flips and no others, Audit C; Merge M if it can be; the full check once after
the last code change; the cleanup on every machine; the status entry (60 lines at most) and this file (250 lines at most).

## 8. Questions for the owner

1. **Question 738: a function of another file that returns the wrong object through a `void *`.** **Unsound where that file breaks the trust, as before
   this row** (a wrong program can be reported as verified). Found by the audit of question 736 on 2026-12-22 and run
   (`internal/pending/m4.7/s3/probes/q738_this.c`, `q738_other.c`).
   - *The facts.* This file has two structure types without a tag whose members differ, `A` and `B`. It hands out the address of a `static A`
     (`A *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))`) and declares `B *get(void)` with the same contract. The other file, where `C1` and `C2` are its own
     spellings of `A` and `B`, writes
     ```c
     C2 *get(void) { void *p = where(); return p; }
     ```
     gcc and clang say nothing. cerastes takes the two results for two objects, so `a = get(); a->v = 1; where()->v = 0; CERASTES_CHECK(a->v == 1);` verifies. The check is false
     when the program is built with clang (`-O0` and `-O2`) or with gcc at `-O0`; gcc at `-O2` assumes that objects of two types are apart, and there it holds. cerastes refuses such a `get`
     when it verifies the other file; it trusts it when that file is never verified. Commit 3b closed the form that needs no `void *` (736).
   - *Options.* (a) State it, as the page "Verifying a program" does since this session: a function defined elsewhere is trusted to return an object of the type it
     declares. It is closed for a program whose files are all verified, since cerastes refuses that `get`; M6's contract manifest will say which files were. (b) Refuse every
     handed-out `static` local beside any function without a body whose output the cover does not list exactly, whatever its type. Closed; it refuses most files that hand a `static` local out and
     call another file, and it changes existing `expect:` lines (listed for you first).
   - *Recommendation:* (a), as you chose for 726. No default is taken: (a) is not fail closed, and it is how the code stands. No session waits for it.
2. **Question 740: three small forms of function pointers that are refused today.** **Fail closed** (each refused at its line, each with a test, the third with one written for Part C).
   - *Strings in a contract type.* `typedef int compare(const char *a, const char *b) CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b));` is refused, and so is a function
     whose contract holds `cerastes_string` where it becomes a pointer. A callback over strings is common C. *Cost:* about half a session, against the row's "9, likely 11": the ghost length of
     each string has to travel through the pointer, and an audit has to show that it is the caller's.
   - *`auto` in C++.* `auto p = inc;` for a function pointer is refused, for plain types too (in C23 it works). *Cost:* about 20 lines and their tests, inside Part C.
   - *A callback inside your own predicate* (your answer 722 (b), built after Part C): its value clause will be `p->cb != NULL` and nothing else. `p->cb == NULL`, `p->cb == f` and a getter that
     returns the callback stay refused. *Cost of these:* not sized; session 4 would size them with 722 (b).
   - *Options.* (a) `auto` with Part C, strings in a half session of their own after it, the third sized first and then asked again. (b) Only `auto`. (c) None: M8.
   - *Recommendation:* (a). *Default while you have not answered:* (c), all stay refused.
