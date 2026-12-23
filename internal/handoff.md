# Handoff after M5b session 1 (2026-12-23), on the branch `m5b`: M5b session 2 is next, in the same worktree; S16 (closed) and M4.7 are on their branches

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**This file is the branch `m5b`'s**, rewritten from `main`'s of the planning (`6444c041`). When `m5b` is merged into a `main` that already
holds S16 or M4.7, their handoffs win for their rows and this one for M5b's (§1 "M5b", §2 steps 1 to 3, §3 "M5b session 2", §5's first bullet, §8).
- **M5b** (worktree `.claude/worktrees/m5b`, documents only; the fork's work is in the EDG clone): session 1 is done, **session 2 is next** (§3).
- **S16** (branch `s16`): done and closed on 2026-12-23 (`fa902570`; `git show s16:internal/handoff.md`), not merged when this was written.
- **M4.7** (branch `m4.7`): session 4 was running (`git show m4.7:internal/handoff.md`).

**M5b** (`.claude/plans/m5b-edg-fork.md`; three fork sessions, a fourth close to certain, then the pin move) works in the EDG fork, not in
cerastes: **no cerastes code, test, page or pin changes in its fork sessions**, which is why it runs beside S16 and M4.7.
- **Session 1 (done):** upstream's `main` (`5f9fcbce53`) merged into the fork; the three `GH-postfunc-subst-error` mismatches settled by a fix; fork
  commits R (an error or a wrong value in a lambda of a template's contract is never silent) and Q (`RAF_FIRST_DECLARATION`); a fix outside the plan
  (a contract that later declarators lost, §5); EDG's suites; the rehearsal.
- **Session 2:** preprocessing events (`__COUNTER__`, `_Pragma`), the attribute-declaration rules, the `#if` wrap diagnostic, EDG bug drafts; and, from
  session 1's audits, four small fork commits (§3).
- **Session 3:** spec-only routines in overload resolution, the C order rule, the 32-bit measure, the close of the fork half.
- **The pin move** (your answer 1001: right after M4.7 is in `main`, before M4.8, S10, M5.0 and M5a) gets a short planning session of its own, from
  `internal/notes/m5b.md`: "What the pin move changes", "Owed by the pin move", "Owed by M5".

**A session that merges `main` expects exactly these older programs to change their Viper for S11:**
`internal/pending/s11/s1/va-list.txt` (38), `vb-list.txt` (52), and the self-test cases of `va-selftest.txt` and
`vb-selftest.txt`. **M4.6's sessions 10 and 11 change no Viper:** they refuse more (`config_macro_read`, question 667;
`ambiguous_source_text`, questions 679 and 683). A test newly refused by one of the two diagnostics is a finding for the owner, fail
closed. S16's close adds its own lists. **The planning of M5b changes documents only.**

## 1. State

- **Git.** `m5b` = session 1's documents on `6444c041` (the planning of M5b, `main` on 2026-12-23). No file under `src/`, `tests/`, `scripts/` or `doc/` changed.
- **`main`'s merged tree** (S11 with M4.6): every test's Viper (12,904 programs) differs from M4.6's build in S11's 151 tests only; the rejections, the self-tests and the lint stage are the same. Silicon did not
  run again: every program was verified on its own side.
- **The full checks behind it, each on its own side:** M4.6's at `72ca8497`, **green** (the box, 64 jobs, 2026-12-22: 31,519
  passed, 0 failed, 12 skipped); S11's at `b9c66632`, red only on seven Silicon timeouts under load, which passed when run
  alone. **No full check has run on the merged tree:** the nightly CI is the first.
- **CI.** The push of `ff30f999` (run 51188309442) had a macOS failure in `tests-3-of-4` when S16 looked on 2026-12-23 (its causes not read; `git show s16:internal/handoff.md` has the newest reading). Open and
  untouched from before: a 600 s Silicon timeout of `tests/viper-smoke/memory/s61_c_memcmp_vacuity_fail.vpr` on macOS, a JVM warning line in `comma_for.c`'s output, a package mirror's 403.
