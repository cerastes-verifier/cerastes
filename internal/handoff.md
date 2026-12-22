# Handoff after M4.7 session 2 (2026-12-22): function pointers as parameters, arguments and locals verify (Commit 1), and a function defined elsewhere can no longer change a `static` local unseen (Commit 2); next: M4.7 session 3, the fork lane's end and the pin

**Who reads this:** every session of this row, all of it, after `CLAUDE.md`. It is kept short on purpose (owner,
2026-12-04: at most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner
questions). Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files),
`internal/questions.md` (every settled question) and in git. A session adds nothing here but its own state, steps and
open questions.

**This file is the branch `m4.7`'s.** **M4.6** is live beside it (branch `m4.6`: its session 10 closed on that branch, its session 11
was running at this close); its state, owner steps and questions are in its own handoff. **S11** is done and in `main` (`119d3d93`,
pushed on 2026-12-22, with your answers to its questions). **Merge M** (§3) waits until `main` holds M4.6's close too.

**M4.7 makes C function pointers verifiable**: a function type carries a contract, written on its typedef; a call
through a pointer is checked against it; the place where a function becomes a pointer is where cerastes proves that the
function meets it. The plan: `.claude/plans/m4-7-function-pointers.md` (nine sessions, likely eleven); the rule:
**`internal/decisions/0076-function-pointers.md`, which wins over the plan**. **2 sessions of 9 (likely 11) used**; this one did
session 2's Part A and Part X of session 3.
- **Commit 1, Part A** (`bd865404`): plain function types; function pointers as parameters, arguments and locals whose address
  is not taken (`const` ones too); a function's name where a pointer is expected; the dispatcher; calls through a pointer;
  the new error category `function-type`; a recursion through a pointer is refused.
- **Commit 2, Part X** (`c17d04a6`): what a function defined elsewhere can change. It closes question 717 (a wrong program that
  verified before this row): after a call of a function that is only declared, the `static` locals it could reach by calling
  back are unknown. Declared-only functions may take and return function pointers.
- **Audits:** Part A one round and a re-read, Part X five short rounds: about 1,000 programs. They found wrong programs of one
  family that verified (a function of another file returns the address of a `static` local of this file, or of a part of it, also
  under another integer type), all older than this row, and closed them.

## 1. State

- **Git.** Branch `m4.7` (worktree `.claude/worktrees/m4.7`) = session 1's close `96c3514b` + `fa759b07` (your answers to 717, 718,
  722) + `bd865404` (Commit 1) + `c17d04a6` (Commit 2) + the close. **Not pushed.** `main` is `119d3d93` (S11), so it cannot be
  fast-forwarded to this branch before Merge M. The branch `m4.6`, its worktree and the main checkout were not touched.
- **The full check** (`CERASTES_LONG=1 scripts/check.sh`, on the box, 24 jobs, at `c17d04a6`, 10:34Z to 14:12Z): **green**, once, no rerun: 32,407 passed,
  0 failed, 12 skipped (native-ok clang and GCC 6,261 each); the corpus lint 13,376 files clean; the VIR self-test 4,860
  lowering and 1,483 rejection cases, 0 problems, its run 4,860 passed and its lint clean; the harness's own tests, the token
  table, the walker oracle (136 goldens) and the docs clean; "check.sh: all green", the long tier ran. Log:
  `internal/pending/m4.7/s2/box-full-check.log.gz`. The close commit after it holds documents only.
- **The proofs** of Commit 2 against the session's baseline (`fa759b07`): 12,694 existing regenerated files byte-identical; the only two
  that differ are both modes of the test of question 725; the rejection corpus differs only by the listed flips; the VIR
  self-test 4,860 lowering and 1,483 rejection cases, 0 problems.
- **CI:** nothing of this branch has run there.
- **Pins:** EDG `f6ef17b29e`, Silicon `6b540aa45e`, vlibc `3e4d20f`: unchanged.
- **The fork.** `~/Documents/compiler` is on `cerastes` (`f60b5cabed`), untouched. The series' worktree is
  `.claude/worktrees/m4.7-fork` (branch `cerastes-fntype`, tip `59c521cb6e`, 4.8 GB with its `build/`, kept for session 3).
  `.claude/worktrees/m4.7-edg` does not exist yet.
