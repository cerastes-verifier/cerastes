# Handoff after M4.6 session 9 (2026-12-20/21): questions 663 (rule P) and 668 (a lend beside a held group) committed; the full check green; next: M4.6 session 10 for question 667 (the owner's call, §8) or M4.7's planning

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**S11 (the loop place of a pointer into a heap structure's member) is done, in one session (2026-12-21/22), on the
branch `s11`, not pushed** (the rest of this file is M4.6 session 9's): `ddfca580`, `cd75cad7` (record 0065 item 19),
`053f1695` (Commit 1), `b9c66632` (Commit 2), `f9c57b8c` (2m, four tests), the close. **A session that merges S11 expects
exactly these older programs to change their Viper:** `internal/pending/s11/s1/va-list.txt` (38), `vb-list.txt` (52), and
the self-test cases of `va-selftest.txt` and `vb-selftest.txt`.

**M4.6 Chars and strings** closed in session 8 (record 0075 accepted). **Session 9** built two of your answers, on the
branch `m4.6`, nothing pushed (**9 of 10 sessions used**; question 627 accepted ten):
- `d73ea998`, **question 663 (rule P)**: in the contract of a function without a body, a pointer `==`, `!=` or ordering
  is accepted only if it is weak, stated by atoms, same-root, a designation of an output whose place holds no loaded
  pointer, or a frame tie `P == old(P)` of a cell the `requires` owns; the trusted `requires` is the mirror; everything
  else is refused at the comparison (decision 0037 item 12, amended). The two `old_loop_entry` tests are rewritten on
  your answer to question 669. Three audit rounds (P, P2 blocking; P3 passed).
- `3ed5d389`, **question 668**: a function that holds a string literal or a `const` global may lend a place of its own
  parameter (or of a never-assigned pointer-local copy of it: your answer to question 670) to a callee; this ended in
  an internal check (exit 3). Record 0075 item 9 amended; the lint's `lint_held_lends`. Audits Q and QL passed with
  should-fix; QL2's re-read found nothing unsound.
- **Question 667:** a design only (`internal/pending/m4.6/s9/667/design-667.md`); its decisions are §8's.
- The session paused about 22 hours on the weekly API limit (2026-12-20 14:55Z to 12-21 12:44Z).

## 1. State

- **Git.** Branch `m4.6` (worktree `.claude/worktrees/m4.6`) = `main` (`e27bfed6`, pushed) + `d73ea998`, `3ed5d389`,
  `47cc9a23` (a page fix), `e39833a8` (two test twins) and the close. **Not pushed.** The main checkout still holds your
  answers to session 8's questions as an uncommitted edit of `internal/handoff.md` (recorded in `internal/questions.md`;
  the diff saved in `internal/pending/m4.6/s9/main-checkout-handoff-answers.diff`): §2 step 1 removes it before the
  fast-forward.
- **The full check** (`CERASTES_LONG=1 scripts/check.sh`, on the box, 24 jobs, at `47cc9a23`): **green** (15:49Z to
  18:57Z): 30,911 passed, 0 failed, 12 skipped (native-ok clang and GCC 5,962 each); the corpus lint 12,692 files clean;
  the VIR self-test 4,802 lowering and 1,418 rejection cases, 0 problems, its run 4,802 passed and its lint clean;
  headers, docs, the token table, the walker oracle and `check_parts.py` clean; "check.sh: all green", the long tier
  ran. A first run at `3ed5d389` stopped at the doc check (a bare C++ on `memory.adoc`; fixed in `47cc9a23`). `e39833a8`
  (two test twins, after it) ran on its own: 4 passed. Log: `internal/pending/m4.6/s9/box-full-check.log.gz`.
- **CI.** Run 50629777328 (your push of `e27bfed6`): **green on every job**, macOS included: session 8's macOS fix
  (`-D_FORTIFY_SOURCE=0`) and the Linux VIR stage are confirmed. Nightly 50628658871 (`07708f61`, before those fixes):
  red on the old causes.
- **Pins:** EDG `f6ef17b29e`, Silicon `6b540aa45e`, vlibc `3e4d20f`: unchanged.
- **Machines.** This workstation: no process of the session's (the watchdog stopped: it killed nothing;
  its first 16-hour run ended at 05:20Z on 12-21 and it ran again from 15:36Z), the worktrees `base-wt`, `audit-p`,
  `wt-668`, `q-wt` and the refs `refs/tmp/m4.6-s9-*` removed, `build/m4.6/s9` (9.7 GB) and the scratchpad (134 MB)
  deleted after the reports went to `internal/pending/m4.6/s9/`; zombies 0 before and after; disk used/free 261/173
  GB at the start, 261/173 GB after. The containers `cir-lib-ad` and `happy_goldstine` are not this session's. The box:
  container `m4.6-s9-check` (`--init`) removed, no process of ours, both bundles, the lane's refs and logs deleted,
  the lane `~/cerastes-e1e2/base` at `47cc9a23`; zombies 0 before and after; 465 GB free after.
