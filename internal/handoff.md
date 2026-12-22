# Handoff after M4.6 session 11 (2026-12-22): text that the front end, GCC and Clang read or evaluate differently is refused (questions 679, 683); two CI fixes (681, 682); the full check green; M4.6 is closed

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**This file is the branch `m4.6`'s.** At this close (2026-12-22, 22:00Z) `main` is at `47dbeef2` and already holds **S11** (merged, pushed) and the planning of
**S16**. Two sessions are live on branches of their own: **M4.7** (worktree `.claude/worktrees/m4.7`) and **S16** (worktree `.claude/worktrees/s16`). When you merge
`m4.6`, `main`'s handoff stays the running one and takes this file's §1, §2 and §5 for M4.6 (§2 step 1).

**M4.6 session 11** was the row's last (the owner, 2026-12-22). cerastes verifies the program its front end (EDG) reads; the user runs the one gcc or
clang reads. Where the two differ, a wrong program could verify, some of them with no macro trick at all. The session compared the three compilers
and now refuses every such text it found, with one new diagnostic, `cerastes-ambiguous_source_text`.

## 1. State

- **Git.** Branch `m4.6` (this worktree) = session 10's close (`c220ed2e`) + `e11f7819` (question 682), `2647c807` (681), `3a69b4aa` (679), `2e0ad030` (683), `72ca8497` (four of the new tests moved) + the close. **Not pushed, not merged.**
  It left `main` at `6e27aaf7`; `main` has nine commits since (S11's code, S16's planning). **No build and no test has seen the two together.**
