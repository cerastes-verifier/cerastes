# Handoff after M4.6 session 1 (2026-12-16): Step 0 done, record 0075 filed, Commit R; next: M4.6 session 2 (Part A)

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**M4.6 Chars and strings** (`.claude/plans/m4-6-chars-and-strings.md`, approved 2026-12-15) builds the string atoms
`cerastes_string` and `cerastes_owns_string` over a range whose length the encoder supplies, string literals and
`const` arrays as read-only static storage, vlibc's `<string.h>` (six contracts with verified bodies), heap `char`
buffers, `main(argc, argv)` as the entry, three VeriFast ports and the tutorial chapter "Strings". **Session 1**
did Step 0 (the build, the baseline, probes P93, spikes S61, the Flips' lists, the lint survey), filed **record
0075** (`internal/decisions/0075-chars-and-strings.md`; from its filing it wins over the plan) and committed
**Commit R** (the homes of 23 files' messages and comments reworded: `const` objects to S15, string payloads and
compound literals from string literals to M8). Two S61 outcomes fell outside the plan's tables; you answered both
at once (596: `ARGV_LIVE` for the load of `argv[i]`; 597: a `cerastes_forall` under `!` in a read `pure` function's
`ensures`, built in Part V). The orchestrator's context was compacted 1 h 30 min into the session, so by the
stopping rule the session closed at its first split point: **Part A did not start; it opens session 2.** The row
now expects 9 sessions (the plan said 8, likely 9); a tenth is not foreseen yet.

## 1. State

- **Git.** Branch `m4.6` (worktree `.claude/worktrees/m4.6`) = local `main` (`b646f329`, the two planning commits)
  + session 1's three commits: `0b93ce06` (Step 0: record 0075, questions 596 and 597, the inputs for session 2),
  `d27523d1` (Commit R) and the close (this file). `origin/main` is
  `ba090a85`: **the planning commits and session 1 are not pushed** (§2).
- **CI.** Run 49650195510 on `ba090a85` (session 6's push) was still in progress at session 1's close
  (at 02:42 UTC: profiles, windows-wsl2 and ubuntu-26.04 green; macos-27 still running, 5 h 21 min in). The
  nightly runs time out at GitHub's 6 hours (question 176: yours).
- **Pins:** EDG `f6ef17b29e`, Silicon `6b540aa45e`, vlibc `1636715f`, unchanged; M4.6 has no fork work. **vlibc's
  `main` is `c0b172f` (= its `origin/main`; the owner, 2026-12-16):** the side session's `<string.h>` is on it, the six
  `vlibc_` bodies in `src/string.c`, `<vlibc/string.h>` with the plan's draft contracts, run tests; its report is
  `internal/pending/m4.6/s1/vlibc-side/m4.6-string-report.md`. The branch `m4.6-string` is gone. Part V rewrites the
  contracts to record 0075 item 14's text on vlibc's `main` and moves the pin.
- **The full check** at `d27523d1` (Commit R) on the box, 48 jobs, long tier, 00:23 to 02:41 UTC: exit 0, all
  green; 26,522 passed, 0 failed, 12 skipped; 9,385 headers; lint 10,738; self-test 4,441 + 1,162, 0 problems; each
  equal to M4.5f3 session 6's. The close commit after it changes documents only.
- **Machines.** The workstation: the worktree's build (`build/cmake`, `build/edg`, `build/tools`, `build/env.sh`,
  the bootstrap of session 1 at `b646f329`'s pins) stays for session 2; `build/m4.6/` holds only `build.lock`; no
  process, container, snapshot ref or audit worktree of session 1 is left. The box `clang4.cpp.al`: the lane
  `~/cerastes-e1e2/base` is at `d27523d1`, clean, with the check's log (`build/m46s1-check.log`) and its build
  tree (`build/`, 6.4 G, older than session 1, kept as earlier sessions kept it: the recipe bootstraps into it with
  `--build-only`); no container or process of session 1 is left.
- **What session 1 left:** record 0075 (filed: P93's and S61's facts, the owner's answers 596 and 597 in items 17
  and 14, item 1's exception F1, item 2's byte mapping and too-long refusal, the found deviations in "Not built");
  `internal/questions.md` ("M4.6 session 1": 596 and 597, and 598 to 604 for your review); `internal/notes/m4.6.md`
  ("Session 1": facts for Parts A to M); `internal/pending/m4.6/s1/` (Part A's briefings and test list, every
  report and state file of the session, S61's 72 fixtures and generators, P93's probe sources, the box's full-check
  briefing, the status entry's details).

## 2. Owner steps

1. **Merge and push:** on `main`, `git -C /home/mborland/Documents/cerastes/cerastes merge --ff-only m4.6`, then push
   `main` (the two planning commits and session 1: `src/` changes only in messages and comments).
2. **Start M4.6 session 2:** `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6 && claude --agent
   orchestrator --model opus --effort xhigh`, first message `M4.6, session 2, from Part A
   (.claude/plans/m4-6-chars-and-strings.md; internal/handoff.md §3)`.
3. **Nothing more for the vlibc side session:** its work is on vlibc's `main` (you, 2026-12-16). Its drafts
   predate record 0075 item 14's final text (`__vlibc_bytes_equal`'s two `ensures`, the second after Part V's lift;
   `__vlibc_byte_same(k, a, b, i, n)` with the contracts passing 0; `memcpy`, `memset`, `strcpy` declared with their
   names in parentheses): Part V's vlibc-owner makes those changes on vlibc's `main`.
4. **Review** the seven points session 1 settled without you (`internal/questions.md`, 598 to 604: F1's exception to
   question 261, the too-long initializer, `char s[3] = "abc"`, `str_fz` per field, the terminator row as a
   precondition, 597's position, `__vlibc_byte_same`'s lower bound) and its deviations (`internal/status.md`): two
   forms the plan's §1 did not list, refused and homed in M8 (an array compound literal initialized from a string
   literal; `__func__` read as a value); Commit R audited alone; S61's fixtures kept in `internal/pending/` until
   their parts.
5. **Later in the row, the push order** (the plan's §0): after Part V, vlibc's `main` (its final contracts) first,
   then cerastes with the new vlibc pin. The cerastes side of `<string.h>` on macOS is seen only in the CI run
   after that push.
6. Optional: the worktree `.claude/worktrees/m4.5f3` and the branch `m4.5f3` are no longer needed once `main` holds
   the planning commits. Two old snapshot refs in the main repository are not this row's (`refs/tmp/e2-s4-frz4`,
   `refs/tmp/f1-s1-freeze`). The box's home holds 60 bundles of earlier sessions (S8 to M4.5e2, 872 MB,
   2026-11-07 to 12-03: `~/cerastes-d2b2*.bundle`, `~/cerastes-e1e2.*.bundle`, `~/cerastes-s8.bundle`); session 1
   did not make them and left them: delete them, or tell a session to.