- **What session 9 left:** decision 0037 item 12's amendment (rule P), record 0075 item 9's (668, 670) and its As built
  line, decision 0038 item 9's lint line; `internal/questions.md` 663 to 670 and the settled items; `internal/notes/
  m4.6.md` "Session 9", `m8.md` "From M4.6 session 9", `m4.8.md` (the lint's open items), `process.md`;
  `internal/pending/m4.6/s9/` (`status-details.md`, the audit reports and probes, both designs, 667's design, the
  briefings, `tools/`, the state log).
- **S11** (worktree `.claude/worktrees/s11`): **its one full check, at `b9c66632`, ended red on seven Silicon timeouts**
  under the box's load (the suite: 0 failed). Here the seven passed, and so did every stage the run had not reached; no
  single green run exists (the status entry).

## 2. Owner steps

0. **S11: fast-forward and push**, before another session's close is merged: `git -C
   /home/mborland/Documents/cerastes/cerastes merge --ff-only s11`, then push `main`. If `main` moved: a session in the
   S11 worktree, first message `S11, Merge M (internal/handoff.md §2 step 0)`, merges `main` into `s11`, repeats both
   parts' proofs and one full check. Then §8 question 3 and `internal/questions.md`, "S11 session 1". (Step 1 is done.)
1. **In the main checkout**, drop your answers' edit (they are recorded): `git -C
   /home/mborland/Documents/cerastes/cerastes checkout -- internal/handoff.md`; then **merge and push** when you agree:
   `git -C /home/mborland/Documents/cerastes/cerastes merge --ff-only m4.6`, then push `main`.
2. **Answer §8** (questions 671 and 672).
3. **Review** `internal/questions.md` "M4.6 session 9" (settled without you: with the advisor, the widening of rule P
   by ties, same-root comparisons and orderings and Audit P's and Audit P2's narrowings; by the orchestrator alone, the
   global tie root and `e3_not.c` (read by later audits), the harness's reason override, two parked tests, the lint's
   carried items, Audit Q's S1 to S3 as listed limits).
4. **Start the next session:** if you answer 672 (a), `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
   && claude --agent orchestrator --model opus --effort xhigh`, first message `M4.6, session 10, question 667
   (internal/handoff.md §3)`; otherwise M4.7 Function pointers needs its planning session first.
5. **When you like, a side session: the parallel lint** (§3, last item), which now also takes the lint's open items.

## 3. The next session's first steps

- **CI first:** the run of your push (the 663 and 668 tests on every profile; macOS sees them first there).
- **Question 668's mutation lane** ended in the session (1,005 mutants; two twins committed in `e39833a8`; two
  groups redundant by construction: `internal/pending/m4.6/s9/reports/test-mutator-668-report-4.md`): nothing owed.
- **Question 667, if you answer 672 (a):** build it from `internal/pending/m4.6/s9/667/design-667.md`: record first
  (record 0011 item 4, or 0075 item 14's S2 residual replaced: the design's §4 text), the two detectors (the pp_scan
  token reader and the macro invocation records), tag `config_macro_read`, the closed list of 88 names (as your
  answers to 672 set its groups), the design's 11 must-fail and 3 must-verify tests; about 400 lines of C++ and one
  audit round. The design found no own-text read in the suite (no flip). Audit A1's macOS S4 pins (`#define
  _FORTIFY_SOURCE 2`, `#undef _FORTIFY_SOURCE` before `<string.h>`; `platform: macos`) belong with it.