- **The full check: green** at `72ca8497` (this branch's last code and tests), on the box with 64 jobs, 2026-12-22 16:35Z to 19:01Z: 31,519 passed, 0 failed, 12 skipped (tests for macOS only, and the VeriFast originals); 6,058 native runs each with
  clang and GCC; the VIR self-test's 4,802 cases passed; lint, token table, walker oracle and docs clean; the long tier ran ("check.sh: all green").
- **CI**, as read at 05:39Z on 2026-12-22: the run 50912549242 of `main`: every macOS job green, its one failure the C++20 timeout that `2647c807` repairs. The nightly 50848546754 (session 8's tree) had six red jobs: two timeouts and the macOS name clash repaired by `e11f7819`; a Silicon
  timeout of `tests/viper-smoke/memory/s61_c_memcmp_vacuity_fail.vpr` on macOS (600 s), one JVM warning line in Silicon's output (`comma_for.c`), and a
  package mirror's 403: these three are open and untouched. **Nothing of sessions 10 and 11 has run on macOS yet:** the first CI run after your push does. `main`'s later runs (S11's push, 51067152825, failed; the nightly 51086830365, still running at 21:54Z) were not read here: they are S16's first step.
- **Pins:** EDG `f6ef17b29e`, Silicon `6b540aa45e`, vlibc `3e4d20f`: unchanged.
- **Machines.** The box: no container, process, bundle or zombie of this session; the lane `~/cerastes-e1e2/base` stays, now at `72ca8497` (5.9 GB with its build: the next check starts from it). The workstation: no process and no
  worktree of this session but this one; `build/m4.6/s11/` is deleted. This worktree and the branch `m4.6` are yours to remove after the merge.
- **What session 11 left:** decision 0074 item 18, "The rule for them" (texts read in two ways: (1) to (6)); decision 0011 item 4's last sub-item (constructs evaluated in two
  ways: (a) to (j)); `internal/edg_bugs/0024` (confirmed on upstream main, for you to file); `verifying.adoc`, two new sections; `internal/questions.md`
  "M4.6 session 11"; `internal/notes/m4.6.md` "Session 11", `m8.md` "From M4.6 session 11", `process.md`; `internal/pending/m4.6/s11/` (the reports, the audits and their
  probes, the comparison's tools, the briefings, `status-details.md`, the state log).

## 2. Owner steps

1. **Merge `m4.6` into `main`, then push.** Six documents conflict, no code (`git merge-tree` at this close): this file, `internal/status.md`, `internal/questions.md`, `internal/notes/m8.md`, `internal/notes/process.md` and `plan.md`. In each, keep
   both sides' sections; in this file keep `main`'s text and add M4.6's §1, §2 and §5. M4.7 and S16 merge `main` themselves before their own full checks and should be told that `m4.6` is in. The merged tree needs a build, a regeneration (§3) and a
   check of its own; the first CI run after the push gives one, macOS included.
2. **§8:** no question of M4.6 is open (683 answered: (a)).
3. **Review** `internal/questions.md` "M4.6 session 11": built without you after 15 minutes, 682 (683 you have since confirmed); settled with the advisor, the form of question 679's rule and the shapes
   beyond your list; by the orchestrator, the changed check in `heldgroup_lend_strcpy_into_range_param_wrong.c` (same error, line and category; §8's note).
4. **File** `internal/edg_bugs/0024` upstream when you like; `internal/notes/m8.md` lists nine more EDG differences, none checked on upstream main.
5. **CI after the push** is the first macOS run of `config_macro_read` and `ambiguous_source_text` (§3).

## 3. The next session's first steps

- **M4.6 has no further session.** M4.7 and S16 run now; the other rows are in `plan.md`'s order.
- **After the merge, regenerate first** (`scripts/regen_vpr.py` and `scripts/rejections.py`): the Viper of the programs S11 lists may differ from this branch's tip (`internal/pending/s11/s1/va-list.txt`, `vb-list.txt`), nothing else. A test newly refused by
  `ambiguous_source_text` or `config_macro_read` is a finding for the owner, fail closed. A read-only search at 21:56Z of the new or changed tests of `main` (69), `m4.7` (574) and `s16` (84, `main`'s among them) found nothing the new rules look for.
- **CI first** (whichever session runs next): the push's run, macOS included. A macOS-only refusal of an existing must-verify test by one of the two rules is a finding for the
  owner (fail closed). The macOS static job should be green for the first time in days (`e11f7819`); if `merge_sort_array.c` is still refused there, the name clash was not the
  cause (inferred from the log, never seen on a Mac).
- **When a pin of EDG, gcc or clang moves:** run the comparison again (`internal/pending/m4.6/s11/compare/README`).
- **Carried should-fix items** (none unsound): the three open CI failures of §1; the parked macOS pins (`internal/pending/m4.6/s10/parked/`: run them in CI once and pin what it
  gives); a check that the page's list of the 213 configuration macros equals `config_macros.cpp`'s table; `cerastes verify --help` lists `-U`, which is refused; a header's
  unreadable macro gives two errors for one cause; session 9's items (Audit B's guard test, the pages' finer limits, `object_identity.py`'s constants, Audit QL2's D1, D2, N1, the
  parked `ni_guard` tests, a read of 663's page text); the parallel lint side session (your request of 2026-12-19; its text: `git show
  6e27aaf7:internal/handoff.md`, §3's last item).

## 4. Rules for every session

- **The rules live in three places:** `CLAUDE.md` (invariants, commands, conventions), `plan.md`'s "Session protocol"
  (planning, running and cleanup rules; the consumer rule in M4), `.claude/agents/orchestrator.md` (the execution
  session's standing rules: reading, questions, audits, commits, stopping, cleanup, document budgets).
- **The owner's 15-minute rule (2026-12-09):** "In the future if it's more than 15 minutes waiting on me for an answer
  just proceed with the recommended one and log it": a question that waits on the owner more than 15 minutes gets its
  recommended (fail-closed) answer, built and logged in `internal/questions.md` and the status entry for review; a
  stop with no fail-closed option still waits. **An existing `expect:` line is not covered** (invariant 1; session 11): it changes on
  the owner's word only; design so that none has to.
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
  many jobs as memory allows, not just 24; 2026-12-19 and 12-22: more than 24 at the weekend or on a holiday if the load is low; session 6 ran 80 of 172 cores (251 GB) and three `strcmp`
  long-tier runs passed 900 s, though they finish within 459 s on a quiet machine and session 5's check at 48 jobs was
  green: the cause is not confirmed; their limit is now 1800 s); the recipe:
  `internal/pending/m4.6/s11/briefings/full-check.md` (a bundle into the lane `~/cerastes-e1e2/base`, `docker run -d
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
- **Differentials** (session 10): run from a tree nobody edits (cut the snapshot first, hold every agent off `tests/`
  until it reports); a check over another session's lane or container never touches it (three sessions shared this
  workstation and the box on 2026-12-21: count the machine limits across sessions). A replaced agent's last report is
  read against the record before its successor starts (session 10's first edg-backend changed a rule as it went). **A frozen build is
  ready when its README is there** (written last), not when its directory is.
- **Commits:** local, without asking; no Claude attribution trailer or session line (`CLAUDE.md`); the owner pushes; a
  retired test is deleted in the working tree and its deletion staged only in the commit that lands its feature; a new
  `.inc` under `src/` keeps its `git add -N`, and so does any new source file (`format.sh --check` reads `git ls-files`).
- **The close:** the cleanup on every machine and the document budgets (`.claude/agents/orchestrator.md`, "Closing the
  session"); this file rewritten within 250 lines.

## 5. Known gaps carried

`internal/notes/m8.md` ("From M4.6 session 11" the newest), `internal/notes/s14.md`, `s15.md`, `m4.8.md`, `s12.md`,
`s13.md`, `s9.md`, `m5.md`, `m4.5f3.md`. M4.6's "Not built" list with its homes is record 0075's. Open after session 11:
- **The two readings of a program** (decisions 0074 item 18 and 0011 item 4; **unsound in principle, no known case**): the refusals rest on a table of how the three compilers
  read and evaluate a text, found by a comparison, the lexers' sources and five audit reads. There is no proof that no other difference exists; the lasting fix is a scan of the front
  end's own tokens (M8).
- **Stated, not refused:** a `__LINE__` formed by pasting; two identical headers with `#pragma once` and one modification time; a build in a GNU mode (`-std=gnu23`) or with
  `-trigraphs`, which is another program than the one verified.
- **Configuration macros off the list** (decision 0011 item 4; unsound in principle, stated): the feature-test and
  instruction-set macros (your answer 672 (ii), M8); indirect macros a language-changing flag redefines through
  a system header (`CHAR_MIN`, `CHAR_MAX`, `math_errhandling`: question 678 (a)); the C++ library's own configuration
  macros (`_LIBCPP_STD_VER` ...); a system macro's paste fed by a program macro in a system `#if`.
- **Over-refusals a user can meet** (fail closed, on the page): a comment that runs on after `#include <x.h>`; every `__LINE__`; a logging macro with the GNU comma that calls
  another one; a pasting macro of the user's in a condition; `#elifdef` in C++20; characters outside ASCII beyond the listed letters; and the paste limit of question 680.
- **Rule P's homes**, **question 668's listed limits**, **the lint's open items**, **Part M's `argv[i]`**, **the
  checker's crash on deep `ensures`**: as session 9 left them (`internal/notes/m8.md`, `m4.8.md`).

## 6. Process notes

`internal/notes/process.md`, "From M4.6 session 11": test a rule about text against a generated comparison before its code exists; write such a rule as what is accepted;
measure an unstable proof with few CPUs; an existing `expect:` line changes on the owner's word only.

## 7. Acceptance

M4.6 is closed: eleven sessions, record 0075 accepted, records 0074 item 18 and 0011 item 4 amended as built. The next session's acceptance is its own plan's.

## 8. Questions for the owner

None open from M4.6. Question 683 was answered on 2026-12-22: (a), keep all the refusals of `2e0ad030` (`internal/questions.md`, "M4.6 session 11").

*For your information, not a question:* question 681's test was also changed (the byte is read into a local before the failing check), because the move to `tests/long` alone did not stop its
timeouts; its expected error, line and category are the same. If you would rather have the original text, say so: it then times out on a loaded machine.
