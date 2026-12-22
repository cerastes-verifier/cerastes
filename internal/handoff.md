# Handoff after the merge of M4.6 into `main` (2026-12-22): M4.6 is closed; S16 session 1 is running; M4.7 session 4 is next, from its Merge M

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**This file is `main`'s.** `main` holds S11, the planning of S16 and, since the merge of 2026-12-22, **M4.6** (sessions 10 and 11 were its last).
Two rows are on branches of their own, neither merged: **S16** (branch `s16`, worktree `.claude/worktrees/s16`, session 1 running) and **M4.7** (branch
`m4.7`, worktree `.claude/worktrees/m4.7`, session 3 closed; `git show m4.7:internal/handoff.md`). **Both merge this `main` before their next full
check** (their "Merge M"; M4.7's was waiting for this merge).

**M4.6's sessions 10 and 11:** cerastes verifies the program its front end (EDG) reads; the user runs the one gcc or clang reads. Where the two differ, a wrong
program could verify. A verified file now may read no configuration macro (`config_macro_read`, question 667), and its text may not be one that the
three read or evaluate differently (`ambiguous_source_text`, questions 679 and 683).

**S16** (planned 2026-12-22; `.claude/plans/s16-leak-receiver-lend.md`; one session, likely two) builds three fixes
older than the rows that found them, in three lanes that run at once:
- **A, question 727 (unsound today):** a caller that drops a block handed back by a function without a body, beside
  an `owning` parameter of the same type, is reported as verified. The dropped clause is kept on both sides (your
  answer 781): in the contract of a function without a body, and in the return rows of a function with one.
- **B, question 763 (fail closed):** a loop beside a structure pointer that may be null reports a false `permission`.
  S11's null test goes to the receiver disjointness; the Viper of about 122 programs changes.
- **C, question 671 (fail closed):** some wrong programs outside the suite end in the internal check instead of
  `permission`. Your (b), both halves (answer 780): the predicate half is built; the provable-alias half is designed
  with the advisor and built only if a static test is found, else parked.

**A session that merges `main` expects exactly these older programs to change their Viper for S11:**
`internal/pending/s11/s1/va-list.txt` (38), `vb-list.txt` (52), and the self-test cases of `va-selftest.txt` and
`vb-selftest.txt`. **M4.6's sessions 10 and 11 change no Viper:** they refuse more. A test newly refused by one of the two
diagnostics is a finding for the owner, fail closed. S16's close adds its own lists.

## 1. State

- **Git.** `main` = `47dbeef2` (the planning of S16) merged with `f399732b` (M4.6's close). Six documents conflicted, no code.
- **The merged tree:** built; every test's Viper regenerated (12,904 programs): it differs from M4.6's build in 151 tests, all of them S11's (listed or
  added by it), and in those it is byte-identical to `main`'s build. The VIR self-test's 4,838 cases are byte-identical to `main`'s; the driver
  self-test's 961 checks pass; the 5,063 rejection runs give the same tags, lines and texts as M4.6's build; the lint stage's checks pass. Silicon did not run again: every program was
  verified on its own side.
- **The full checks behind it, each on its own side:** M4.6's at `72ca8497`, **green** (the box, 64 jobs, 2026-12-22: 31,519
  passed, 0 failed, 12 skipped); S11's at `b9c66632`, red only on seven Silicon timeouts under load, which passed when run
  alone. **No full check has run on the merged tree:** the nightly CI is the first.
- **CI.** This push's run is the first of M4.6's sessions 10 and 11 on macOS. Read before it: the run 50912549242 (one C++20
  timeout, repaired by `2647c807`) and the nightly 50848546754 (two timeouts and a macOS name clash, repaired by
  `e11f7819`; open and untouched: a 600 s Silicon timeout of `tests/viper-smoke/memory/s61_c_memcmp_vacuity_fail.vpr` on
  macOS, a JVM warning line in `comma_for.c`'s output, a package mirror's 403). Not read: S11's push run 51067152825 (failed)
  and the nightly 51086830365.