- **Machines.** *This workstation:* no container started, no process left. Removed: nine side worktrees, eleven refs under
  `refs/tmp/`, the baseline's and snapshots' outputs, the frozen binaries, the agents' scratch, four `/tmp` directories. Kept: this
  worktree's `build/` (session 3 builds there) and the fork's worktree. Other small `cerastes-*` and `tmp*` directories in `/tmp` are
  M4.6's, S11's or not attributable: left. *The box:* the container `m4.7-s2-check` (`--init`) removed, none kept; the bundle, logs and
  generated Viper deleted. Kept: the lane `~/cerastes-m4.7/base` (6.4 GB, at `c17d04a6`).

## 2. Owner steps

1. **Answer §8** (726, 727: two holes older than this row; neither blocks session 3, and no default is taken for either).
2. **Know two prices of 717's fix** (both told in the session): `static struct state st; init_state(&st);` with `init_state` only
   declared is an error now (declare `st` at file scope); and in a file that calls a function defined elsewhere, a `static` local
   whose address the file hands out is refused where it owns heap memory, or where one of those functions returns a pointer that could
   point into it: the test is by type, and reads integer types of one width as one (`size_t` beside a `long *` result, `unsigned char`
   beside `char *`). No other test of the suite (686 files looked at) is refused by it.
3. **Review** `internal/questions.md`, "M4.7 session 2" (723, 724, 728 to 732: settled with the advisor or by the audits).
4. **Start the next session:** `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7 && claude --agent
   orchestrator --model opus --effort xhigh`, first message `M4.7, session 3, from the fork lane's end
   (.claude/plans/m4-7-function-pointers.md)`.
5. **Nothing to push yet.** The fork's push is asked for in session 3, when the series is merged into its `cerastes`.

## 3. The next session's first steps (session 3: the fork lane's end, Part E; Part X is done)

- **Merge M first, if `main` holds M4.6's sessions 10 and 11** (`git log main`; session 10's close on the branch `m4.6`: `89b9a6e1`,
  `96442af1`, `c220ed2e`): `git merge main` here, never a rebase; the plan's §0 says who resolves each file; then the build, the
  baseline at the merged tip, this row's tests. If `main` does not hold them yet, go on without the merge: the plan wants one.
  *Known already* (a trial merge with `main` = `119d3d93`): S11 alone conflicts in this file, `internal/questions.md`,
  `internal/status.md`, `plan.md`, `scripts/test_lint_viper.py`, `src/viper/selftest.cpp` and `src/viper/selftest_cases75.inc`, a name both
  branches took: ours becomes the next free number (`main` has 75 and 76). S11 and this row both changed `src/vir/lower.cpp`: git merges
  it without a conflict, so the auditor reads the functions both changed. S11 changes emitted Viper: `internal/pending/s11/s1/`
  `va-list.txt`, `vb-list.txt`, `va-selftest.txt` and `vb-selftest.txt` (in `main`) say which files may differ.
- **While another orchestrator is live** (`pgrep -af 'agent orchestrator'`, its directory in `/proc/<pid>/cwd`), the plan's §0 "Beside
  M4.6's session 10" binds: at most 5 verifier runs and never more than 12 minus `pgrep -c java`, no watchdog, no local
  `check.sh`, nothing of ours on the box beside another session's full check (this session waited for S11's).
- **Read** record 0076, `internal/notes/m4.7.md` "Session 2" and "Session 1", the plan's §3 "The fork lane", §4 "Part E", §7 to §9.
- **The fork lane** (edg-fork): the two 64-bit suites on the box; cerastes's regeneration, rejections and walker goldens against the series
  in a new worktree `m4.7-edg`; Audit F (60 minutes; it also takes record 0076 item 8 (C)'s open point: two structures without a
  tag); the merge of `cerastes-fntype` into the fork's `cerastes`; the suites once more.
- **Part E** (edg-backend; Commit 3): the pin, the feature-macro guard; byte-identical regeneration. Then the owner pushes the fork.
- **The baseline and the snapshots:** `internal/pending/m4.7/s2/tools/` (`mkwt.sh` builds a frozen worktree of a revision,
  `baseline.sh`, `snap.sh`, `proofs.sh` with `analyze.py`, `land.sh`): change the session's directory in them first.
- **If time is left**, Part B is session 4's (contract types): it opens with P94 (d) on the series.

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

M4.6's are in `main`'s handoff §5 and `internal/notes/m8.md`, `m4.8.md`, `s15.md` (Merge M folds them in). This row's
(details and probes: `internal/notes/m4.7.md` "Session 2"):
- **Unsound in principle, older than this row:** a handed-out `static` local seen from two files (question 726); a leak not
  reported beside an `owning` parameter of a function without a body (question 727).
- **Stated limits of record 0076 item 8:** a recursion that closes only through another file is not detected; a function of another file
  that casts the pointer it returns to a type of another width is trusted; two `owning` `static` locals over two declared-only
  calls that each return an owned object get no answer in minutes.