## 3. The next session's first steps

- **CI first:** `gh run list --branch main`: run 49650195510 and the run of your push. A red job on a `.cpp` test
  that names `cerastes::seq` is the class block's (`include/cerastes.h`, edg-backend) before the baseline is cut.
- **Read:** the plan's §1, §3 (Part A), §7, §8, §9; record 0075 (it wins over the plan's §2); this file;
  `internal/notes/m4.6.md` "Session 1"; from `internal/pending/m4.6/s1/`: `briefings/common.md`, Part A's three
  briefings (`edg-backend-3.md`, `il-analyst-a.md`, `test-mutator-2.md`), `part-a-tests.md`, and only as the
  briefings cite them: `edg-backend-report-3.md` (P93; F1), `test-mutator-report-1.md` and `-2.md` (the Flips' lists
  and the decisions U1 to U5), `lint-owner-report-1.md` (Part B's lint).
- **Paths in the saved briefings:** they name session 1's scratch, `build/m4.6/s1/`, which is deleted. Read every
  input path `build/m4.6/s1/X` as `internal/pending/m4.6/s1/X` (`briefings/`, the reports, the state files,
  `p93/f/min/`, `s61/`; `test-mutator/part-a-tests.md` is `part-a-tests.md`), and write every output under
  `build/m4.6/s2/`; the proofs compare against session 2's own baseline (`base/rej-out`), not `commit-r/`.
- **Then:** the baseline at the branch tip (`regen_vpr.py`, the VIR self-test, `rejections.py`, `rejtexts.py`) into
  `build/m4.6/s2/base`; Part A as the plan's §3 and the three briefings say (renumber their report paths to
  `build/m4.6/s2/`; their content stands: item 2 at `encode.cpp`'s string-initializer sites, `--diag_error=1828` in
  C mode, F1's exception in `encode.cpp` and `check.cpp` alike after the il-analyst confirms its premise, the 54
  files); its proofs; **Audit A** (60 minutes; it now also reads the F1 relaxation, which amends record 0061's
  table); **Commit 1** (a split point). Then Part B only if the session has not compacted and is under 10 hours.
