# Handoff after the planning of M4.5f5 (2026-12-08) — the plan is approved; the next session is M4.5f5 session 1

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**M4.5f5 (Owning trees and mutual cycles) is planned: `.claude/plans/m4-5f5-owning-trees-and-mutual-cycles.md`,
approved by the owner on 2026-12-08, four execution sessions, likely five.** It generalizes M4.5f4's list node
(record 0071) to a **node** of any cycle of `owning` members: a tree (`struct tree { CERASTES_OWNING struct tree
*left; CERASTES_OWNING struct tree *right; int value; };`), structures that own each other, a node that owns a list
of another type, and a node with an owned payload; with what a tree's code needs: an instance over a result, a
function's measure over an instance (recursion), and the call forms `tree_dispose(t->left)` and `t->left =
tree_insert(t->left, v)`. It also builds two limits M4.5f4 left (an ordinary loop that loads a list's head; a
holder handed to a callee by its block site inside a loop) and lifts the false alarm of two empty lists at one
hand-over. Its consumers are three programs the planning wrote (`internal/pending/m4.5f5/planning/port.md`): a binary
search tree, a folder tree by mutual ownership, and entries that own records (with shelves of entries). The planning
changed documents only: nothing in `src/`, `tests/` or `scripts/`, nothing built or run.

## 1. State

- **Git.** `main` stands at `0d857c71` (M4.5f4's close; the owner fast-forwarded it). The branch `m4.5f4` (worktree
  `.claude/worktrees/m4.5f4`) is `main` plus this planning's commits, **not on `main` and not pushed** (§2 step 1).
  The branch and worktree `m4.5f5` do not exist yet (§2 step 2 makes them).
- **Built:** as at M4.5f4's close (record 0071, items 1 to 14). Record **0073** is not filed: session 1 files it
  from the plan's §2, after probe P90 and the first group of spike S59.
- **The full check:** green on the box at `be227354`, M4.5f4's last code commit (22,110 tests passed, 0 failed, 12
  skipped; the VIR self-test 4,265 + 963; the lint 9,342 files clean); nothing but documents changed since.
- **No wrong program that verifies is known.** The planning's cold read found none under the plan's rule text
  (`internal/pending/m4.5f5/planning/cold-read.md`); every design claim rests on reading, not on a run: S59 is the test.
- **EDG** pins `f0ed5525af`, unchanged. **vlibc** `1636715`, **vlibm** `1e6982e`, unchanged.
- **Machines.** The box (clang4): the lane `~/cerastes-e1e2/base` is kept for session 1's full check (clean,
  detached at `be227354`, with its build; session 1 fetches a bundle `be227354..m4.5f5` into it); no container,
  process or zombie of ours. This workstation: none either; `refs/tmp/e2-s4-frz4` and `refs/tmp/f1-s1-freeze` are
  other rows' freezes and stay. The planning reached no other machine.

## 2. Owner steps

1. **Take the planning onto `main`:** `git -C /home/mborland/Documents/cerastes/cerastes merge --ff-only m4.5f4`, then
   push `main` when you want it on GitHub.
2. **Start M4.5f5 session 1** (after step 1: the worktree is cut from `main`):
   `git -C /home/mborland/Documents/cerastes/cerastes worktree add .claude/worktrees/m4.5f5 -b m4.5f5 main`, then
   `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5 && claude --agent orchestrator --model opus --effort xhigh`
   with the first message `M4.5f5, session 1, from Step 0 (.claude/plans/m4-5f5-owning-trees-and-mutual-cycles.md)`.
3. **Remove the old worktree** (after step 1): `git -C /home/mborland/Documents/cerastes/cerastes worktree remove
   .claude/worktrees/m4.5f4`. Its `build/` holds 1.5 GB of build products and M4.5f4's session directories
   `build/m4.5f4/s1` to `s3` (33 MB, not committed: the agents' reports and state logs, the briefings, and session 1's
   IL probes `p89/` that `internal/il-inventory.md` cites as uncommitted evidence); what later sessions read is
   committed under `internal/pending/m4.5f4/`. Keep `.claude/worktrees/m4.5f2` until the lint's freeze (S9).
4. **Review what the planning settled without you:** `internal/questions.md`, the block "The planning of M4.5f5",
   its last part ("Settled by the planner with the advisor"). Your own answers of today are logged above it.

## 3. The next session's first steps

- **M4.5f5 session 1** starts at the plan's §0 and §3: Step 0 (the submodules and the build in the new worktree, the
  baseline, probe P90, spike S59's first group), record 0073 filed, Part A (the shared plumbing as Commit 1a, then
  trees as Commit 1). Its start-up reading is the plan's §0 list (about 100 KB, measured at the planning: the plan
  40.3, this file, the named items of records 0071 and 0070, the named sections of three surveys).
- **Sessions:** the row has used 0 of its planned 4 (likely 5; `plan.md` said 2 (3), and the owner decided the
  size twice today: questions 567 and 569). The plan's §5 has the overflow rule.

## 4. Rules for every session

- **The rules live in three places:** `CLAUDE.md` (invariants, commands, conventions), `plan.md`'s "Session protocol"
  (planning, running and cleanup rules; the consumer rule in M4), `.claude/agents/orchestrator.md` (the execution
  session's standing rules: reading, questions, audits, commits, stopping, cleanup, document budgets).
- **Machine limits (owner, 2026-12-06, after the workstation was OOM-killed):** at most **12 concurrent verifier
  runs across all agents together** (a `cerastes verify`, a Silicon JVM, a `run_tests.py` or `viper_mutate.py` worker
  each count); batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`, never a bare `&` loop; no audit probe
  batch beside a `run_tests.py` or `viper_mutate.py` run; the orchestrator gives each agent its share in every
  briefing and watches `pgrep -c java` and free memory. **One `run_tests.py` runner at a time** (two runners
  overwrote each other's kept Viper in the shared `build/vpr`); a mutation lane keeps its Viper in a private
  `--vpr-dir`. `scripts/lint_viper.py` over a whole regeneration starts its own `java` processes (about 18 seen):
  count it as a lane and run it alone. If the desktop dies, resume the orchestrator with `--resume` from its worktree.
- **Pre-approved** (owner): a session may retire or re-expect exactly the rejection pins its plan lists (its "Flips"),
  and no others; a pin whose construct stays rejected keeps its `expect:` line, and only its message and `Pins:`
  comment name the new session. A new test's `expect:` line may be corrected after its first run, each listed in the
  status entry (question 160).
- **The ensemble:** the orchestrator (Opus at `xhigh`), the soundness-auditor (Fable at `xhigh`, a fresh instance per
  round), Sonnet agents with disjoint files (edg-backend: `src/backend`, `src/driver`, build, `internal/encoding.md`,
  `internal/il-inventory.md`; il-analyst: `src/vir`, `src/viper`, probes, spikes, one holder of `lower.cpp` at a time;
  test-mutator: `tests/`, the doc examples, the harness; the lint-owner, a test-mutator instance: the lint). Only
  the orchestrator calls the advisor. Every agent writes its reports to `build/<session>/<role>-report-<n>.md` too;
  if the harness refuses that Write ("subagents should return findings as text"), the orchestrator saves the hand-back.
- **Questions:** the advisor first; a question that blocks a commit or a part goes to the owner the moment it blocks
  (the question dialog, a push notification first when the owner may be away); the rest at the close, each in full:
  whether it is fail closed or unsound first, the facts, every option with its consequence, a recommended default.
  Settled questions are appended to `internal/questions.md`.
- **Tests:** on this workstation or the box, whichever is faster; the plan lists every run; `check.sh` once, after the
  last code change, with the default `TMPDIR`; if its only failures are new timeouts and the fix only adjusts those
  tests' limits, run just those tests and be done, never a second full check (owner, 2026-12-04); the box has no job
  cap from 21:00 to 05:00 UTC (24 jobs outside it); the recipe: the memory note `fastest-full-check` and
  `internal/notes/process.md` §6 (a bundle into the lane, `docker run -d --init`, `scripts/bootstrap.sh
  --build-only`, then `CERASTES_LONG=1 scripts/check.sh`); before it, the new VIR self-test cases through
  `run_tests.py --expect-passed <n>` over a directory holding them (the preflight); clean up wherever it ran.
- **Audits:** cut each snapshot through a temporary index and freeze the binaries beside it; a lint audit runs the
  snapshot's lint from a copy of its `scripts/` with the worktree's `build/tools` (a snapshot has no
  `viper-tokens.jar`); every audit briefing says: run tools from inside the auditor's `/tmp` directory with explicit
  `--keep-vpr` paths, and never `cerastes-vir-selftest --help`. A new untracked `.inc` is invisible to
  `format.sh --check` until `git add -N`.
- **Worktrees and builds:** each execution session works in its row's worktree (`.claude/worktrees/<row>`), never
  builds in the main checkout, and serializes builds with `flock build/<row>/build.lock cmake --build build/cmake`.
  Operational know-how: `internal/notes/process.md`.
- **Containers** are started with `docker run --init`, named for what they are, and removed at the close unless this
  file names them for the next session.
- **Commits:** local, without asking; no Claude attribution trailer or session line (`CLAUDE.md`); the owner pushes;
  a retired test is deleted in the working tree and its deletion staged only in the commit that lands its feature.
- **The close:** the cleanup on every machine and the document budgets (`.claude/agents/orchestrator.md`, "Closing the
  session"); this file rewritten within 250 lines.

## 5. Known gaps carried

`internal/notes/m8.md` (the forms M4.5f5's plan sends there, and M4.5f4's), `internal/notes/m4.5f.md` (M4.5f3:
segments, another measure, D5), `internal/notes/m4.6.md` (a string payload), `internal/notes/m4.8.md` (a site that
covers a payload beside a link leaf), `internal/notes/s12.md` (a `return` inside a loop: the owner's new row),
`internal/notes/s9.md` (the lint's open admissions). M4.5f4's details: `internal/pending/m4.5f4/s1/`, `s2/`, `s3/`.

## 6. Process notes

`internal/notes/process.md`. Carried from M4.5f4 session 3: brief example writers to derive every doc example from an
existing test, and expect the page to state what a refusal means for a user. From this planning: a planning session
in plan mode can write only its plan-mode file, and its survey agents cannot write at all; their final reports were
taken verbatim from the agents' transcripts afterwards
(`~/.claude/projects/<project>/<session>/subagents/agent-<id>.jsonl`, the last assistant text), not retyped. And the
cold read found the plan's one blocking defect in the Flips, not in the design: have the Flips listed by rule (the
rejection corpus, the lint's fixtures, the regenerated maps), not only by name.

## 7. Acceptance

Each session's acceptance is in its plan (§10 of M4.5f5's); the results of finished sessions are in
`internal/status.md`.

## 8. Questions for the owner

None is open. The four questions M4.5f4 session 3 left (an ordinary loop that loads a list's head; a hand-over by
block site inside a loop; the dereferences that get no inserted `unfold`; a `return` inside a loop) and the six of
this planning (564 to 569) were answered on 2026-12-08: `internal/questions.md`, "The planning of M4.5f5".
