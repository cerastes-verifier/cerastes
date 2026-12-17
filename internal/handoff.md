# Handoff after M4.6 session 4 (2026-12-17): Commit 4 (V2), question 628's refusal and a CI lint fix; the `strcmp` spike a no-go; next: M4.6 session 5 (Part C)

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**M4.6 Chars and strings** (`.claude/plans/m4-6-chars-and-strings.md`, approved 2026-12-15; record 0075 wins over the
plan) builds the string atoms, string literals and `const` arrays as read-only storage, vlibc's `<string.h>`, heap
`char` buffers, `main(argc, argv)`, three VeriFast ports and the tutorial chapter "Strings". **Session 4** committed:
- **The CI lint fix** (`45fb0b58`, question 631, your approval): GitHub's macOS runner now installs shellcheck 0.12.0,
  whose new warning SC2337 failed `check.sh`'s lint stage on CI run 50053083070 before any test ran; eight lines of
  `scripts/bootstrap.sh` and `scripts/format.sh` now pass both 0.11.0 and 0.12.0.
- **Commit 4** (`d6e205af`): Part V's V2 (record 0075 item 15): vlibc's own sources are verified against their header's
  contracts; a byte-range body's `void *` parameters are searched in unevaluated positions by positive identification of
  the type's kind (five positions are listed limits, `internal/notes/m8.md`).
- **Question 628's refusal** (`ef290f69`, your answers 628 and 630): a file of the program's own that the front end read
  as a system file (`#include <../x.h>` through a system directory, `/usr/local/include`, `-I` of a system directory,
  `#pragma GCC system_header`, a file such a file includes) is refused (`program_file_read_as_system`, decision 0011
  item 4) before anything is encoded. Not shown unsound before; now closed.