- **Pins:** EDG `f6ef17b29e` (the branch `m4.7` pins `0fb5ec0fc8`), Silicon `6b540aa45e`, vlibc `3e4d20f`: unchanged.
- **The EDG fork:** the local `cerastes` = `7ca74c058a` (**to be pushed**, §2; **no session pins it before M5b's pin move**: without a refusal of `#pragma GCC ivdep` it is
  unsound, `internal/notes/m5b.md`, "Owed by the pin move" 1): upstream's `main` of 2026-12-22 (`5f9fcbce53`, merge `81af5f444b`) and 16 commits. Both pins
  (`main`'s and `m4.7`'s) are its ancestors. The clone is `/home/matt/Documents/cerastes/edg-compiler` (`~/Documents/compiler` links to it; its own checkout,
  `main` at `034385ba0a`, is yours and untouched); remotes `cerastes-verifier`, `origin` (the fork) and `edgcpp` (upstream, push address disabled).
- **Machines.** No process, container or zombie of M5b's is left on either machine. Kept for session 2: here the worktree `.claude/worktrees/m5b-fork` (branch `cerastes-m5b`); on the box `~/cerastes-m5b/` (21 GB: `base`, cerastes
  `6444c041` with the pin's build, `build/override/` at `e5e358c3a9` and the outputs `base-*`, `tip-*`; `compiler`; `edg-suites` with runs U and T).
- **What M4.6's session 11 left:** decision 0074 item 18, "The rule for them"; decision 0011 item 4's last sub-item, (a) to (j);
  `verifying.adoc`, two new sections; `internal/questions.md` "M4.6 session 11"; `internal/notes/m4.6.md`, `m8.md`, `process.md`;
  `internal/pending/m4.6/s11/` (reports, audits, the comparison's tools, `status-details.md`, the full check's log).
- **What M5b's session 1 left:** `internal/notes/m5b.md` (what upstream changed for cerastes; what the pin move changes, owes and why; the open
  audit findings with homes; what M5 owes), `internal/pending/m5b/record-drafts.md` (three record amendments), `upstream-sections.md`,
  `internal/pending/m5b/s1/` (reports, audits, tables, tools, probes, briefings), `internal/questions.md` "M5b session 1" (1010 to 1018).

## 2. Owner steps

1. **Push the fork:** `git -C ~/Documents/compiler push cerastes-verifier cerastes` (a fast-forward from `c7c4769bca`). Then merge `m5b` into `main`
   (documents only; if S16 or M4.7 is in `main` by then, `internal/handoff.md`, `internal/status.md`, `internal/questions.md` and `plan.md` may conflict:
   both sides are kept).
2. **Answer questions 1010, 1011 and 1016** (§8): 1010 leaves an unsound form open on `main` until you do.
3. **When M4.7 is in `main`:** a planning session for M5b's pin move (your answer 1001), from `internal/notes/m5b.md`.
4. **Review** `internal/questions.md`: "M5b session 1", 1012 to 1018 (settled with the advisor); "The planning of M5b", 1004 to 1009; "M4.6 session 11"
   (682; the exact form of 679's rule; the changed check of 681's test); "The planning of S16", 782 to 785.
5. **File** `internal/edg_bugs/0024` upstream when you like. It blocks nothing: cerastes refuses the text. `internal/notes/m8.md`
   lists nine more EDG differences, not checked on upstream main. M5b's session 2 runs 0023's and 0024's reproducers again on the new
   upstream and drafts up to two more.