- **Should-fix items carried:** Audit B's guard test (or a fixed line-1 prefix of every self-test `.vpr`); the pages'
  finer limits (session 8's Audits D, D2); `object_identity.py`'s stale constants (34 TUs, 33 files); Audit QL2's D1,
  D2, N1 and the parked `ni_guard` tests' lint gap (`internal/notes/m4.8.md`, "From M4.6 session 9"); question 668's
  paragraph in `internal/encoding.md` beside question 657's (line 458; the edg-backend's file); a read of 663's page
  text against the final rule (narrowed twice after Audit P read the pages).
- **The baseline** at the tip into `build/m4.6/s10/base` (`internal/pending/m4.6/s9/briefings/edg-backend-base.md`);
  a binary built in a worktree reads that tree's `tests/vlibc/negative`: run its proofs from that tree.
- **Side session: the parallel lint** (your request, 2026-12-19). The corpus lint takes about 30 minutes and the lint's
  unit tests about 30, one job each. (1) Measure how the time splits between the token stage and the rules stage. (2)
  The token stage already shards Java processes by `CERASTES_JOBS` (`scripts/viper_tokens/token_check.py`); sessions cap
  it at 1 only by the workstation's memory rule: allow 4 to 8 when no verifier runs are going. (3) The rules stage is a
  sequential loop in `scripts/lint_viper.py`'s `main()`: a process pool over files, problems in input order, cross-file
  state per process; proof: serial and 8-worker output byte-identical over the corpora and `scripts/testdata`, then a
  short read. (4) `scripts/test_lint_viper.py` sharded by class (35 minutes whole today). Your answer 659 (the grouping
  pass by parsed tree) belongs there, and so do Audit QL2's D1, D2 and N1. About 3 hours.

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
  many jobs as memory allows, not just 24, always under `docker run --init --memory <n>g`: S11 filled the box once; 2026-12-19: more than 24 at the weekend if the load is low; session 6 ran 80 of 172 cores (251 GB) and three `strcmp`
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

`internal/notes/m8.md` (its last blocks, "From M4.6 session 9" the newest), `internal/notes/s14.md`, `s15.md`, `m4.8.md`,
`s12.md`, `s13.md`, `s9.md`, `m5.md`, `m4.5f3.md`. M4.6's own "Not built" list with its homes is record 0075's.
`internal/notes/m4.6.md` "Session 2" to "Session 9" hold what later work must know. Open after session 9:
- **A program's own text that reads `_FORTIFY_SOURCE`** (and other configuration macros the two builds define
  differently) verifies what is not compiled (record 0075 item 14, residual S2): question 667, designed (§3, §8).
- **Rule P's homes** (fail closed, M8): a `pure` application mapped to its callee's atoms; the stated forms `n >= 1`
  and `owns(**pp)`; an ordering stated by atoms; a designation through a loaded pointer whose links are tied.
- **Question 668's listed limits** (exit 3, fail closed): a pointer-local copy that is assigned, has its address taken
  or is copied again; a place through a loaded or global pointer; a structure with an array member lent whole; an owned
  range lent to a `reads_range` callee beside another read of the field; a `cerastes_live` site; a wrong program whose
  callee keeps a read cell (some outside the suite moved from `permission` to exit 3: question 671); two places lent in
  one call with no group; a slow wrong `strcpy` pair (300 s).
- **The lint** (lint layer only): QL2's D1, D2, N1; the `not_invalidating` marker under a guarded atom on a bodiless
  declaration (two tests parked); the grouping pass (your answer 659); Audit L1L's snapshot-rule items.
- **Part M:** `argv[i]` outside `main` fails `lifetime`; the argument strings are not modelled (581).
- **The checker crashes** on an `ensures` nested about 205 levels deep in an ordinary function.

## 6. Process notes

