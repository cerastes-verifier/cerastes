# Handoff on the branch `m5b` after your answers of 2026-12-23: two unsound forms closed (747, 1010), fork changes 744 and 745 built; M4.7 session 5 and S12 session 1 are running; M5b session 2 is next in the fork

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**This file becomes `main`'s when you merge `m5b`** (§2, step 1). M4.7's is on its branch (`git show m4.7:internal/handoff.md`) and wins for its row. S16 is closed and in `main` (its own text:
`git show 6fb22192:internal/handoff.md`).

**This branch closes two unsound forms that `main` still has:**
- **Question 747** (since decision 0043; found by M4.7, whose commit for `main`'s pins this branch merges): a call of a function that has **no contract** was accepted where its signature has a structure, and
  the caller kept what it knew: with `void touch(struct pt *p);`, `a.x = 1; touch(&a); CERASTES_CHECK(a.x == 1);` verified. It is refused now.
- **Question 1010** (your (c); every version since record 0006): EDG dropped a contract written in front of a declaration of several functions (`CERASTES_REQUIRES(P) void aa(void), bb(void) ...;`, `aa` declared before with it), and
  a caller of `bb` that broke `P` verified. The pin is now the old one with this one fix (`76cfd06573`; records 0007 and 0001).
**`main` and `m4.7` have 1010, and `main` has 747, until they take this branch.** For `m4.7` the pin of that merge is `23c58997bf` (the same fix on its own pin).

**M5b** (`.claude/plans/m5b-edg-fork.md`; three fork sessions, a fourth close to certain, then the pin move). Session 1 is done (upstream merged, fork commits R and Q). On your answer to 1011, two more fork changes are in the fork's
`cerastes`, each audited: **744** (a typedef, or an alias template, declared again keeps every contract inside its type, or it is an error) and **745** (in C, a contract can name a structure that is completed later: `cerastes_owns(*self)`). They
reach cerastes with the pin move (your answer 1001: right after M4.7 is in `main`, before M4.8, S10, M5.0 and M5a), which gets a short planning session of its own, from `internal/notes/m5b.md`.

**A session that merges `main` expects exactly these older programs to change their Viper:** for S11, `internal/pending/s11/s1/`
`va-list.txt` (38), `vb-list.txt` (52); for S16, `internal/pending/s16/s1/` `va-list.txt` (5), `vb-list.txt` (106), `vc-list.txt` (none); and the
self-test cases of the `*-selftest.txt` files beside them; for question 747, the 11 of `internal/pending/m5b/s1b/tables/747-changed-tests.txt`. M4.6's sessions 10 and 11, M5b's session 1 and the new EDG pin change no Viper; a test newly refused by
`config_macro_read` or `ambiguous_source_text` is a finding for the owner, fail closed.

## 1. State

- **Git.** `main` = `196d9db9` (S16, M5b session 1, the planning of S12 and notes for M5, 2026-12-23; not pushed). `m5b` = `main` + `q747-main` (`036bf98a`) + `c47904e1` (the pin, 12 tests) + `4a364151` (three test headers) + `e2ef3ab2` (`CLAUDE.md`, question 1016) + documents.
- **The full check of this branch** (`e2ef3ab2`, the last code change; clang4, 64 jobs, load up to 340; 2026-12-23, 14:51Z to 17:38Z): **red on three Silicon time limits under load; every other result is green.** Tests, the long tier in: 32,217 passed, 0 failed, 12 skipped; the lint
  clean. In the VIR self-test 4,887 of 4,890 passed; `bit_xor_chain_eight_range_s32`, `_s64` and `_s128` were stopped at 600 s: they pass in about 100 s each on the quiet workstation, and on the box once its load had fallen; nothing under `src/vir` or `src/viper` differs from `main`. `check.sh` stops there, so the later stages (lint of the
  self-test, token table, walker oracle, docs) ran on the same output from a script: green (`internal/pending/m5b/s1b/full-check/`, `tools/rest2.sh`).
- **What is proved beside it:** against `main`'s build, 13,064 regenerated Viper files with their maps, 5,063 rejection outputs and 10,049 walker listings of the older tests are the same; only 747's 11 tests differ, whose helpers got
  `CERASTES_ENSURES(true)` (no `expect:` line changed). Audit 1010 read both changes and their join: nothing blocking.
- **CI, read on 2026-12-23** (`gh` is logged in on this machine now): the push run of `ff30f999` (51188309442): `macos-27-tests-3-of-4` **failed**, three macOS jobs cancelled, 8 of 12 passed;
  its cause was `tests/annotations/negative/config_read_cpp_isascii.cpp` (`isascii` is a macro in glibc only; it runs on Linux only from `4a364151` on). The other macOS test jobs got no runner: most of the `config_read_*` tests have never run on a
  Mac. The nightly of `119d3d93` (51086830365, before M4.6's merge): Silicon's 300 s limit on Linux (three tests), a 600 s limit and three `merge_sort_array*.c` compile errors on macOS; WSL lost its runner.
- **Pins:** EDG **`76cfd06573`** (`main`: `f6ef17b29e`; `m4.7`: `0fb5ec0fc8`), Silicon `6b540aa45e`, vlibc `3e4d20f`.
- **The EDG fork:** the local `cerastes` = `088182e8b1` (**to be pushed**, §2 step 1; GitHub has `7ca74c058a`): session 1's tip, a merge that makes the two pins with 1010's fix its ancestors, 744 and 745. **No session pins this tip before M5b's pin move:** without a refusal of
  `#pragma GCC ivdep` it is unsound (`internal/notes/m5b.md`, "Owed by the pin move" 1). EDG's suites at the tip: the six and five cases in which unmodified upstream differs from its own expectations, and nothing else (`edg_x86_64`, `edg_x86_64_cp`; the box, 2026-12-23). The clone is `/home/matt/Documents/cerastes/edg-compiler` (`~/Documents/compiler` links to it; its own checkout, `main` at `034385ba0a`, is yours and untouched);
  remotes `cerastes-verifier`, `origin` (the fork) and `edgcpp` (upstream, push address disabled).
- **Machines.** S16 and the planning of S12 left nothing. M5b keeps, here, the worktree `.claude/worktrees/m5b-fork` (branch `cerastes-m5b`) and, in `.claude/worktrees/m5b`, its first own `build/`; on the box `~/cerastes-m5b/` (`base`, at this branch's `e2ef3ab2`, built; `compiler`;
  `edg-suites` with its runs).
- **What the sessions left:** S16: `internal/questions.md` "S16 session 1" and "2", the notes `m8.md`, `m4.8.md`, `m4.7.md` ("From S16"), `internal/pending/s16/`. M5b: `internal/notes/m5b.md` (what upstream changed; what the pin move changes, owes and why; open audit
  findings; what M5 owes), `internal/pending/m5b/` (`record-drafts.md` 1 to 5, `upstream-sections.md`, `s1/`, `s1b/`: the reports, audits, probes and tools of your answers), `internal/questions.md` "M5b session 1" and "M5b, on the owner's answers".

## 2. Owner steps

1. **In this order:** push the fork (`git -C ~/Documents/compiler push cerastes-verifier cerastes`: the new pin is not on GitHub yet), merge this branch (`git -C /home/matt/Documents/cerastes/cerastes merge --ff-only m5b`), push `main`
   (`git -C /home/matt/Documents/cerastes/cerastes push origin main`; it holds S16's fixes and the planning of S12 too).
2. **The branches then merge `main`:** M4.7 (it resolves `third_party/edg` to `23c58997bf` and has 747's fix already; its session knows both) and S12 (§3, "S12 session 1"; it takes the new pin and 747's refusal: a merge before its first proof saves it a second base).
3. **Answer question 1019** (§8). Nothing waits for it.
4. **Delete when you like,** on GitHub: `git push origin --delete s16-c s16-next`, and `s16` (an older state) once `main` is pushed; here the branch `q747-main`, once `main` holds this branch.
5. **Look at macOS CI** after the push: `tests/scalar/negative/config_read_linux_identifier.c` probably fails there too (macOS defines no `linux`; by reading, not seen); the cure is `; platform: linux` on its `mode:` line, as for `isascii`.
6. **Review** `internal/questions.md`: "M5b, on the owner's answers" and "M5b session 1", 1012 to 1018 (settled with the advisor); "S16 session 1", above all **789** (§8), and "S16 session 2"; "The planning of M5b", 1004 to 1009
   and its last two items; "M4.6 session 11" (682, and the exact form of question 679's rule); "The planning of S16", 782 to 785; "The planning of S12", 1104 to 1111.
7. **After each M5b session:** push the fork when the session asks (`git -C ~/Documents/compiler push cerastes-verifier cerastes`) and merge `m5b` into `main`.
8. **When M4.7 is in `main`:** a planning session for M5b's pin move (your answer 1001), from `internal/notes/m5b.md`.
9. **Question numbers:** M4.7 goes on from 800 once it passes 749 (S11 took 750 to 772, S16 780 to 798); M5b has 1000 to 1049, S12 1100 to 1149.
10. **File** `internal/edg_bugs/0024` upstream when you like. It blocks nothing: cerastes refuses the text. `internal/notes/m8.md` lists nine more EDG differences, not checked on upstream
   main. M5b's session 2 runs 0023's and 0024's reproducers again on the new upstream and drafts up to two more.
11. **When you like, a side session: the parallel lint** (your request of 2026-12-19; `git show 119d3d93:internal/handoff.md`, §3, last item).

## 3. The next session's first steps

Running: M4.7 session 5 and S12 session 1, each on its branch. Then `plan.md`'s order: M5b's pin move once M4.7 is in `main`; S13, S14 and S15 at any time before M4.8, each with a planning
session first; S10 after M4.7 and the pin move. **Whichever session reads this first:**
- **CI** (§1, §2 step 5), macOS included: read the failed jobs. A macOS-only refusal of an existing must-verify test by `config_macro_read` or `ambiguous_source_text` is a finding for the owner (fail closed).
- **A full check at 64 jobs on the box** loses the three self-test cases of §1 again unless their time limit is raised (600 s; it is the harness's for a self-test case).
- **When a pin of EDG, gcc or clang moves:** run the comparison of the three front ends again (`internal/pending/m4.6/s11/compare/README`).
- **Carried should-fix items of M4.6** (none unsound): `git show f399732b:internal/handoff.md`, §3.
- **A frozen binary or a build directory from before 2026-12-22** names `/home/mborland` and does not run here: build again. Outputs (Viper, maps,
  logs) compare after the path change.

**S12 session 1** (`.claude/plans/s12-return-in-loop.md`, from its §0; a `return` inside a loop lands after the loop, your answers 1101 to 1103). You start it with `cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s12 && claude --agent orchestrator --model opus --effort xhigh`, first message `S12, session 1, from Step 0 (.claude/plans/s12-return-in-loop.md)`.

**M5b session 2** (`.claude/plans/m5b-edg-fork.md`, §0 and §4). You start it as session 1: `cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b && claude --agent
orchestrator --model opus --effort xhigh`, first message `M5b, session 2 (.claude/plans/m5b-edg-fork.md)`.
- **Read** the plan, this file (§4 binds), `internal/notes/m5b.md`, record 0074 items 13 and 18 ("The preprocessor channel"), and what the plan's §0 lists.
- **Step 0:** who else is live; the box (`docker ps`, `uptime`, `free -g`); is the fork pushed (`git -C ~/Documents/compiler rev-parse cerastes
  cerastes-verifier/cerastes`); the lane worktrees `m5b-fork-p`, `-a`, `-i` from `cerastes`; the tools from `internal/pending/m5b/s1/tools/` (`run.sh` and
  `cmp_run.py` for the box, `edgbuild.sh`, `sft2.py`, `edgyrun.py`, `pr.sh`; their paths name session 1's directory).
- **The plan's parts:** P, A, I, U, one lane each; the audits; the suites; Part E at the tip (its base is this branch's pin and build now; 744 and 745 are in the tip, so their flips join its lists: `record-drafts.md` 4 and 5).
- **Added by session 1's audits** (question 1015; small fork commits, each with tests; none reachable in cerastes today): (1) a virtual destructor whose override forbids constant
  evaluation; (2) the interpreter refuses to run spec-only code in a GNU statement expression; (3) a template's contract is converted to `bool`; (4) the C++
  generator closes a `[[...]]` group that ends in a registered attribute (two tests are recorded as failures for it). The sites: `internal/notes/m5b.md`, "Open audit findings". Also one line: the empty
  structure of `GH-incomplete-place-c-ok.sft.c` is compiled in GNU mode only (guard it with `__clang__` too).
- **Part U's candidates** gained four, each with a reproducer in `internal/pending/m5b/s1/probes/`: a requires-expression, and a local class, in a lambda that is scanned again
  (`bug-requires`, `bug-local-class`); a concept whose definition holds a lambda (`bug-concept-lambda`); a copy through a constructor template taken as trivial
  (`audit-m2-probes/probes/a2.cpp` in `audit-probes.tar.gz`).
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
  concurrent verifier runs across all sessions and agents together, or 10 `strcmp`-heavy ones**. **The count does not bound the memory:** one Silicon JVM may
  take 14.7 GB (a quarter of the RAM), and four of M4.7's at 12 to 14 GB each got this machine an out-of-memory kill on 2026-12-23 at 03:25Z, which took that session
  down: run a batch of large programs inside a memory-limited slice (M4.7's tool: `build/m4.7/s4/tools/memrun` in its worktree). *The old computer*
  (`mborland@192.168.1.167`; 16 threads, 31 GB): **available again** (owner, 2026-12-23: reinstalled, passed a one-hour load test, bootstrapped in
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

`internal/notes/m8.md` (its last blocks, "From S16", "From S11" and "From M4.6 session 11", the newest), `internal/notes/s14.md`, `s15.md`,
`m4.8.md`, `m4.7.md`, `s12.md`, `s13.md`, `s9.md`, `m5.md`, `m4.5f3.md`. M4.6's "Not built" list with its homes is record 0075's; what M4.7
carries is in its branch's handoff. On `main`'s code:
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

M5b session 2's, by its plan's §9 (S16's was met but for its full check, §1): the fork's local `cerastes` holds P, A, I and the added commits, and the owner is asked to push; the suites show upstream's differences and the recorded ones only;
Audits P, A and I passed or their open items pinned with homes; Part U's files under `internal/edg_bugs/`; Part E's lists for the new tip; no attribution trailer on any fork commit; the cleanup on this
workstation and the box; the status entry (60 lines at most) and this file (250 lines at most). No `scripts/check.sh`: no cerastes code changes. M4.7's is in its branch's handoff, S12's in its plan's §7.

## 8. Questions for the owner

**1019. Should a contract in C be able to read a member of a structure that is completed later in the file?** *Soundness:* fail closed today (an error). `struct w; typedef void cb_fn(struct w *self) CERASTES_REQUIRES(cerastes_owns(*self) && self->n > 0); struct w { cb_fn *cb; int n; };`: the part
`cerastes_owns(*self)` is built (745); `self->n > 0` needs the structure's members. The way around today is to put the data in a structure of its own, completed first.
- **(a) Leave it an error (recommended, and the default):** no work; a user can say who owns the object, not a fact about its members, in a callback type that stands before the structure.
- **(b) Read such contracts late, in C only:** 600 to 1,000 lines in the fork (an estimate), about a session with its audit. The late reading sees declarations that follow the contract, so it needs a rule that refuses every contract whose names are declared again in between. In C++ it stays closed: a later overload
  would change which function the contract calls, without a diagnostic.

**789 is taken by default, yours to change** (`internal/questions.md`, "S16 session 1"). *Soundness:* none either way; it is a question of time. Three calls, in one
caller, of a function without a body on the addresses of real cells take Silicon 121 seconds, against the 60 seconds the plan allowed (two calls 34 s; three calls with
`NULL` arguments 12 s; three calls where nothing can cover the result, accepted today, 40 s). You were asked on 2026-12-22 and did not answer within 15 minutes.
- **(a) The fix stays (taken, recommended):** the program verifies, slowly; it is parked with its time and listed for M8 (`internal/pending/s16/s1/parked/`).
- **(b) Such declarations are refused** with a diagnostic: also sound, and no slow case is left, but every correct program of that shape is refused, however few calls it makes.