- **Pins:** EDG `f6ef17b29e`, Silicon `6b540aa45e`, vlibc `3e4d20f`: unchanged.
- **Machines.** M4.6's session left no process, container or zombie on either machine; the box's lane `~/cerastes-e1e2/base`
  stays at `72ca8497` with its build. The main checkout's `build/` is of 2026-12-06: stale, not used.
- **What M4.6's session 11 left:** decision 0074 item 18, "The rule for them"; decision 0011 item 4's last sub-item, (a) to (j);
  `verifying.adoc`, two new sections; `internal/questions.md` "M4.6 session 11"; `internal/notes/m4.6.md`, `m8.md`, `process.md`;
  `internal/pending/m4.6/s11/` (reports, audits, the comparison's tools, `status-details.md`, the full check's log).
- **What S16's planning left:** the plan; `internal/pending/s16/planning/cold-read.md`; `internal/questions.md`, "The
  planning of S16" (780 to 785); `plan.md`'s row 10.

## 2. Owner steps

1. **Start M4.7 session 4** when you like: its handoff's §3 (it starts with Merge M).
2. **M4.7's question numbers:** S11 took 750 to 772 and S16 takes 780 to 799, so M4.7 goes on from 800 once it passes 749.
3. **Review** `internal/questions.md`: "M4.6 session 11" (682, built after 15 minutes without your answer; with the advisor, the
   exact form of question 679's rule and the shapes beyond your list; by the orchestrator, the changed check of question 681's
   test: same error, line and category), and "The planning of S16", 782 to 785 (settled by the planner).
4. **File** `internal/edg_bugs/0024` upstream when you like. It blocks nothing: cerastes refuses the text. `internal/notes/m8.md`
   lists nine more EDG differences, not checked on upstream main.