- **Older, fail closed, home M4.8:** two objects made and destroyed by declared-only functions end in an internal error (exit 3);
  a function that gives an object away beside a file-scope variable it holds is refused; four kinds of owned outputs in one
  function get no answer in 300 s.
- **What S62 (c) does not carry** (Part N1 spikes it or refuses it): two instances in one contract with a loaded pointer among
  them, two places with `*n == *m`, a predicate loop beside `owns(*n)`, the call through a pointer inside the by-reference filter.
- **The fork series** compares a typedef's declarations, but not two typedefs of one name that C++ lookup merges: P94 (d), session 4.
- **The lint** refuses valid units that no test may have (else `check.sh` is red), first of all a `static` array of scalars beside a
  `static` structure (`internal/pending/m4.7/s2/probes/`, `internal/notes/m4.8.md`); it has two stated limits for function types; Part B
  must replace its `contract type` comment switch by reading the type's clauses.

## 6. Process notes

`internal/notes/process.md`, "From M4.7 session 2". The ones session 3 needs: [the snapshot tools let the next part's code go on
while the last one is audited, tested and proved]; [ask an audit of a new refusal for correct programs too]; [lint every new test's
regenerated Viper before the commit is cut]; [`test_run_tests.py` fails in a side worktree and touches the main one's `build/tools`].

## 7. Acceptance

Session 3's: the series merged into the fork's `cerastes` and its push asked for; Commit 3 (the pin); Merge M if it can be; the full
check once after the last code change; the cleanup on every machine; the status entry (60 lines at most) and this file (250 lines at
most).

## 8. Questions for the owner

1. **Question 726: two files can hold one `static` structure.** **Unsound in principle today, older than this row** (a wrong
   program can be reported as verified). Found by the advisor by reading on 2026-12-22, confirmed by Audit X's
   second round: both programs below verify, in both files, on the base and today
   (`internal/pending/m4.7/s2/probes/q726_*.c`).
   - *The facts.* A function may hand out the address of its `static` local, with the right to it:
     ```c
     struct s *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r)) { static struct s v; return &v; }
     ```
     Inside this file cerastes knows that two calls may return the same object. In another file `where` has no body, and there
     its contract reads as "a fresh object each time": `a = where(); b = where(); CERASTES_CHECK(a != b);` verifies there and
     is false. The other direction is open too: `void poke(struct s *p) requires(owns(*p)) { p->k = 1; where()->k = 2;
     CERASTES_CHECK(p->k == 1); }` verifies in this file, and the other file may call `poke(where())`. Part X closed the third
     way (a function of another file returns the address or a part of it). What
     is left of that way: the other file casts the pointer to a type of another width or kind before it returns it; cerastes
     refuses such a file, and trusts it when it is a file cerastes never sees.
   - *Options.* (a) Refuse it at the source: a function whose name other files can use may not hand out its `static` local
     under `owns`, `reads` or `live` (`static` functions may). Fail closed; by a text search about 18 existing files hand one
     out so, three examples of the pages among them: their `expect:` lines would change, each listed for you first. (b) State the limit on the
     "Verifying a program" page (the single-unit assumption). (c) M6's contract manifest: the contract says "the same
     object each time", and other files read it so.
   - *Recommendation:* (b) now, with (c) as the fix's home; (a) if you want no known hole meanwhile. No default is taken: (a)
     changes `expect:` lines, and (b) and (c) are not fail closed. No session waits for it.
2. **Question 727: a leak that is not reported.** **Unsound today, older than this row** (a program that leaks is reported as
   verified). Found while building Part X, run on the base:
   ```c
   int **make(CERASTES_OWNING int **p)                       // defined in another file
       CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
       CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r));
   void use(void) { int **q = NULL; int **p = make(q); }     // *p's block is dropped: "verified"
   ```
   - *The facts.* With `char **` in the place of the parameter's `int **` the leak is reported. When a function without a body has
     an `owning` parameter of the same type as what its result points to, cerastes drops the clause that hands over `*r`'s block:
     record 0055 calls that right because the function "still holds the block at its return and is reported", but a function
     without a body has no return. Program: `internal/pending/m4.7/s2/probes/q727_p2.c` with its control.
   - *Options.* (a) Keep the clause for a function without a body when its output is not covered: a small change in the
     lowering with an audit of its own; it changes the Viper of existing programs of the shape (not counted yet). (b) State it.
   - *Recommendation:* (a), in M4.8 or as a side session; it is not function pointers' work. Unanswered, it stays open in §5.
