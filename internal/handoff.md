# Handoff after M4.6 session 8 (2026-12-20): the macOS fix, the Linux nightly's fixes, Part D (Commit 10); M4.6 closed (record 0075 accepted; the full check green); question 662's rule waits on the owner; next: M4.6 session 9 (question 662's rule, as the owner answers) or M4.7's planning

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**M4.6 Chars and strings is closed** (`.claude/plans/m4-6-chars-and-strings.md`; record 0075 **accepted** with its As
built section): string atoms over a range whose length the encoder supplies, literals and `const` arrays as read-only
storage, vlibc's `<string.h>` with verified bodies, heap `char` buffers, `main(argc, argv)`, the three VeriFast ports and
the tutorial chapter "Strings". **8 of 10 sessions used** (question 627: ten accepted). **Session 8** committed, on the
branch `m4.6`, nothing pushed:
- `f546079c`: the VIR self-test cases the Linux nightly refused (18 descriptions the harness read as `twin:` headers,
  so those cases had never run in Silicon; 4 expectations narrower than Silicon's errors; a guard in the writer).
- `9a298425`: the macOS CI fix: on macOS the driver passes `-D_FORTIFY_SOURCE=0` (record 0075 item 14 amended, with
  why it is sound and its residuals); `check_vlibc_headers.sh` drops the word; answers 660, 661, 656; ten pins.
- `8099ef4c`: your 15-minute defaults to questions 665 and 666 (two CI timeouts to the long tier; ubuntu-24.04
  exclusions).
- `1e4a48da`, **Commit 10** (Part D): the pages of chars and strings and the tutorial chapter "Strings" (25 examples).
- After them: the close (`30042764`) and its corrections (`8d7bea50`, `cd7a3052` the third read's page wording,
  `25b5c932` the mutation lane's twin).

## 1. State

- **Git.** Branch `m4.6` (worktree `.claude/worktrees/m4.6`) = `main` (`07708f61`, pushed at this session's start on
  your word) + the commits above. **Not pushed:** the push waits on your answer to question 664
  (§8); it is what lets GitHub's macOS runner confirm the fix.
- **The full check** (`CERASTES_LONG=1 scripts/check.sh`, on the box, 24 jobs, at `1e4a48da`): **green** (06:05Z): 30,204 passed, 0 failed, 12 skipped
  (native-ok clang and GCC 5,830 each); the VIR self-test 4,701 passed and its lint clean; the token table, the walker
  oracle, the docs, headers and `check_parts.py` clean; "check.sh: all green", the long tier ran. The first green full
  check since session 5's. Restarted at 48 jobs at 03:41Z when the box's load fell to about 2 (Sunday). Log:
  `internal/pending/m4.6/s8/box-full-check.log.gz`. (`25b5c932`, a new twin test after it, ran on its own: both modes
  pass.)
- **CI.** Nightly 50490091122 (`506c145d`): every test slice red on every profile; diagnosed and fixed in the four
  commits (`internal/pending/m4.6/s8/status-details.md`, "CI read"), confirmed only by the next CI run after your push.
  Run 50565498625 (your push of `07708f61`, the PR tier in parts, its first run): Windows and both `static` parts
  green; every test part red on both platforms, each failure one of the nightly's causes (Linux: only the 18 VIR cases
  of `f546079c`, the tests 0 failed; macOS: the fortify set of `9a298425`); logs parsed into
  `internal/pending/m4.6/s8/ci/push-fails.txt`. Each part took 34 to 93 minutes (question 656's split works).
- **Pins:** EDG `f6ef17b29e`, Silicon `6b540aa45e`, vlibc `3e4d20f`: unchanged.
- **Machines.** This workstation: no process of the session's, the watchdog stopped (it killed nothing), the
  worktrees `audit-a` and `base-wt` and the refs `refs/tmp/m4.6-s8-*` removed, `build/m4.6/s8` (3.2 GB) and the
  scratchpad deleted after the reports went to `internal/pending/m4.6/s8/`; zombies 0 before and after; disk used/free
  264/170 GB before the deletion, 261/173 GB after (the start was not measured; session 7 closed at 259/175). The
  containers `cir-lib-ad` and `happy_goldstine` are not this session's. The box: container `m4.6-s8-check` (`--init`)
  removed, no process of ours, the bundle, the lane's ref and logs deleted, the lane `~/cerastes-e1e2/base` at
  `1e4a48da`; zombies 0 before and after; 346 GB free before and after.
- **What session 8 left:** record 0075 accepted (As built; item 14 amended for macOS); `plan.md`'s rows marked done
  (the next planning session moves them to `internal/notes/done.md`); `internal/questions.md` 665 to 667;
  `internal/notes/m4.6.md` "Session 8", `m8.md` "From M4.6 session 8", `s15.md`, `s14.md`, `side-sessions.md`;
  `internal/pending/m4.6/s8/` (`status-details.md`, `audits/`, `662/` with both designs and every probe, `ci/`,
  `reports/`, `briefings/`, `tools/`, the state log).

## 2. Owner steps

1. **Answer §8** (questions 663, 664, 667 and 668): 663, 664 and 667 have no default.
2. **Merge and push** when you agree (question 664): `git -C /home/mborland/Documents/cerastes/cerastes merge
   --ff-only m4.6`, then push `main`.
3. **Review** `internal/questions.md` 665 and 666 (your 15-minute defaults of this session).
4. **Start the next session:** if you answer 663 (a) or 668 (a), `cd
   /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6 && claude --agent orchestrator --model opus
   --effort xhigh`, first message `M4.6, session 9, questions 663 and 668 (internal/handoff.md §3)`; otherwise the next
   row, M4.7 Function pointers, needs its planning session first.
5. **When you like, a side session: the parallel lint** (§3, last item; unchanged).

## 3. The next session's first steps

- **CI first:** the run of your push. On macOS the about 70 C23 `<string.h>` tests should flip to their expected
  results, the two `restrict` pins and the native GCC build of `macro_channel_feature_posix.c` should pass, and the VIR
  stage should be green; a `program_macro_in_system_file` refusal on every unit that includes `<string.h>` would be
  record 0075 item 14's residual S3 (the driver's define read outside an `#if` line): fail closed, fix the macro
  channel's exemption with a record line. Linux: the VIR stage green; ubuntu-24.04's three exclusions. From the first
  macOS run's evidence, add Audit A1's S4 pins (`#define _FORTIFY_SOURCE 2` and `#undef _FORTIFY_SOURCE` before
  `<string.h>`; `platform: macos`).
- **Question 663 (662's rule), as you answer it:** rule P (design `internal/pending/m4.6/s8/662/design-P.md`: the
  record text in its §7, the tests in §6, the phase 2 plan in §7 of `design-B.md`: `src/vir/check.cpp` after
  `atoms(f)`, a new `src/viper/selftest_cases73.inc`); the two `old_loop_entry` tests rewritten with a designation, as
  you allow; the trusted `requires` mirror; record first, a full audit round with escapes (`pc_polar*.c`, `e1` to `e6`;
  and whether the chain rule spans separate `ensures` clauses, the way `pc_polar2.c` escaped the first design).
- **Question 668 (657's wider limit), as you answer it:** a design that extends question 657's fix from loops to a
  parameter's place lent to a callee beside a held group (Audit D2's `audits/d2/cell_beside_lit.c`).
- **Question 667, as you answer it:** if (a), a design: which configuration macros a verified file may not read
  (`_FORTIFY_SOURCE`, `__OPTIMIZE__`, `__EDG__`, ...), on record 0011 item 4's macro tracking; record first.
- **Should-fix items carried** (`status-details.md`): Audit B's guard test (or a fixed line-1 prefix); the pages' finer
  limits; `object_identity.py`'s stale constants.
- **The baseline** at the tip into `build/m4.6/s9/base` (`internal/pending/m4.6/s8/briefings/edg-backend-base.md`);
  before every commit lint the self-test's Viper and the regenerated corpus; never pass `--help` to the self-test; run
  every new self-test case through `run_tests.py`, not only the self-test binary.
- **Side session: the parallel lint** (your request, 2026-12-19). The corpus lint takes about 30 minutes and the lint's
  unit tests about 30, one job each. (1) Measure how the time splits between the token stage and the rules stage. (2)
  The token stage already shards Java processes by `CERASTES_JOBS` (`scripts/viper_tokens/token_check.py`); sessions cap
  it at 1 only by the workstation's memory rule: allow 4 to 8 when no verifier runs are going. (3) The rules stage is a
  sequential loop in `scripts/lint_viper.py`'s `main()`: a process pool over files, problems in input order, cross-file
  state per process; proof: serial and 8-worker output byte-identical over the corpora and `scripts/testdata`, then a
  short read. (4) `scripts/test_lint_viper.py` sharded by class. Your answer 659 (the grouping pass by parsed tree)
  belongs there too. About 2 to 3 hours.

## 4. Rules for every session

- **The rules live in three places:** `CLAUDE.md` (invariants, commands, conventions), `plan.md`'s "Session protocol"
  (planning, running and cleanup rules; the consumer rule in M4), `.claude/agents/orchestrator.md` (the execution
  session's standing rules: reading, questions, audits, commits, stopping, cleanup, document budgets).
- **The owner's 15-minute rule (2026-12-09):** "In the future if it's more than 15 minutes waiting on me for an answer
  just proceed with the recommended one and log it": a question that waits on the owner more than 15 minutes gets its
  recommended (fail-closed) answer, built and logged in `internal/questions.md` and the status entry for review; a
  stop with no fail-closed option still waits.
- **Machine limits (owner, 2026-12-06, after the workstation was OOM-killed):** at most **12 concurrent verifier runs
  across all agents together** (a `cerastes verify`, a Silicon JVM, a `run_tests.py` or `viper_mutate.py` worker each
  count); batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`, never a bare `&` loop; the orchestrator gives
  each agent its share in every briefing and watches `pgrep -c java`. **One `run_tests.py` runner at a time.** A
  mutation lane keeps its Viper in a private `--vpr-dir`. **Run every lint with `CERASTES_JOBS=1`.** **No-Silicon
  probes go through the regeneration hook** (`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py`).
  If the desktop dies, resume with `--resume`. **The owner's rule (2026-12-16): "if you kill a run make sure that you
  cleanup everything"**: after any stopped or timed-out run, check `ps` for its z3/java and kill the process group; run
  direct Silicon under `setsid` or GNU `timeout`; budget by memory too (about five `strcmp`-heavy runs at once on 29
  GB). The watchdog in `internal/pending/m4.6/s3/` (`watchdog.sh`) kills orphaned provers: start one per session,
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
  many jobs as memory allows, not just 24; 2026-12-19: more than 24 at the weekend if the load is low; session 6 ran 80 of 172 cores (251 GB) and three `strcmp`
  long-tier runs passed 900 s, though they finish within 459 s on a quiet machine and session 5's check at 48 jobs was
  green: the cause is not confirmed; their limit is now 1800 s); the recipe:
  `internal/pending/m4.6/s6/briefings/full-check.md` (a bundle into the lane `~/cerastes-e1e2/base`, `docker run -d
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
- **Commits:** local, without asking; no Claude attribution trailer or session line (`CLAUDE.md`); the owner pushes; a
  retired test is deleted in the working tree and its deletion staged only in the commit that lands its feature; a new
  `.inc` under `src/` keeps its `git add -N`.
- **The close:** the cleanup on every machine and the document budgets (`.claude/agents/orchestrator.md`, "Closing the
  session"); this file rewritten within 250 lines.

## 5. Known gaps carried

`internal/notes/m8.md` (its last blocks, "From M4.6 session 8" the newest), `internal/notes/s14.md`, `s15.md`, `m4.8.md`,
`s12.md`, `s13.md`, `s9.md`, `m5.md`, `m4.5f3.md`. M4.6's own "Not built" list with its homes is record 0075's.
`internal/notes/m4.6.md` "Session 2" to "Session 8" hold what later work must know. Open after session 8:
- **A trusted contract that states a pointer identity is unsound** (question 662; older than M4.6): question 663.
- **Question 657's limit is wider than recorded** (fail closed, exit 3 "cerastes bug"): a function that reads a literal
  and lends an owned place of its parameter to a callee, with no loop (Audit D2); a rows parameter lent to `strcpy`
  beside a literal (Audit A2): question 668.
- **A program's own text that reads `_FORTIFY_SOURCE`** (and other configuration macros the two builds define
  differently) verifies what is not compiled (record 0075 item 14, residual S2): question 667's design.
- **The lint's grouping pass** still accepts some regrouped clauses (your answer 659: the parallel-lint side session)
  and Audit L1L's snapshot-rule items (lint layer only): session 7's lists in `internal/pending/m4.6/s7/status-details.md`.
- **Part M:** `argv[i]` outside `main` fails `lifetime`; the argument strings are not modelled (581); an `ensures` of
  the entry deeper than the encoder's limit is refused with an untrue text (`main_args_reject_ensures_argc_deep.c`).
- **The checker crashes** on an `ensures` nested about 205 levels deep in an ordinary function.

## 6. Process notes

`internal/notes/process.md`. From M4.6 session 8: [a VIR self-test case's description is its `.vpr`'s first line and the
harness reads header keys there: run every new case through `run_tests.py`, and compare every error Silicon reports,
not the first]; [before a long background run, check whether earlier proofs already cover most of it: session 7's
"no base case differs" reduced 4,701 Silicon runs to 90]; [the harness self-test through a frozen-binary wrapper fails
on paths: run `scripts/test_run_tests.py` directly on `build/`]; [an auditor's `setsid` without `--wait` detaches the
probe and loses its output: run probes in the foreground under `timeout`]; [a possessive after a code span breaks the
next span in AsciiDoc: the HTML check catches it]; [inserting a section between an anchor line and its heading moves
the anchor: no check catches it].

## 7. Acceptance

Session 9's, if you start it: questions 663 and 668 as answered, each with its record, pins, audit and commit; the
macOS CI result read; the full check once after the last code change; the cleanup on every machine; the status entry
(60 lines at most) and this file (250 lines at most).

## 8. Questions for the owner

1. **Question 663: question 662's rule, redesigned.** **Unsound today** (older than M4.6; no wrong verdict in the suite);
   every option is fail closed, and every option changes existing `expect:` lines, so it has no 15-minute default.
   - *The facts.* A bodiless `bool same(char *a, char *b) CERASTES_ENSURES(r, r == (a == b));` reads `==` as the model's
     identity (decision 0037 item 12), so a caller proves `same(&x[1], &y[0]) == 0` while C may return 1. Your answer
     (a) to 662 ("refuse unless the comparison row's condition is stated"), built literally, turns about 40 existing
     tests into rejections, among them the idioms `ensures(r, r == a)` and `*pp == old(*pp)`. A narrower first design
     still let the hole through `||` (`r == 1 || a != b` with `r == 0 || a == b` verifies the wrong claim: two probes).
     **Rule P** (`internal/pending/m4.6/s8/662/design-P.md`): accept a comparison where C's answer implies the model's
     (`!=` claimed, `==` denied), one between two pointers whose atoms exclude one past the end, and a *designation*
     ("the result, or a cell the function owns, is this argument": `r == a`, `*pp == old(*pp)`); refuse a comparison
     whose answer feeds another value (`r == (a == b)`), a claimed `==` between two inputs, and two designations of one
     result joined by `&&`. It flips 2 tests (`old_loop_entry_given_plain.c`, `negative/old_loop_entry_given_equal.c`,
     which use the refused form on purpose). A designation stays a trusted obligation (the function must return that
     very pointer, which no syntax can check); only your literal rule avoids it. The trusted `requires` has the mirror
     hole; the same rule closes it with 0 flips.
   - *Options.* (a) Rule P, the 2 tests rewritten with a designation, and the `requires` mirror, in session 9 (about 4
     hours with its audit). (b) Your literal rule (about 40 flips; `r == a` cannot be written without a body). (c) M4.8.
   - *Recommendation:* (a). Rule P has had no independent read yet (no audit; one advisor call timed out): session 9's
     full audit round is its first.
2. **Question 664: may I fast-forward `main` and push?** Not a soundness matter. `m4.6` holds the four commits of §1;
   only the push lets GitHub's macOS runner confirm the macOS fix (and the Linux VIR stage). *Options:* (a) push (you
   run §2 step 2, or tell the next session to); (b) wait. *Recommendation:* (a). No default: nothing is pushed without
   your word.
3. **Question 668: question 657's limit is wider than recorded.** Fail closed (exit 3 with "internal check ... cerastes
   bug", never a wrong proof), but a user meets it early: a function that reads a string literal (or calls one that
   does) and lends a place of its own parameter (`cerastes_owns(*p)`) to a callee ends in the internal check, with no
   loop, for an `int` cell as for a `char *` cell (Audit D2's probe `internal/pending/m4.6/s8/audits/d2/
   cell_beside_lit.c`); so does a rows parameter lent to `strcpy` beside a literal (Audit A2). Question 657's fix
   covered a loop's places only. *Options:* (a) extend the fix in session 9 (a design like 657's: the held group's share
   beside a lent place; an audit; its own commit); (b) leave it a listed limit (stated on `memory.adoc`), M8.
   *Recommendation:* (a). *If you say nothing:* (a) as session 9's work, after question 663.
4. **Question 667: a program's own text that reads `_FORTIFY_SOURCE`.** **Unsound in principle** (a wrong verification,
   no instance in the suite), of a class older than M4.6. Since this session's macOS fix, `#if _FORTIFY_SOURCE > 0` in a
   program's own text reads 0 under cerastes on macOS and 2 in the native build (on Linux GCC's `-O2` defines 3, and
   `#ifdef __EDG__` already verifies a branch the native build never compiles), so what is verified is not what is
   compiled. Asked at 02:33Z with a 15-minute default of "(a) as scheduled work", which builds nothing and so settles
   nothing: it stays open. *Options:* (a) refuse a verified file's own text that reads a configuration macro the two
   builds define differently, after a design (which macros; record 0011 item 4's macro tracking exists), in session 9
   or a side session; (b) document it only (it is stated in record 0075 item 14 and on `verifying.adoc`), M8.
   *Recommendation:* (a).