- S61's fixtures (a), (b) and (d) enter `tests/viper-smoke/memory/s61_*.vpr` with Part B or C (the part that builds
  each form); (c) with Part V after the lift; (e) with Part M.

## 4. Rules for every session

- **The rules live in three places:** `CLAUDE.md` (invariants, commands, conventions), `plan.md`'s "Session protocol"
  (planning, running and cleanup rules; the consumer rule in M4), `.claude/agents/orchestrator.md` (the execution
  session's standing rules: reading, questions, audits, commits, stopping, cleanup, document budgets).
- **The owner's 15-minute rule (2026-12-09):** "In the future if it's more than 15 minutes waiting on me for an answer
  just proceed with the recommended one and log it": a question that waits on the owner more than 15 minutes gets its
  recommended (fail-closed) answer, built and logged in `internal/questions.md` and the status entry for review; a
  stop
  with no fail-closed option still waits.
- **Machine limits (owner, 2026-12-06, after the workstation was OOM-killed):** at most **12 concurrent verifier
  runs across all agents together** (a `cerastes verify`, a Silicon JVM, a `run_tests.py` or `viper_mutate.py` worker
  each count); batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`, never a bare `&` loop; the orchestrator
  gives each agent its share in every briefing and watches `pgrep -c java`. **One `run_tests.py` runner at a time.** A
  mutation lane keeps its Viper in a private `--vpr-dir`. **`scripts/lint_viper.py`'s token check starts up to
  `$CERASTES_JOBS` JVMs: run every lint with `CERASTES_JOBS=1`** (corrected in session 1). **No-Silicon probes go
  through the regeneration hook** (`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py`):
  `CERASTES_JAVA=/bin/false` is ignored by the driver. If the desktop dies, resume with `--resume`.
- **Pre-approved** (owner): a session may retire or re-expect exactly the rejection pins its plan lists (its "Flips"),
  and no others; a pin whose construct stays rejected keeps its `expect:` line. A new test's `expect:` line may be
  corrected after its first run, each listed in the status entry (question 160).
- **The ensemble:** the orchestrator (Opus at `xhigh`), the soundness-auditor (Fable at `xhigh`, a fresh instance per
  round), Sonnet agents with disjoint files (edg-backend: `src/backend`, `src/driver`, build, `internal/encoding.md`,
  `internal/il-inventory.md`; il-analyst: `src/vir`, `src/viper`, one holder of `lower.cpp` at a time; test-mutator:
  `tests/`, the doc examples, the harness, `scripts/viper_mutate.py`; the lint-owner, a test-mutator instance: the
  lint; M4.6's vlibc-owner from Part V). Only the orchestrator calls the advisor. Agents write reports to
  `build/<session>/<role>-report-<n>.md` too. Replace an agent at about 350k tokens of context, from its state file
  (M4.6 session 1: two agents reached 301k and one 519k within Step 0).
- **Questions:** the advisor first; a question that blocks a commit or a part goes to the owner the moment it blocks
  (a push notification, then the dialog); the 15-minute rule above; the rest at the close, each in full: whether it
  is fail closed or unsound first, the facts, every option with its consequence, a recommended default.
- **Tests:** on this workstation or the box, whichever is faster; the plan lists every run; `check.sh` once, after the
  last code change; the box has no job cap from 21:00 to 05:00 UTC (24 jobs outside it); the recipe:
  `internal/pending/m4.6/s1/briefings/full-check.md` (a bundle into the lane `~/cerastes-e1e2/base`, `docker run -d
  --init`, `scripts/bootstrap.sh --build-only`, then `CERASTES_LONG=1 scripts/check.sh`); before it, the session's new
  VIR self-test `lc` cases through `run_tests.py --expect-passed <n>`; clean up wherever it ran.
- **The EDG fork:** edited only in a worktree of `~/Documents/compiler` (the clone's own checkout is the owner's); a
  build against it with `CERASTES_EDG_SRC` only in a cerastes worktree of its own (it rewrites `build/env.sh`); the
  EDG
  suites on the box by `internal/notes/side-sessions.md` lines 59 to 125, never beside a box full check; never
  rebase or
  force-push; the upstream merge is M5b's (question 579; `internal/notes/m5.md`); the owner pushes.
- **vlibc:** edited only in its working clone `/home/mborland/Documents/cerastes/vlibc` (the submodule's `local`
  remote), by one owner at a time: from Part V on the plan's vlibc-owner (the side session's work is on `main`,
  `c0b172f`); before Part V, read only, with `git -C <clone> show main:<path>`; a build against an
  unpinned vlibc with `CERASTES_VLIBC_SRC` only in a cerastes worktree of its own; commits local and without
  attribution; the owner pushes vlibc before a cerastes commit that pins it (`scripts/vlibc_tree.py check`).
- **Audits and commits by snapshot** (`internal/notes/process.md`): each item's snapshot cut through a temporary
  index,
  its audit on an audit worktree (`git worktree add --detach`, `third_party/*` and `build/edg`, `build/tools`
  symlinked
  to the main worktree's, the frozen binaries and a `build/env.sh` pointing at them). A lint audit's oracle is the
  base
  lint. Audits first, the mutation lane after.
- **Proofs of a reworded refusal:** `rejections.py --base` sees tag and line only; compare the raw outputs of every
  rejection run (`internal/pending/m4.5f5/s4/tools/rejtexts.py`; `internal/notes/process.md`).
- **Worktrees and builds:** each execution session works in its row's worktree, serializes builds with `flock
  build/<row>/build.lock cmake --build build/cmake`, and freezes binaries per proof.
- **Containers** are started with `docker run --init`, named for what they are, and removed at the close unless this
  file names them for the next session.
- **Commits:** local, without asking; no Claude attribution trailer or session line (`CLAUDE.md`); the owner pushes;
  a retired test is deleted in the working tree and its deletion staged only in the commit that lands its feature; a
  new `.inc` under `src/` keeps its `git add -N`.
- **The close:** the cleanup on every machine and the document budgets (`.claude/agents/orchestrator.md`, "Closing the
  session"); this file rewritten within 250 lines.

## 5. Known gaps carried

`internal/notes/m8.md` (its last two blocks: "Added at M4.5f3's close", "Added by the planning of M4.6"),
`internal/notes/s14.md`, `internal/notes/s15.md`, `internal/notes/m4.8.md`, `internal/notes/s12.md`,
`internal/notes/s13.md`, `internal/notes/s9.md`, `internal/notes/m5.md`, `internal/notes/m4.5f3.md`. M4.6's own
"Not built" list with its homes is record 0075's (two forms added in session 1: an array compound literal from a
string literal and `__func__` read as a value, both M8). The plan did not list lint work for Part H (session 5): the
lint-owner's report 1 says it is needed (`internal/notes/m4.6.md`).

## 6. Process notes

`internal/notes/process.md`. From M4.6 session 1: [a compaction 1 h 30 min in cost the session its Part A: the
orchestrator's context filled with agent hand-backs and its own start-up reading (about 105 KB); a session can keep
more by sending agents' long reports to files and reading only their verdict lines]; [an S61 outcome that needs a
form the encoder refuses today is outside its table even when it verifies: probe the encoder before calling it in
(the Q2 probe took two minutes and turned "unclear" into a fact)].

## 7. Acceptance

Each session's acceptance is in its plan; the results of finished sessions are in `internal/status.md`. Session 1's
acceptance moved Commit 1 to session 2.

## 8. Questions for the owner

None open. (596 and 597 were answered in session 1; 598 to 604 were settled by its orchestrator and 585 to 595 by
the planner, logged for your review; 580 to 584 were answered in the planning.)
