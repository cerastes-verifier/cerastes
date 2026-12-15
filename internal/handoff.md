# Handoff after the planning of M4.6 (2026-12-15): the plan approved (eight sessions, likely nine); next: M4.6 session 1

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**M4.6 Chars and strings is planned:** `.claude/plans/m4-6-chars-and-strings.md` (approved 2026-12-15). It builds the
string atoms `cerastes_string` and `cerastes_owns_string` over a range whose length the encoder supplies, string
literals and `const` arrays as read-only static storage, vlibc's `<string.h>` (six contracts with verified bodies),
heap `char` buffers, `main(argc, argv)` as the entry, the ports `strlen.c`, `memcpy.c`, `memcmp.c` and the tutorial
chapter "Strings". Your answers 580 to 584 set its scope; the rest of question 78 is the new row **S15 `const`
objects**. The vlibc repository's half is sliced out as a side session that can run now, beside the main sessions:
`.claude/plans/m4-6-vlibc-string.md`. The planning changed documents only (`internal/status.md`, "The planning of
M4.6").

## 1. State

- **Git.** Branch `m4.5f3` (worktree `.claude/worktrees/m4.5f3`) = `main` = `origin/main` (`ba090a85`, session 6's
  close, which you merged and pushed) + the planning commit. **The planning commit is not on `main` and not pushed**
  (§2). The branch `m4.6` and its worktree do not exist yet (§2).
- **CI.** Run 49650195510 on `ba090a85` (your push of session 6: the first run of the class `cerastes::seq<T>` on
  Apple clang and the older gcc and clang profiles, and of `a79d01a1`) was still in progress when the planning
  closed. The nightly runs time out at GitHub's 6 hours (question 176: yours).
- **EDG** pins `f6ef17b29e` (an ancestor of the fork's pushed `cerastes`, `f60b5cabed`; the upstream merge stays
  M5b's, `internal/notes/m5.md`). M4.6 has no fork work. **vlibc** pins `1636715f` (= its `origin/main`); M4.6's
  Part V moves it.
- **Machines.** The planning ran on the workstation only, read-only but for the documents: no build, no test run,
  no ssh, no container, no process left. The box `clang4.cpp.al` is as session 6 left it (the lane
  `~/cerastes-e1e2/base` at `59ec3976`).
- **What the planning left in the repository:** the plan and the vlibc side session's brief; `plan.md` (M4.6's row
  at 8 (9), the row S15, the finished sessions' rows moved to `internal/notes/done.md`: 40.7 KB);
  `internal/notes/m4.6.md` (rewritten: the facts behind the plan), `s15.md` (new), `m8.md` ("Added by the planning
  of M4.6"), `s14.md`, `README.md`; `internal/questions.md` ("The planning of M4.6": 580 to 595); the status entry.

## 2. Owner steps

1. **Merge the planning and push:** `git -C /home/mborland/Documents/cerastes/cerastes merge --ff-only m4.5f3` on
   `main`, then push `main` (documents only: the Docs job and a PR-tier CI run).
2. **Start M4.6 session 1:** `git -C /home/mborland/Documents/cerastes/cerastes worktree add .claude/worktrees/m4.6
   -b m4.6 main`, then `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6 && claude --agent
   orchestrator --model opus --effort xhigh`, first message `M4.6, session 1, from Step 0
   (.claude/plans/m4-6-chars-and-strings.md)`.
3. **Any time from now, beside the main sessions: the vlibc side session.** `cd
   /home/mborland/Documents/cerastes/vlibc && claude` (an implementer model is enough), first message `Do the work
   of ../cerastes/.claude/plans/m4-6-vlibc-string.md` (that path exists once step 1 is done). It works on the
   clone's branch `m4.6-string`, builds and tests natively, and writes `build/m4.6-string-report.md` there. To see
   macOS early, push that branch as a pull request to vlibc (its CI runs gcc and clang on macOS). It must be
   handed over before M4.6 session 3 (Part V takes the branch); if it never runs, Part V does its work. It is not
   the older `<stdlib.h>` shim session (`internal/notes/side-sessions.md`).
4. **Review** the points the planner settled without you (`internal/questions.md`, "The planning of M4.6", 585 to
   595). The ones that carry the most: 590 (vlibc's bodies are verified by cerastes's own check, not by vlibc's
   CI: a departure from record 0048; its first text claimed a push order that does not exist, corrected there),
   588 (`restrict` accepted on a trusted library declaration whose `restrict` parameters all have atoms), 587 (a
   `void *` byte range is plain `char` only).
5. **Later in the row, the push order** (the plan's §0): after session 3, vlibc's `main` first, then cerastes with
   the new vlibc pin. The cerastes side of `<string.h>` on macOS is seen only in the CI run after that push.
6. Optional, when M4.6's worktree exists: the worktree `.claude/worktrees/m4.5f3` and the branch `m4.5f3` are no
   longer needed once `main` holds the planning commit. Two old snapshot refs in the main repository are not this
   row's (`refs/tmp/e2-s4-frz4`, `refs/tmp/f1-s1-freeze`).

## 3. The next session's first steps

- **CI first:** `gh run list --branch main`: run 49650195510 (session 6) and the run of the planning's push. A red
  Apple clang or GCC job on a `.cpp` test that names `cerastes::seq` is the class block's, a fix in
  `include/cerastes.h` (the header's owner, edg-backend) before Step 0's baseline is cut.
- **Then the plan's §0 and §3:** the start-up reading (measured: about 111 KB with this file), Step 0 (the
  submodules, the bootstrap, the baseline, probes P93, spikes S61), record 0075 filed from the plan's §2 (advisor
  first), Commit R, Part A. If the vlibc clone has a branch `m4.6-string` and `build/m4.6-string-report.md`, Step
  0 reads them (the plan's §3); no agent of the session writes in the clone before Part V.

## 4. Rules for every session

- **The rules live in three places:** `CLAUDE.md` (invariants, commands, conventions), `plan.md`'s "Session protocol"
  (planning, running and cleanup rules; the consumer rule in M4), `.claude/agents/orchestrator.md` (the execution
  session's standing rules: reading, questions, audits, commits, stopping, cleanup, document budgets).
- **The owner's 15-minute rule (2026-12-09):** "In the future if it's more than 15 minutes waiting on me for an answer
  just proceed with the recommended one and log it": a question that waits on the owner more than 15 minutes gets its
  recommended (fail-closed) answer, built and logged in `internal/questions.md` and the status entry for review; a stop
  with no fail-closed option still waits.
- **Machine limits (owner, 2026-12-06, after the workstation was OOM-killed):** at most **12 concurrent verifier
  runs across all agents together** (a `cerastes verify`, a Silicon JVM, a `run_tests.py` or `viper_mutate.py` worker
  each count); batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`, never a bare `&` loop; the orchestrator
  gives each agent its share in every briefing and watches `pgrep -c java`. **One `run_tests.py` runner at a time.** A
  mutation lane keeps its Viper in a private `--vpr-dir`. `scripts/lint_viper.py` starts ONE JVM (its token check):
  it may run beside a few verifier runs. **No-Silicon probes go through the regeneration hook**
  (`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py`): `CERASTES_JAVA=/bin/false` is ignored by
  the driver. If the desktop dies, resume with `--resume`.
- **Pre-approved** (owner): a session may retire or re-expect exactly the rejection pins its plan lists (its "Flips"),
  and no others; a pin whose construct stays rejected keeps its `expect:` line. A new test's `expect:` line may be
  corrected after its first run, each listed in the status entry (question 160).
- **The ensemble:** the orchestrator (Opus at `xhigh`), the soundness-auditor (Fable at `xhigh`, a fresh instance per
  round; M4.5f3's rounds all on Fable), Sonnet agents with disjoint files (edg-backend: `src/backend`,
  `src/driver`, build, `internal/encoding.md`, `internal/il-inventory.md`; il-analyst: `src/vir`, `src/viper`, one
  holder of `lower.cpp` at a time; test-mutator: `tests/`, the doc examples, the harness, `scripts/viper_mutate.py`; the
  lint-owner, a test-mutator instance: the lint). A row with fork work adds an edg-fork agent (an edg-backend instance);
  M4.6 adds a vlibc-owner (a test-mutator instance: its plan's §7). Only the orchestrator calls the advisor. Agents
  write reports to `build/<session>/<role>-report-<n>.md` too.
  Replace an agent at about 350k tokens of context, from its state file.
- **Questions:** the advisor first; a question that blocks a commit or a part goes to the owner the moment it blocks
  (a push notification, then the dialog); the 15-minute rule above; the rest at the close, each in full: whether it
  is fail closed or unsound first, the facts, every option with its consequence, a recommended default.
- **Tests:** on this workstation or the box, whichever is faster; the plan lists every run; `check.sh` once, after the
  last code change; the box has no job cap from 21:00 to 05:00 UTC (24 jobs outside it); the recipe:
  `internal/pending/m4.5f3/s2/briefings/full-check.md` (a bundle into the lane `~/cerastes-e1e2/base`, `docker run -d
  --init`, `scripts/bootstrap.sh --build-only`, then `CERASTES_LONG=1 scripts/check.sh`); remove the lane's old
  `build/s<n>-check.log` first or judge by the exit file and the log's time; before it, the session's new VIR self-test
  `lc` cases through `run_tests.py --expect-passed <n>`; clean up wherever it ran. The box lane fetches the pinned fork
  commit from `origin` (pushed).
- **The EDG fork:** edited only in a worktree of `~/Documents/compiler` (the clone's own checkout is the owner's); a
  build against it with `CERASTES_EDG_SRC` only in a cerastes worktree of its own (it rewrites `build/env.sh`); the EDG
  suites on the box by `internal/notes/side-sessions.md` lines 59 to 125, never beside a box full check; never rebase or
  force-push; the upstream merge is M5b's (question 579; `internal/notes/m5.md`); the owner pushes.
- **vlibc:** edited only in its working clone `/home/mborland/Documents/cerastes/vlibc` (the submodule's `local`
  remote), by one owner at a time: the side session on its branch `m4.6-string` until M4.6's Part V, the plan's
  vlibc-owner from then on; a build against an unpinned vlibc with `CERASTES_VLIBC_SRC` only in a cerastes worktree
  of its own; commits local and without attribution; the owner pushes vlibc before a cerastes commit that pins it
  (`scripts/vlibc_tree.py check`).
- **Agents' context:** in M4.5f3 most agents passed 300k tokens within one part: brief a fresh instance from the
  state file for each new part or each audit round's fixes rather than resuming.
- **Audits and commits by snapshot** (`internal/notes/process.md`): each item's snapshot cut through a temporary index,
  its audit on an audit worktree (`git worktree add --detach`, `third_party/*` and `build/edg`, `build/tools` symlinked
  to the main worktree's, the frozen binaries and a `build/env.sh` pointing at them). A lint audit's oracle is the base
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
`internal/notes/s13.md`, `internal/notes/s9.md` (the lint's open admissions; the rows above a lemma call, G6's
redesign), `internal/notes/m5.md` (M5b: the fork's upstream merge and what rides on it), `internal/notes/m4.5f3.md`
(the gaps of M4.5f3's six sessions: an address constant in a lemma beside a class variable; where a sequence row
with no operand written in the lemma is reported; the mutation tool's group key; a program that `#define`s `T`,
`F` or `count` before `<cerastes.h>`; a foreign attribute-declaration at file scope; the reserved `cerastes_` names
not enforced for a function or a lowercase macro; a lemma with an instance measure; lemma calls in loops
over-refused). M4.6's own "Not built" list with its homes is its plan's §1.

## 6. Process notes

`internal/notes/process.md`. From the planning of M4.6: [an owner's choice made from a text binds the planner to
that text: the answer of 2026-12-14 had said an in-place writer works, and the first draft's read-only atom
narrowed it without asking (the advisor's read caught it: question 583); a hand-written spike proves the Viper,
not the reader: probe today's `cerastes verify` with the draft sources in Step 0 (P93 (f)); before a plan fixes
an order between two repositories, read what the other repository's build really sees (the first plan claimed a
push order from vlibc's CI that an ordinary compiler's empty contract macros make unnecessary)].

## 7. Acceptance

Each session's acceptance is in its plan; the results of finished sessions are in `internal/status.md`.

## 8. Questions for the owner

None open. (580 to 584 were answered in the planning; 585 to 595 are settled by the planner and logged for your
review: §2, step 4.)
