# Handoff after M4.7 session 1 (2026-12-21): record 0076 filed, Step 0 done, the fork series committed; nothing of function pointers built yet; next: M4.7 session 2, Part A

**Who reads this:** every session of this row, all of it, after `CLAUDE.md`. It is kept short on purpose (owner,
2026-12-04: at most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner
questions). Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files),
`internal/questions.md` (every settled question) and in git. A session adds nothing here but its own state, steps and
open questions.

**This file is the branch `m4.7`'s.** Two other sessions were live beside this one, each on its own branch and
worktree: **M4.6's session 10** (question 667; branch `m4.6`), which writes `main`'s handoff, and **S11** (loop places;
branch `s11`, plan `.claude/plans/s11-loop-places.md` on `main`). Their state, owner steps and questions (from 671; 750
to 757) are there, not here. **Merge M** (§3) brings them in.

**M4.7 makes C function pointers verifiable**: a function type carries a contract, written on its typedef; a call
through a pointer is checked against it; the place where a function becomes a pointer is where cerastes proves that the
function meets it. The plan: `.claude/plans/m4-7-function-pointers.md` (nine sessions, likely eleven); the rule:
**`internal/decisions/0076-function-pointers.md`, which wins over the plan**. **1 session of 9 (likely 11) used.** This
session only prepared, as planned:
- **Record 0076 is filed** (`a66e596e`), after the spikes and one advisor checkpoint. The checkpoint changed the plan's
  item 8: two programs verified wrongly under the rule the plan had for `static` locals (question 719).
- **The Silicon spikes passed** (S62): the dispatcher, and the predicate instance over `*n` that `byref.c` needs; every
  must-fail twin fails at a row that has a category. The IL probes (P94) took the plan's first branch in every row.
- **The fork series is committed** on the fork's branch `cerastes-fntype` (four commits, tip `59c521cb6e`), local:
  `requires` and `ensures` can stand on a typedef of a function type. Its suites, its audit and its merge are session
  3's.
- **Commit R** (60c53de0): seven messages and 16 test comments name the right home of forms this row does not build.
- **Part A's tests are written, not run** (139 files): every outcome in them is a prediction.

## 1. State

- **Git.** Branch `m4.7` (worktree `.claude/worktrees/m4.7`) = `6e27aaf7` (`main` when the row was planned) +
  `b22e7529` (the planning) + `a66e596e` (the record, Step 0) + `60c53de0` (Commit R) + the close. **Not pushed.**
  `main` has moved since: `ae534ff6`, S11's planning (documents only), so it cannot be fast-forwarded to this branch
  before Merge M. The branches `m4.6` and `s11`, their worktrees and the main checkout were not touched.
- **The full check** (`CERASTES_LONG=1 scripts/check.sh`, on the box, 64 jobs, at `60c53de0`): **green**, first run
  (22:16Z to 23:42Z): 30,915 passed, 0 failed, 12 skipped (11 for macOS only, and the VeriFast originals); native-ok
  clang and GCC 5,962 each; the corpus lint 12,696 files clean; the VIR self-test 4,802 lowering and 1,418 rejection
  cases, 0 problems, its run 4,802 passed and its lint clean; headers, docs, the token table, the walker oracle and
  `check_parts.py` clean; the long tier ran. Log: `internal/pending/m4.7/s1/box-full-check.log.gz`.
- **The baseline** at `b22e7529`: the VIR self-test 4,802 lowering and 1,418 rejection cases, 0 problems; 4,802
  self-test files and 12,696 regenerated files linted with no file refused; the rejection corpus 4,731 runs, 6,873
  lines, 0 mismatches. It is deleted with the session's scratch: session 2 cuts its own.
- **CI:** nothing of this branch has run there.
- **Pins:** EDG `f6ef17b29e`, Silicon `6b540aa45e`, vlibc `3e4d20f`: unchanged.
- **The fork.** `~/Documents/compiler` is on `cerastes` (`f60b5cabed`), untouched. The series' worktree is
  `.claude/worktrees/m4.7-fork` (4.8 GB with its `build/`, kept for session 3). `.claude/worktrees/m4.7-edg` does not
  exist yet.
- **Machines.** *This workstation:* the session started no container and leaves no process; removed: the worktree
  `base-wt`, two refs under `refs/tmp/`, the bundles, the baseline's outputs and the frozen binaries. Kept: this
  worktree's `build/` (session 2 builds there) and the fork's worktree. Zombies 1 before and 1 after: the desktop's
  speech service (`sd_espeak-ng-mb`), not ours. Disk used 267 GB before, 296 GB after (the other two sessions wrote
  here too). *The box:* the container `m4.7-s1-check` (`--init`) removed, none kept; bundles, logs and the check's
  generated Viper deleted. Kept: the lane `~/cerastes-m4.7/base` (6.4 GB) for the row's later full checks. Zombies 0
  before, 0 after. Disk used 398 GB before, 413 GB after (others use it too).