5. **Remove** the worktree `.claude/worktrees/m4.6` and the branch `m4.6` when you like: `main` holds them.
6. **When you like, a side session: the parallel lint** (your request of 2026-12-19; `git show
   119d3d93:internal/handoff.md`, §3, last item, and M4.6's handoff).

## 3. The next session's first steps

- **Whichever session reads this first: CI**, macOS included. A macOS-only refusal of an existing must-verify test by
  `config_macro_read` or `ambiguous_source_text` is a finding for the owner (fail closed). If `merge_sort_array.c` is still
  refused there, the name clash was not the cause (inferred from the log, never seen on a Mac).
- **When a pin of EDG, gcc or clang moves:** run the comparison of the three again (`internal/pending/m4.6/s11/compare/README`).
- **Carried should-fix items of M4.6** (none unsound): `git show f399732b:internal/handoff.md`, §3 (the parked macOS pins, the page's
  list of the 213 configuration macros against the table, `--help`'s `-U`, a header's two errors, session 9's items).

S16 session 1 (running) started from this list:

- **Read** the plan (all of it), this file (§4 binds), and the record items the plan's §0 lists (about 85 KB in all).
- **Who else is live:** `pgrep -af 'agent orchestrator'` with each `/proc/<pid>/cwd`; the plan's §0 gives the shares
  of the machine by it. **Never `cd` into another session's worktree.**
- **Step 0** (the plan's §3): edg-backend's bootstrap, baseline and frozen binaries (the base, and `3ed5d389^` for
  table T-C1) while the three il-analysts read for tables T-A, T-B, T-C1 and T-C2; then Commit R (records 0055 item
  3 and 0065 item 19d, the advisor first), the three lane worktrees from it, and the lanes.
- **Lane A first** on every shared resource: it is the unsound one. **Lane C's code only behind its gate** (its
  tables settled by hour 4.5, no compaction); otherwise it is session 2.
- **The tools** of `internal/pending/s11/s1/tools/` and `internal/pending/m4.6/s9/tools/` name other worktrees:
  copies with this worktree's paths, never the originals.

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
  many jobs as memory allows, not just 24, always under `docker run --init --memory <n>g`: S11 filled the box once; 2026-12-19 and 12-22: more than 24 at the weekend or on a holiday if the load is low; session 6 ran 80 of 172 cores (251 GB) and three `strcmp`
  long-tier runs passed 900 s, though they finish within 459 s on a quiet machine and session 5's check at 48 jobs was
  green: the cause is not confirmed; their limit is now 1800 s); the recipe:
  `internal/pending/m4.6/s11/briefings/full-check.md` (a bundle into the session's own lane, never another's; `docker run -d
  --init`, `scripts/bootstrap.sh --build-only`, then `CERASTES_LONG=1 scripts/check.sh`);
  clean up wherever it ran.
- **The EDG fork:** edited only in a worktree of `~/Documents/compiler` (the clone's own checkout is the owner's); a
  build against it with `CERASTES_EDG_SRC` only in a cerastes worktree of its own; the EDG suites on the box by
  `internal/notes/side-sessions.md` lines 59 to 125, never beside a box full check; never rebase or force-push; the
  upstream merge is M5b's (question 579); the owner pushes. An EDG change in a side session is a stop.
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

`internal/notes/m8.md` (its last blocks, "From M4.6 session 11" and "From S11", the newest), `internal/notes/s14.md`, `s15.md`, `m4.8.md`,
`s12.md`, `s13.md`, `s9.md`, `m5.md`, `m4.5f3.md`. M4.6's "Not built" list with its homes is record 0075's; what
M4.7 carries is in its branch's handoff. On `main`'s code:
- **S16's three** (above): 727 unsound; 763 and 671 fail closed.
- **Unsound in principle, stated:** two files can hold one `static` structure (question 726, found by M4.7: the page
  is M4.7 session 3's, the fix M6's contract manifest).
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
- **Rule P's homes** (fail closed, M8): a `pure` application mapped to its callee's atoms; the stated forms `n >= 1`
  and `owns(**pp)`; an ordering stated by atoms; a designation through a loaded pointer whose links are tied.
- **Question 668's listed limits** (exit 3, fail closed; record 0075 item 9): a pointer-local copy that is assigned,
  has its address taken or is copied again; a place through a loaded or global pointer; a structure with an array
  member lent whole; an owned range lent to a `reads_range` callee beside another read of the field; a
  `cerastes_live` site; a callee that keeps a read cell (S16's lane C narrows this one); two places lent in one call
  with no group; a slow wrong `strcpy` pair.
- **S11's false alarms left with M8** (`internal/notes/m8.md`, "From S11"; the first bullet is S16's lane B).
- **The lint** (lint layer only; `internal/notes/m4.8.md`): Audit QL2's D1, D2, N1; two parked tests; the grouping
  pass (your answer 659); the read chains' range arms and the `offset_of == 0` terms (S11).
- **Part M:** `argv[i]` outside `main` fails `lifetime`; the argument strings are not modelled (581).
- **The checker crashes** on an `ensures` nested about 205 levels deep in an ordinary function.

## 6. Process notes

`internal/notes/process.md`. From M4.6 session 11: test a rule about text against a generated comparison before its code
exists, and write it as what is accepted. From S16's planning: [`main`'s handoff can list questions that an unmerged branch has
already settled (671 and 672 here): before planning on a handoff's §8, read `internal/questions.md` of every live
branch]; [a `cd` into another worktree in one Bash call moves the whole session there: `git -C` and absolute paths
only]; [the cold read found the one unsound point of the plan (a clause kept for a declaration that no body
proves): ask every rule that hands a caller something "who proved it, in the other file?"].

## 7. Acceptance

M4.6 is closed. S16's, by its plan's §7: Commit R; Commit 1 (lane A: the leak reported, the body's side proved, V-A exact, Audit A
passed); Commit 2 (lane B: the pinned false alarm verifies, V-B exact, the Memory page without the limit, Audit B
passed); Commit 3 in this session or the next (lane C); the full check green once after the last code change; the
notes for M4.7's merge; the cleanup on every machine; the status entry (60 lines at most) and this file (250 lines
at most).

## 8. Questions for the owner

None is open. M4.6's last, 683, was answered on 2026-12-22: (a), keep all the refusals. The planning's two were answered in its dialog (780: question 671 is (b), both halves; 781: lane A
builds both sides); `internal/questions.md`, "The planning of S16", has them with your answers of 2026-12-22 to 671,
672, 727 and 763.