6. **When you like, a side session: the parallel lint** (your request of 2026-12-19; `git show
   119d3d93:internal/handoff.md`, §3, last item, and M4.6's handoff).

## 3. The next session's first steps

- **Whichever session reads this first: CI**, macOS included. A macOS-only refusal of an existing must-verify test by
  `config_macro_read` or `ambiguous_source_text` is a finding for the owner (fail closed). If `merge_sort_array.c` is still
  refused there, the name clash was not the cause (inferred from the log, never seen on a Mac).
- **When a pin of EDG, gcc or clang moves:** run the comparison of the three again (`internal/pending/m4.6/s11/compare/README`).
- **Carried should-fix items of M4.6** (none unsound): `git show f399732b:internal/handoff.md`, §3 (the parked macOS pins, the page's
  list of the 213 configuration macros against the table, `--help`'s `-U`, a header's two errors, session 9's items).

**M5b session 2** (`.claude/plans/m5b-edg-fork.md`, §0 and §4). You start it as session 1: `cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b && claude --agent
orchestrator --model opus --effort xhigh`, first message `M5b, session 2 (.claude/plans/m5b-edg-fork.md)`.
- **Read** the plan, this file (§4 binds), `internal/notes/m5b.md`, record 0074 items 13 and 18 ("The preprocessor channel"), and what the plan's §0 lists.
- **Step 0:** who else is live; the box (`docker ps`, `uptime`, `free -g`); is the fork pushed (`git -C ~/Documents/compiler rev-parse cerastes
  cerastes-verifier/cerastes`); the lane worktrees `m5b-fork-p`, `-a`, `-i` from `cerastes`; the tools from `internal/pending/m5b/s1/tools/` (`run.sh` and
  `cmp_run.py` for the box, `edgbuild.sh`, `sft2.py`, `edgyrun.py`, `pr.sh`; their paths name session 1's directory).
- **The plan's parts:** P, A, I, U, one lane each; the audits; the suites; Part E at the tip.
- **Added by session 1's audits** (question 1015; small fork commits, each with tests; none reachable in cerastes today): (1) a virtual destructor whose override forbids constant
  evaluation; (2) the interpreter refuses to run spec-only code in a GNU statement expression; (3) a template's contract is converted to `bool`; (4) the C++
  generator closes a `[[...]]` group that ends in a registered attribute (two tests are recorded as failures for it). The sites: `internal/notes/m5b.md`, "Open audit findings". Also one test: a list of typedef declarators under
  the typedef attribute (M4.7's contracts are its consumer; session 1's fix has no such case).
- **Part U's candidates** gained four, each with a reproducer in `internal/pending/m5b/s1/probes/`: a requires-expression, and a local class, in a lambda that is scanned again
  (`bug-requires`, `bug-local-class`); a concept whose definition holds a lambda (`bug-concept-lambda`); a copy through a constructor template taken as trivial
  (`audit-m2-probes/probes/a2.cpp` in `audit-probes.tar.gz`).
- **Question 1011's 744** (a function-pointer typedef declared twice) if you confirm it: `internal/pending/m5b/s1/probes/fork-asks/`.
- **A probe on EDG's stock build in clang mode** needs `--no_defer_parse_function_templates --instantiate=used` (`CM=1 pr.sh`), or an uninstantiated template is not scanned.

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
  concurrent verifier runs across all sessions and agents together, or 10 `strcmp`-heavy ones**. *The old computer*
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
  many jobs as memory allows, not just 24, always under `docker run --init --memory <n>g`: S11 filled the box once; 2026-12-19 and 12-22: more than 24 at the weekend or on a holiday if the load is low; session 6 ran 80 of 172 cores (251 GB) and three `strcmp`
  long-tier runs passed 900 s, though they finish within 459 s on a quiet machine and session 5's check at 48 jobs was
  green: the cause is not confirmed; their limit is now 1800 s); the recipe:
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

- **A contract can be dropped silently and a wrong program verifies (unsound on `main` until the pin moves; question 1010):** `CERASTES_REQUIRES(P) void aa(void), bb(void)
  CERASTES_ENSURES(1);` after `void aa(void) CERASTES_REQUIRES(P);`: `bb` loses `P`, and a caller that breaks it verifies (`internal/pending/m5b/s1/probes/lead-hole2/h1.c`). It needs a contract in front of a declaration of two functions, the first already declared
  with it, another clause on the second, and no body of the second in the file. M4.7's pin has it too. Fixed in the fork (`internal/pending/m5b/record-drafts.md` 1).

`internal/notes/m8.md` (its last blocks, "From M4.6 session 11" and "From S11", the newest), `internal/notes/s14.md`, `s15.md`, `m4.8.md`,
`s12.md`, `s13.md`, `s9.md`, `m5.md`, `m4.5f3.md`. M4.6's "Not built" list with its homes is record 0075's; what
M4.7 carries is in its branch's handoff. On `main`'s code:
- **What S16 closes on its branch, still open on `main`'s code:** questions 727 and 792, **unsound** (727: a caller that drops a
  block handed back by a function without a body, beside an `owning` parameter of the same type, verifies; 792:
  `git show s16:internal/handoff.md`); 763 and 671, fail closed.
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
exists, and write it as what is accepted. From S16's planning: [before planning on a handoff's §8, read `internal/questions.md`
of every live branch]; [a `cd` into another worktree in one Bash call moves the whole session there: `git -C` and absolute
paths only]; [ask every rule that hands a caller something "who proved it, in the other file?"]. From M5b's planning: [a
table row added beside a row that a live branch edits makes that branch's merge conflict: `git diff -U0 main <branch> --
plan.md` first, and write away from its lines]; [the cold read found two holes by asking of each interface "can its reader
decide what the rule needs from what it is given?"]; [a file list from GitHub's compare stops at 300 files: check that it
covers the directory you read it for]; [line numbers from memory were wrong twice: cite a line only after reading it].

## 7. Acceptance

M5b session 2's, by its plan's §9: the fork's local `cerastes` holds P, A, I and the added commits, and the owner is asked to push; the suites show upstream's differences and the recorded ones only;
Audits P, A and I passed or their open items pinned with homes; Part U's files under `internal/edg_bugs/`; Part E's lists for the new tip; no attribution trailer on any fork commit; the cleanup on this
workstation and the box; the status entry (60 lines at most) and this file (250 lines at most). No `scripts/check.sh`: no cerastes code changes. S16's and M4.7's are in their branches' handoffs.

## 8. Questions for the owner

1010 and 1011 were asked on 2026-12-23 at 04:47Z; no answer in 15 minutes, so the defaults hold until you say otherwise.
- **1010. What does `main` do about the contract that EDG drops silently, until the pin moves? Unsound on `main` and at M4.7's pin**, in the rare form of §5's first bullet: a program that breaks the lost
  contract is reported as verified (shown through Silicon after the question went out, C and C++). The fork's fix reaches cerastes only with M5b's pin move, after M4.7. Options: **(a)** state it as a known
  unsound gap (the default taken: no work, the hole stays open); **(b)** cerastes refuses any function declared second or later in one declaration, as `int f(void), g(void);` (EDG's IL marks them:
  `is_decl_after_first_in_comma_list`, true on `bb`): a small check with tests in S16, M4.7 or a short session, lifted at the pin move; it also refuses harmless programs written so (a rough search found none
  in the tests, pages and `include/`; system and vlibc headers were not searched); **(c)** pin a branch of today's pin with the one fix (a session of its own, against M4.7's pin; the merged fork cannot be
  pinned yet). **Recommended: (b).**
- **1011. Two more fork changes for M5b**, which M4.7's session relayed with your answer (b) to its questions 744 and 745; they change M5b's approved plan, so please confirm them here. **744** (fail closed inside
  one file; between two files the trust of any shared declaration): a typedef of a pointer to a function type declared twice with different contracts is an error; today the second list vanishes. **745** (fail
  closed): a contract may name a place of a structure that is completed later in the file. **Recommended, and the default: 744 in session 2; 745 in session 3 or the fourth, after a table that says whether EDG
  can parse the contract late.** With session 1's four small commits, a fourth fork session is close to certain.
- **1016. `CLAUDE.md`'s Toolchain text** says "bring the fork's `cerastes` up to date with upstream main ..., then move the pin" at a session's start. Since 2026-12-23 that would pin an unsound front end (no soundness
  issue while nobody does it). Recommended: you or the next planning session add "the pin moves only in a session planned for it".