## 2. Owner steps

1. **Answer §8.** 722 (its first form) is wanted before session 2 builds Part A; 717, the one with a soundness side,
   before Part X (session 3); **718 must be answered before Part C's commit (session 5)**: it edits an `expect:` line,
   so no default stands for you.
2. **Review** `internal/questions.md`, "M4.7 session 1" (719 to 721, settled with the advisor) and the planning's 704
   to 713.
3. **Start the next session:** `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7 && claude --agent
   orchestrator --model opus --effort xhigh`, first message `M4.7, session 2, from Part A
   (.claude/plans/m4-7-function-pointers.md)`.
4. **Nothing to push yet.** Pushing the branch `m4.7` is your choice; the fork's push is asked for in session 3, when
   the series is merged into its `cerastes`.

## 3. The next session's first steps (session 2: Part A, Commit 1)

- **Merge M first, if `main` holds session 10's close commit** (`git log main`): `git merge main` here, never a rebase;
  the plan's §0 says which files conflict and who resolves each; then the build, the baseline at the merged tip, this
  row's tests. **S11 is newer than the plan:** if `main` holds its close too, the same merge brings it in; if S11
  closes later, a second merge does, at a split point, by the same rules (the plan has one merge: a deviation to list).
  S11 changes emitted Viper: its lists `internal/pending/s11/s<n>/va-list.txt` and `vb-list.txt` say which files may
  differ afterwards.
- **While another orchestrator is live** (`pgrep -af 'agent orchestrator'`, its directory in `/proc/<pid>/cwd`), the
  plan's §0 "Beside M4.6's session 10" binds: at most 5 verifier runs (S11 holds itself to 3) and never more than 12
  minus `pgrep -c java`, no watchdog, no local `check.sh`, nothing of ours on the box beside another session's full
  check.
- **Read** record 0076 in the place of the plan's §2, `internal/notes/m4.7.md` "Session 1" (what Part A must know, with
  file and line), the plan's §4 "Part A" and §7 to §9.
- **The baseline** at the branch's tip: `internal/pending/m4.7/s1/tools/baseline.sh` (paths to change; pass the
  self-test lint `st/*.vpr`, not the directory: a directory without a MANIFEST is reported as one problem).
- **The test-mutator, before Part A's build is ready:** drop the ten near-duplicates `INDEX.md` names, bring the 61
  `error` headers to the grammar of question 720 (`expect: error function-type:<row category> @ L<n>`, with the
  harness's change and its self-test), add the tests record 0076 gained at its filing (an escaped `static` local is
  Part X's), a block-scope `extern` declaration of a function pointer, S62 (a)'s fixtures into
  `tests/viper-smoke/memory/` with their twins (the two `_unframed` ones verify a wrong emission on purpose: labelled
  as controls, or left out; they are no rule's must-verify test).
- **Audit A's list** grew by: the implicit atoms of the two synthesized functions are a set; the front end takes two
  contract types, the plain type and C's compatible enumeration types as one type without a word; `?:` is typed by its
  first arm; the lint refuses any range on a pointer's formal.
- **Flips in Part A:** `reject_function_pointer.c` (F2) and `range_reject_function_pointer.c` (F5: the plan lists it
  for Part R; its new line is a `rejected` at the range atom).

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
  session starts at phase 2 with its own hashes and names; a bundle into **this row's lane `~/cerastes-m4.7/base`**,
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

M4.6's are in `main`'s handoff §5 and `internal/notes/m8.md`, `m4.8.md`, `s15.md` (Merge M folds them in). This row's:
- **Unsound in principle, older than this row (question 717):** an exported function sets its `static` local, calls a
  function that is only declared and reads the local again: cerastes keeps the old value although that function may
  have called it back. Stated in record 0076 item 8 and record 0041 (corrected); not yet on a page. Probe:
  `internal/pending/m4.7/s1/orch/o1_exported_static_callback.c`.
- **What S62 (c) does not carry** (Part N1 spikes it or refuses it): two instances in one contract with a loaded
  pointer among them, two places with `*n == *m`, a predicate loop beside `owns(*n)`, the call through a pointer inside
  the by-reference filter.
- **The fork series** compares a typedef's declarations, but not two typedefs of one name that C++ lookup merges (a
  using-declaration after a typedef, two using-directives): P94 (d), session 4.
- **Every form of record 0076's "Not built"** is refused today and gets its pin with its part.

## 6. Process notes

`internal/notes/process.md`. From this session: [a tool copied from an earlier session may still name that session's
branch: `land.sh` would have moved `m4.6`, live beside us; grep the copies for branch names before the first use]; [a
session that only prepares takes about 4 hours, not 9: the agents run at once and nothing waits on Silicon]; [the
advisor's checkpoint before a record is filed found the row's most serious error; it had the evidence on disk and the
draft whole].

## 7. Acceptance

Session 2's (the plan's §10): Commit 1 (Part A) with its proofs and Audit A passed; the full check once after the last
code change; Merge M if it can be; the cleanup on every machine; the status entry (60 lines at most) and this file (250
lines at most).