`internal/notes/process.md`. From M4.6 session 9: [a rule over contract syntax converges only when stated as an
invariant on what the model can name; two audit rounds closed spellings one at a time first]; [a scan is not a build:
pre-register the regeneration and treat an extra flip as a stop]; [build an independent item in its own worktree while
another item's audit may still send fixes into the shared build]; [`cut2.sh`'s `path=file` cuts one item's part of a
shared file]; [after an API-limit stop, resume each agent with a message: it continues from its state file]; [a
watchdog's life is its argument: restart it on a session that spans days].

## 7. Acceptance

Session 10's, if you start it: question 667 as you answer 672, with its record, tests, audit and commit; CI read; the
full check once after the last code change; the cleanup on every machine; the status entry (60 lines at most) and this
file (250 lines at most). M4.7's planning session sets its own.

## 8. Questions for the owner

1. **Question 671: some wrong programs outside the suite now end in the internal check instead of `permission`.**
   **Fail closed** either way (exit 3 says "cerastes bug" instead of naming the user's error; never a wrong proof).
   - *The facts.* Question 668's fix lends a parameter's own place with a smaller amount. Every program of the suite keeps
     its Viper. Audit Q found that outside the suite, in a program that declares a predicate (Silicon checks it in its
     other exhale mode) or whose call aliases a place the caller can prove, a lend that verified before now gets the new
     text and still verifies, and a wrong program of those shapes whose callee keeps the cell moves from its
     `permission` error (exit 1) to the internal check (exit 3) (probes `w8k_provable_alias_keep.c`,
     `p3_pred_reads_keep.c` in `internal/pending/m4.6/s9/audits/q/q/`). Stated in record 0075 item 9.
   - *Options.* (a) Accept it as the listed limit it is now. (b) A later session restores the old text in those shapes
     (by Silicon's exhale mode and a provable alias): a design and an audit round.
   - *Recommendation:* (a); (b) belongs with the lint side session's next round of 668 work if you want it.

b

2. **Question 672: question 667's build** (the design `internal/pending/m4.6/s9/667/design-667.md`). **Unsound in
   principle** today (your answer (a) to 667 stands): a program's own `#if _FORTIFY_SOURCE` or `#ifdef __EDG__` verifies
   a branch the native build does not compile.
   - *When.* (a) M4.6 session 10, the tenth you accepted (about 400 lines of C++, record first, one audit round; no
     test flips). (b) A side session. (c) After M4.7.
   - *The design's three decisions* (each its recommended default): (i) groups D (compiler identity: `__GNUC__` is 4
     under cerastes and 16 under gcc-16, `__clang__`, `__VERSION__`) and E (`__has_builtin`, `__has_attribute`, ...)
     in the first build: **yes** (the commonest tests in portable code; the same reasoning as question 647's
     `__has_include`); (ii) groups F (`__cpp_*`, `__cpp_lib_*`) and G (instruction-set macros) later, as stated
     residuals: **yes**; (iii) a listed name in a skipped group or an unused macro body refused too, as `__COUNTER__`
     already is: **yes**.
   - *Recommendation:* (a) with the three defaults.

b, can be done in the same side session as the questions above and below

3. **Question 763 (S11): a loop beside a structure pointer that may be null reports a false `permission`.** **Fail
   closed** (a correct program is refused; no wrong program verifies); older than S11 and outside its plan.
   - *The facts.* `struct pair *p = NULL; if (c) { p = calloc(...); } int *x = malloc(...);`, then a loop that writes `p->a`
     under `if (p != NULL)` and writes `*x`: the write of `*x` is `permission`, since nothing proves that `x` is not the
     address of a null `p`'s member. It needs `p` declared before `x` and a member of the type `x` points to; no array.
     Workaround (Memory page): declare `p` after `x`, or start the loop only where `p` is not null. A structure
     **parameter** that may be null probably fails too, without the first workaround. The fix is S11's null test at one
     more kind of comparison: the Viper of 122 programs would change (by a script), 9 where an outcome could.
   - *Options.* (a) A short session of its own before M4.8 (the rule, its proofs, an audit). (b) M4.8, which you said is
     getting too much (499). (c) M8, as pinned: the pages' own idiom `p == NULL || ...` keeps failing there until then.
   - *Recommendation:* (a), the advisor's too. Unanswered: nothing is built.

   a