- **Question 617's spike: a no-go.** `strcmp` over arrays stays slow (record 0075 item 14, home M8).
**4 of 10 sessions used** (question 627: ten accepted; the plan's schedule, shifted by one, ends at session 8).

## 1. State

- **Git.** Branch `m4.6` (worktree `.claude/worktrees/m4.6`) = `main` (`879d402d`, pushed) + session 4's commits + the
  close. Nothing of session 4 is pushed.
- **CI.** Run 50053083070 (your push of `879d402d`): `check (macos-27)` died at the lint stage (SC2337), so **none of
  session 3's tests has run on macOS yet** (vlibc's `<string.h>`, the macro channel over the SDK, Commit CI's files);
  its Linux job: 17,727 passed, 2 failed (`forall_not_memcmp_like_no_stop.c`, Commit Q's, in both modes: Silicon past
  300 s on the runner; 19 s here): moved to `tests/long/memory` (`152babff`), as session 3 did for
  `str_call_range_owns.c`; Windows green. vlibc's run 49884991589 (your re-run): all four jobs green, macOS included.
- **Pins:** EDG `f6ef17b29e`, Silicon `6b540aa45e`, vlibc `3e4d20f`: unchanged.
- **The full check** at `152babff`: green, on the box with `CERASTES_LONG=1` (17:29Z to 20:07Z). 28,044 tests passed,
  0 failed, 12 skipped (eleven macOS-only tests and the directory of VeriFast's unported originals); native runs clang 5,427, GCC 5,427;
  Viper lint 11,350 files clean; VIR self-test 4,487 passed; headers 9,990; walker oracle 0 failed; docs built. The
  log: `~/cerastes-e1e2/base/build/m46s4-check.log` on the box.
- **Machines.** This workstation: nothing of the session running, zombies 0, disk 277 GB used and 157 GB free (as at the
  start); `build/m4.6/s4` removed; `build/m4.6/s3` (19 GB) waits for `cleanup-s3.sh` (§2). The box: container
  `m4.6-s4-check`, the bundle and `refs/tmp/m4.6-s4` removed, zombies 0, disk 484 GB used and 346 GB free; the lane
  `~/cerastes-e1e2/base` kept, detached at `152babff`, with the check's log. Kept and not this session's:
  `refs/tmp/e2-s4-frz4`, `refs/tmp/f1-s1-freeze` here; the box's other containers.
- **What session 4 left:** records 0075 (item 14: the spike's no-go; item 15 "As built") and 0011 (item 4: the
  sub-item "No program file read as a system file") amended; `internal/questions.md` 627 to 632;
  `internal/notes/m4.6.md` "Session 4"; `internal/notes/m8.md` and `internal/notes/m4.8.md` blocks;
  `internal/pending/m4.6/s4/` (the 628 design, every audit report, the spike's and the mutation round's reports).

## 2. Owner steps

1. **The main checkout has your uncommitted edit** of `internal/handoff.md` (the two "a" answers, which session 4 found
   and logged as questions 627 and 628). It makes the merge below refuse. Put it aside:
   `git -C /home/mborland/Documents/cerastes/cerastes checkout -- internal/handoff.md`.
2. **Merge and push:** on `main`, `git -C /home/mborland/Documents/cerastes/cerastes merge --ff-only m4.6`, then push
   `main`.
3. **Review** questions 627 to 632 (`internal/questions.md`, "M4.6 session 4"): 627, 628, 630, 631 and 632 are your answers
   or approvals; 629 (what the refusal does with `/usr/local/include`) was settled by the orchestrator, fail closed, and
   has a follow-up in §8.
4. **Delete session 3's scratch** if you have not: `bash
   /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/cleanup-s3.sh` (19 GB; it deletes only
   `build/m4.6/s3/`, one stray state file and itself).
5. **Answer §8** (or let each default stand).
6. **Start M4.6 session 5:** `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6 && claude --agent
   orchestrator --model opus --effort xhigh`, first message `M4.6, session 5, Part C
   (.claude/plans/m4-6-chars-and-strings.md §5; internal/handoff.md §3)`.

## 3. The next session's first steps

- **CI first:** the run of your push (`gh run list --branch main`). macOS runs session 3's and session 4's tests for the
  first time, and `scripts/bootstrap.sh`'s rewritten macOS-only lines 125 and 511 (question 631) run there first. Watch: vlibc's `<string.h>` through the driver (P93 (b)'s parenthesized names); the macro channel over
  the SDK's headers (an existing test refused there by `program_macro_in_system_file` is a finding);
  `tests/vlibc/string_src.c` (43 s alone here, predicted 288 s on macOS against a 300 s limit: if it times out, move it
  to `tests/long/vlibc` with a `timeout:` header); question 628's refusal over the SDK's paths (an existing test refused
  there by `program_file_read_as_system` is a finding: the SDK's headers are system files by path, so none should be);
  Commit CI's three files. A red job there is fixed first. The next nightly runs the moved
  `forall_not_memcmp_like_no_stop.c` with 900 s: a must-fail twin that needs a counterexample can stall the prover on
  the runner (session 3 replaced its sibling `forall_not_loop_allsame_no_stop.c` for that); if it times out there too,
  give it a faster seeded fault.
- **Read:** the plan's §5 (Part C: session 4's text is session 5's now), record 0075 items 8 to 11 and 18 (literals,
  `const` arrays, their lint rules) and S61 (b)'s fixtures, `internal/notes/m4.6.md` "Session 4", this file.
- **The baseline** at the branch tip into `build/m4.6/s5/base` (bootstrap first if the EDG configuration changed: it
  did not in session 4).
- **Part C** (Commits 5 and 6) as the plan's §5 says. A test with `strcmp` over local arrays goes to `tests/long/` at
  once (the spike's no-go); call `strcmp` from a function that takes string parameters.
- S61's fixtures (b) and (d) enter with Parts C and H, (e) with Part M.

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
  mutation lane keeps its Viper in a private `--vpr-dir`. **`scripts/lint_viper.py`'s token check starts up to
  `$CERASTES_JOBS` JVMs: run every lint with `CERASTES_JOBS=1`** (corrected in session 1). **No-Silicon probes go
  through the regeneration hook** (`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py`):
  `CERASTES_JAVA=/bin/false` is ignored by the driver. If the desktop dies, resume with `--resume`. **The owner's
  rule (2026-12-16, after the second OOM crash, which orphaned z3 provers caused): "if you kill a run make sure that
  you cleanup everything"**: after any stopped or timed-out run, check `ps` for its z3/java and kill the process group;
  run direct Silicon under `setsid` or GNU `timeout`; budget by memory too (a `strcmp`-heavy Silicon run takes 4 to 5
  GB; about five at once on 29 GB). The harness now kills each tool's session and descendants itself (Commit 3).
  The watchdog kept in `internal/pending/m4.6/s3/` (`watchdog.sh`) kills orphaned provers: start one per session (session
  4 did), stop it at the close.
- **Pre-approved** (owner): a session may retire or re-expect exactly the rejection pins its plan lists (its "Flips"),
  and no others; a pin whose construct stays rejected keeps its `expect:` line. A new test's `expect:` line may be
  corrected after its first run, each listed in the status entry (question 160).
- **The ensemble:** the orchestrator (Opus at `xhigh`), the soundness-auditor (Fable at `xhigh`, a fresh instance per
  round), Sonnet agents with disjoint files (edg-backend: `src/backend`, `src/driver`, build, `internal/encoding.md`,
  `internal/il-inventory.md`; il-analyst: `src/vir`, `src/viper`, one holder of `lower.cpp` at a time; test-mutator:
  `tests/`, the doc examples, the harness, `scripts/viper_mutate.py`; the lint-owner, a test-mutator instance: the
  lint; M4.6's vlibc-owner from Part V). Only the orchestrator calls the advisor. Agents write reports to
  `build/<session>/<role>-report-<n>.md` too. Replace an agent at about 350k tokens of context, from its state file;
  **brief a fresh instance per phase of a large part** (M4.6 session 2: Part B's design agents reached 280k to 430k on
  design alone; the build and proof went to fresh instances). Auditors write their report to a scratch file and hand
  back only the verdict and the blocking list.
- **Questions:** the advisor first; a question that blocks a commit or a part goes to the owner the moment it blocks
  (a push notification, then the dialog); the 15-minute rule above; the rest at the close, each in full: whether it is
  fail closed or unsound first, the facts, every option with its consequence, a recommended default.
- **Tests:** on this workstation or the box, whichever is faster; the plan lists every run; `check.sh` once, after the
  last code change; the box has no job cap from 21:00 to 05:00 UTC (24 jobs outside it); the recipe:
  `internal/pending/m4.6/s1/briefings/full-check.md` (a bundle into the lane `~/cerastes-e1e2/base`, `docker run -d
  --init`, `scripts/bootstrap.sh --build-only`, then `CERASTES_LONG=1 scripts/check.sh`); before it, the session's new
  VIR self-test `lc` cases through `run_tests.py --expect-passed <n>`; clean up wherever it ran.
- **The EDG fork:** edited only in a worktree of `~/Documents/compiler` (the clone's own checkout is the owner's); a
  build against it with `CERASTES_EDG_SRC` only in a cerastes worktree of its own (it rewrites `build/env.sh`); the
  EDG suites on the box by `internal/notes/side-sessions.md` lines 59 to 125, never beside a box full check; never
  rebase or force-push; the upstream merge is M5b's (question 579; `internal/notes/m5.md`); the owner pushes.
- **vlibc:** edited only in its working clone `/home/mborland/Documents/cerastes/vlibc` (the submodule's `local`
  remote), by one owner at a time: from Part V on the plan's vlibc-owner (the side session's work is on `main`,
  `c0b172f`); a build against an unpinned vlibc with `CERASTES_VLIBC_SRC` only in a cerastes worktree of its own
  (`.claude/worktrees/m4.6-vlibc`); commits local and without attribution; the owner pushes vlibc before a cerastes
  commit that pins it (`scripts/vlibc_tree.py check`).
- **Audits and commits by snapshot** (`internal/notes/process.md`): each item's snapshot cut through a temporary
  index, its audit on an audit worktree (`git worktree add --detach`, `third_party/*` and `build/edg`, `build/tools`
  symlinked to the main worktree's, the frozen binaries and a `build/env.sh` pointing at them). A lint audit's oracle
  is the base lint. Audits first, the mutation lane after.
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

`internal/notes/m8.md` (its last three blocks), `internal/notes/s14.md`, `internal/notes/s15.md`, `internal/notes/m4.8.md`,
`internal/notes/s12.md`, `internal/notes/s13.md`, `internal/notes/s9.md`, `internal/notes/m5.md`,
`internal/notes/m4.5f3.md`. M4.6's own "Not built" list with its homes is record 0075's. `internal/notes/m4.6.md`
"Session 2" to "Session 4" hold what later parts must know. From session 3: the lint's listed limits (record 0075
item 14's 597 block); the macro channel's classifier lacks self-test cases for its stray-quote and splice branches
(re-read M3 S2); Audit V2's notes N2 (a false `memcmp`/`strcmp` claim not refuted within 300 to 500 s: fail closed) and
N8 (vlibc builds `src/string.c` without `-fno-builtin`: a vlibc note); `walker_oracle.py:1921` can orphan a front-end
child on a timeout. From session 4 (all fail closed): question 628's refusal reports a file reached past a linemarker
pair inside a program header with no position (re-read SYS2 S2), and in some linemarker shapes at the presumed
line, not the physical one (re-read SYS3 S2: a `#line` between a pair and a route include; an include on the line right
after a closing linemarker, shown in the file the marker names); under the self-test option `vlibc_source_fixture`
everything below `tests/vlibc/negative` is exempt from it by path (SYS2 N2: a test option only); `/usr/local/include`
was read in the code, never probed (no write access); V2's five unevaluated positions (`internal/notes/m8.md`); V2's
unkilled mutation groups (`internal/notes/m4.8.md`).

## 6. Process notes

`internal/notes/process.md`. From M4.6 session 3: [a crash of the orchestrator kills every subagent; the state log, the
agents' state files and the snapshot refs were enough to restart within 30 minutes: keep writing them]; [the cause was
memory: three z3 provers orphaned by `viper_mutate.py`'s timeouts (it killed only the JVM) grew to 15.5 GB beside four
live Silicon runs; the run-count cap does not see orphans]; [an audit re-read of a lint finds the next neighbour each
round (QL, QL2, QL3, QL4): bound each re-read's blocking criterion in its brief (a regression against the base lint, or
a shape on the new rule's own rows) or it does not converge]; [when the owner orders a fix ahead of parts already built,
assemble each commit's tree in a worktree of its own from the audited snapshots (`audit-cm`, `audit-c3`) and prove it
there: Commits M and 3 were cut that way]; [a subagent's claim about a tree's contents can be a misreading of a diff:
check it before acting]. From M4.6 session 4: [an item the owner approved was designed and built in a worktree of
its own (`sys-wt`, from the snapshot of the uncommitted tree) while the previous part's tests ran, then ported by a
patch checked with `git apply --check` on the target: it saved about two hours]; [a cut script's content guard must
match the new item's own tokens only: a field name the previous part also documents (`from_system_include_dir` in
`il-inventory.md`) stopped Commit 4's cut once]; [a should-fix that turns an unknown shape into an internal error needs
a reachability probe: Audit SYS's "a second top-level record cannot happen" was reachable by a linemarker pair, found by
the next re-read]; [`viper_mutate.py --rows expected` merges a body's postcondition mutants into a twin's designed error
at the return line: kill them through `--rows all` in a twin whose error is at the invariant]; [after a compaction the
owner chose to finish the parked item rather than close at the split point (question 630): ask, do not assume].

## 7. Acceptance

Each session's acceptance is in its plan; the results of finished sessions are in `internal/status.md`. The plan's
session numbers move one later (question 627): Part C (Commits 5 and 6) is session 5's.

## 8. Questions for the owner

1. **Headers in `/usr/local/include` are refused now. Should the driver give that directory to the front end as an
   ordinary directory?** Not a soundness matter: fail closed either way.
   - *The facts* (question 629; `internal/pending/m4.6/s4/part-sys-encoder.md` §7). Decision 0011 item 4 calls
     `/usr/local/include` a user directory, so its headers are verified as the program's own, but the driver passes it
     to the front end as a system include directory, which reads them with the system relaxations. Question 628's
     refusal therefore refuses every program that includes a header installed there (a library from `make install` on
     Linux, a Homebrew prefix on an Intel Mac). `-I` of a directory that is also a system directory is refused the same
     way; that one is the user's to change.
   - *Options.* (a) **Default:** session 5 makes the driver pass `/usr/local/include` as an ordinary directory, so the
     front end and the path rule agree and such a header is verified as the program's (a change to every run's command
     line: a corpus regeneration that shows every program's Viper unchanged, a test pair, a short audit; about an hour,
     before Part C). (b) Leave it refused until a user needs it (M8).
   - *Recommendation:* (a): the refusal is a hole a user meets, and the change is small. *If you say nothing:* (b),
     since (a) widens what is verified and is not built on silence.
2. **A linemarker on the last line of a quoted program header is accepted, where decision 0011 item 4 says a verified
   file may not hold one.** **Not shown unsound, but fail-open against the record**, on pushed `main` before this
   session (re-read SYS3's note N2, `internal/pending/m4.6/s4/auditor-sys3-report.md`).
   - *The facts.* A quoted header of the program whose last line is a linemarker (a `# <line> "<file>" <flags>` line) is not refused by
     `line_directive_in_verify`; the program reaches Silicon (the auditor's probe `q16b.c`, on Commit 4's binary and
     on both of question 628's). No line follows the marker, and the flag it sets does not reach the includer: the
     includer's excess initializer right after the include is still the front end's error #1162 (`q16.c`). The cause,
     inferred: the check walks the front end's lookup entries, and the header's entry is reused when the includer
     resumes, so the marker's record is never visited. Decision 0011 item 4 now lists it.
   - *Options.* (a) **Default:** session 5 makes `line_directive_in_verify` walk the source-file records, so such a
     directive is refused wherever it stands (a small change in `src/backend`, a must-fail test, a scoped audit; about
     an hour, before Part C). (b) Record it as let through: nothing is read under such a marker.
   - *Recommendation:* (a): the record says such a directive is refused, and the fix is small.