## 8. Questions for the owner

1. **Question 717: a `static` local that a function called back by name can change.** **Unsound in principle today,
   older than this row** (a wrong program can be reported as verified).
   - *The facts.* This program is verified today, and the `check` can fail:
     ```c
     void fire(void);                 // defined in another file, may call g(0)
     int g(int x) { static int n; n = x; if (x > 0) fire(); CERASTES_CHECK(n == x); return 0; }
     ```
     `g(1)` sets `n` to 1, `fire` calls `g(0)`, which sets `n` to 0, and the `check` compares 0 with 1. cerastes checks each
     file on its own and trusts `fire`'s contract; for a global, that contract has to say that it changes (record 0041 item
     3), but a contract cannot name a `static` local, so nobody is told. It needs an exported function that owns or reaches
     a `static` local and calls a function that is only declared, which calls back into this file by name. Record 0076
     closes the same hole for call-backs through a function pointer (question 719), not for this one, with or without
     function pointers in the file.
   - *Options.* (a) Close it in Part X (session 3), which builds the same mechanism: after a call of a function that is
     only declared (vlibc's apart), the `static` locals of this file's exported functions are unknown. Price for users:
     a program that relied on such a value gets a new error, and two such calls in one expression can be reported as
     `unsequenced`; the way out is a file-scope variable, which a contract can name. Price for the row: an audit of its
     own and the proof that only the listed tests change, not sized. In the suite's 12,696 regenerated files **one
     test** has the shape (`owning_field_cover_fresh_leak.c`, both modes), so its Viper would change; whether its
     `expect:` line would is not run. (b) A side session after M4.7, the limit stated on the "Verifying a program" page
     meanwhile. (c) Only state the limit.
   - *Recommendation:* (a). Unanswered when Part X starts, (a) is built; if that test's `expect:` line would change, it
     waits for you.

a

2. **Question 718: one `expect:` line outside the plan's list of tests that may change.** **Fail closed. It needs your
   answer: no default is taken for an `expect:` line** (before Part C's commit, session 5).
   - *The facts.* `tests/memory/negative/forall_reject_form_pointer_global.c` pins two errors: a function pointer named
     in a quantifier (`forall_function @ L20`, which stays) and, because no global function pointer is accepted today,
     `unsupported_type @ L17` at the global's declaration. Your answer 700 has Part C accept such globals, so the
     second line goes. The planning's list (F4) missed this file.
   - *Options.* (a) F4 gains the file: L17's line is dropped when Part C lands, L20's stays. (b) Rewrite the test so
     that it does not declare a global. *Recommendation:* (a).

a

3. **Question 722: two forms nobody asked you about.** **Fail closed** (both are refused with a message; that is what
   stands until you answer). Your answer 700 was "every position", so each is a hole a user may meet.
   - *A `const` local or parameter that is a function pointer* (`int (*const p)(int) = inc;`). The plan sends every
     `const` function-pointer object that is not an array to S15 (question 711), whose reason is read-only storage; a
     local or a parameter whose address is not taken needs none (a `const int` local and an `int *const` local verify
     today). *Options:* (a) accept it in Part A (session 2): the record's S15 line amended first, a small change and
     about four tests (an estimate); (b) leave it to S15. *Recommendation:* (a).

a

   - *A predicate of your own over a structure with a function-pointer member* (a list node that holds a callback,
     owned by a recursive predicate). *Options:* (a) refuse it, home M8, as record 0076 has it; (b) build it in Part C
     (session 5): the lint's share is about 15 lines, the encoder's and the lowering's are not sized; session 2 would
     size it and tell you before Part C. *Recommendation:* (a), and (b) if you expect to write such predicates.

b
