# Handoff after the planning of M4.5f4 (2026-12-07) — the next session is M4.5f4, session 1

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**M4.5f4 (Recursive owning fields) is planned:** `.claude/plans/m4-5f4-recursive-owning-fields.md`, approved by the
owner on 2026-12-07, three sessions. It makes `struct node { CERASTES_OWNING struct node *next; int value; };` verify:
the rest of the list is one instance of a predicate cerastes writes itself, on record 0070's machinery; `fold` and
`unfold` are inserted (and may be written), a loop over such a list takes the list as its measure, and the
two-chunk limit is fixed in its Part T. Record **0071** (or the next free number at its filing) is filed by session
1 from the plan's §2, before code.
Trees, mutual ownership cycles and a node with an owned payload are the new row **M4.5f5**, right after it.

## 1. State

- **Git.** `main` = `origin/main` (`c67516cc`, M4.5f2's close, pushed by the owner) plus this planning's two commits
  (documents only; **not pushed**). The branch `m4.5f2` is merged and can go; its worktree is kept (§2, step 4).
- **Built.** Nothing by this planning (nothing in `src/`, `tests/` or `scripts/` changed; nothing was built or run;
  no worktree was made). The tree is M4.5f2's close: records 0069 and 0070 accepted (predicates, recursive
  predicates, predicates in loops and measures, the ports `cell.c`, `stack.c`, `sum.c`, `popn.c`, M4's acceptance
  test `tests/memory/list_push_pop_length.c`, the tutorial chapter "Predicates and a linked list").
- **The full check** was green at M4.5f2's close (the box, long tier, 2026-12-07 04:48Z to 06:38Z; 21,106 tests
  passed, 0 failed, 12 skipped; `internal/status.md`, M4.5f2 session 2's entry). This planning changed documents only.
- **No wrong program that verifies is known.** The lint's two open admissions (hand-edited Viper that lints clean and
  then verifies a must-fail test; cerastes's own output never has either form) are S9's by the owner's answer
  (`internal/notes/s9.md`). The two-chunk limit (fail closed: exit 3 beside the user's error) is M4.5f4's Part T.
- **EDG** pins `f0ed5525af`, unchanged. **vlibc** `1636715` (on cerastes-verifier/vlibc's `main`), **vlibm** `1e6982e`.
- **Machines.** The box `matt@clang4.cpp.al` (not reached by this planning): the lane `~/cerastes-e1e2/base`
  detached at `09b20ff6` (its parent `267f2bd5` is on `main`: the next bundle is `267f2bd5..m4.5f4`), vlibc 1636715
  there; no container or process of ours. This workstation: the worktree `.claude/worktrees/m4.5f2` (kept, see §2;
  the other worktrees under `.claude/worktrees/` are other sessions'); no container or process of ours; the refs
  `refs/tmp/e2-s4-frz4` and `refs/tmp/f1-s1-freeze` kept (the parked freeze, **never to be deleted**).

## 2. Owner steps

1. **Push.** `git -C /home/mborland/Documents/cerastes/cerastes push origin main` (this planning's two commits).
2. **Start M4.5f4, session 1:**
   `git -C /home/mborland/Documents/cerastes/cerastes worktree add .claude/worktrees/m4.5f4 -b m4.5f4 main`, then
   `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f4 && claude --agent orchestrator --model opus --effort xhigh`
   with the first message `M4.5f4, session 1, from Step 0 (.claude/plans/m4-5f4-recursive-owning-fields.md)`.
3. **Review what this planning settled without you:** the last block of `internal/questions.md` ("The planning of
   M4.5f4": the planner's choices with the advisor and after the cold read). If you have not yet done so, also the
   block "M4.5f2 session 2" there (the points its orchestrator settled).
4. **Keep the worktree `.claude/worktrees/m4.5f2`** until the lint's freeze (S9): its `build/m4.5f2/s2/`
   (git-ignored) holds the audit reports record 0070 cites, the lint's mutant corpora and their generators; the four
   mutants that verify are committed under `internal/pending/m4.5f2/s2/dl-mutants/`.

5. **The side branch `wsl`** (record 0072, Windows through WSL 2; its status entry is the newest in
   `internal/status.md`). Push it and open the pull request; a pull request runs only the `every` profiles, so
   dispatch the new job on the branch before merging:
   `gh workflow run ci.yml -R cerastes-verifier/cerastes --ref wsl -f profiles=windows-wsl2`.
   Merge after it is green; then question Q-W1.

## 3. The next session's first steps

- An execution session: the plan's §0 (the worktree and Step 0, the reading list of about 102 KB, the machine
  shares, the advisor's checkpoints). The plan's §2 is record 0071's rule text; its tables for probe P89 and spike
  S58 decide what is built. **Spike S58 (m), the list as a loop's measure, runs first and has no fallback:** the
  pinned Silicon has no passing test of a predicate instance as a loop's measure.
- **What the last sessions learned that this one should use:** (a) Fable's weekly limit can stop audits mid-session:
  start each audit round as soon as its snapshot exists, and keep the full check for such a wait; (b) `format.sh
  --check` reads tracked files only: run it on a new `src/` file before the commit that adds it; (c) agents spend
  most of their context in two or three tasks: give fixes to a fresh agent started from the state file; (d) never
  run a tool with `--help` that takes its first argument as an output directory (`cerastes-vir-selftest --help`
  writes `./--help/`); (e) a pin whose shape a later rule refuses shows the rule's breadth: pin the reason a settle
  step exists; (f) the harness and `viper_mutate.py` start Silicon themselves (`run_tests.py`'s `silicon_command`),
  with the driver's options: an option added to one is added to all three (the plan's Part T).

## 4. Rules for every session

- **The rules live in three places:** `CLAUDE.md` (invariants, commands, conventions), `plan.md`'s "Session protocol"
  (planning, running and cleanup rules; the consumer rule in M4), `.claude/agents/orchestrator.md` (the execution
  session's standing rules: reading, questions, audits, commits, stopping, cleanup, document budgets).
- **Machine limits (owner, 2026-12-06, after the workstation was OOM-killed: an audit's ~50 parallel `cerastes verify`
  runs beside `viper_mutate.py --jobs 12` started 47 JVMs and 784 z3 on 29 GiB):** at most **12 concurrent verifier
  runs across all agents together** (a `cerastes verify`, a Silicon JVM, a `run_tests.py` or `viper_mutate.py` worker
  each count); batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`, never a bare `&` loop; no audit probe
  batch beside a `run_tests.py` or `viper_mutate.py` run; the orchestrator gives each agent its share in every briefing
  and watches `pgrep -c java` and free memory. If the desktop dies, resume the orchestrator with `--resume` from its
  worktree (the memory note `workstation-oom-verifier-concurrency`).
- **Pre-approved** (owner): a session may retire or re-expect exactly the rejection pins its plan lists (its "Flips"),
  and no others; a pin whose construct stays rejected keeps its `expect:` line, and only its message and `Pins:`
  comment name the new session. A new test's `expect:` line may be corrected after its first run, each listed in the
  status entry (question 160).
- **The ensemble:** the orchestrator (Opus at `xhigh`), the soundness-auditor (Fable at `xhigh`, a fresh instance per
  round), Sonnet agents with disjoint files (edg-backend: `src/backend`, `src/driver`, build; il-analyst: `src/vir`,
  `src/viper`, probes, spikes, one holder of `lower.cpp` at a time; test-mutator: `tests/`, the doc examples, the
  harness and the lint). Only the orchestrator calls the advisor. Every agent writes its reports to
  `build/<session>/<role>-report-<n>.md` too.
- **Questions:** the advisor first; a question that blocks a commit or a part goes to the owner the moment it blocks
  (the question dialog, a push notification first when the owner may be away); the rest at the close, each in full:
  whether it is fail closed or unsound first, the facts, every option with its consequence, a recommended default.
  Settled questions are appended to `internal/questions.md`.
- **Tests:** on this workstation or the box, whichever is faster; the plan lists every run; `check.sh` once, after the
  last code change, with the default `TMPDIR`; if its only failures are new timeouts and the fix only adjusts those
  tests' limits, run just those tests and be done, never a second full check (owner, 2026-12-04); before it, choose
  the fastest way to run the whole suite (the box at 48 jobs took 1.5 hours with the long tier at a load of about 55 on
  2026-12-06; at a load above about 250 this workstation is as fast; its default 8 jobs take about 5 hours) and clean
  up wherever it ran (the recipe: the memory note `fastest-full-check`; the box's lane `~/cerastes-e1e2/base` holds
  `267f2bd5`, so the next bundle is `git bundle create <b> 267f2bd5..<branch>`; set its `third_party/vlibc` to the pin
  explicitly, a bundle carries only the gitlink).
- **Worktrees and builds:** each execution session works in its own worktree (`.claude/worktrees/<session>`,
  submodules cloned with `--reference` to the main checkout's stores, then `silver` inside Silicon, then
  `scripts/bootstrap.sh`), never builds in the main checkout, and serializes builds with `flock
  build/<session>/build.lock cmake --build build/cmake`. An audit worktree nested in it (`.claude/worktrees/<session>/
  .claude/worktrees/<session>-a1`, hidden by `.git/info/exclude`) bootstraps in about 2.5 minutes and rebuilds a
  snapshot in under a minute. Operational know-how: `internal/notes/process.md`.
- **Containers** are started with `docker run --init`, named for what they are, and removed at the close unless this
  file names them for the next session.
- **Commits:** local, without asking; no Claude attribution trailer or session line (`CLAUDE.md`); the owner pushes;
  a retired test is deleted in the working tree and its deletion staged only in the commit that lands its feature;
  other sessions may commit to `main`: stage by path after a fresh `git status`.
- **The close:** the cleanup on every machine and the document budgets (`.claude/agents/orchestrator.md`, "Closing the
  session"); this file rewritten within 250 lines.

## 5. Known gaps carried

Moved to `internal/notes/m8.md`; the lint's open list is `internal/notes/s9.md`; M4.5f5's and M4.5f3's notes are
`internal/notes/m4.5f.md`; M4.5f2's session details are `internal/pending/m4.5f2/s1/README.md` and
`internal/pending/m4.5f2/s2/README.md`; this planning's surveys are `internal/pending/m4.5f4/planning/`.

## 6. Process notes

Moved to `internal/notes/process.md`; the rules every session needs are in §4.

## 7. Acceptance

Each session's acceptance commands are in its plan; the results of finished sessions are in `internal/status.md` (the
latest entry) and the commits it names.

## 8. Questions for the owner

**Q-W1 (record 0072 item 8; CI only, no soundness effect: every way the job can go wrong fails closed).** After the
first green dispatch of `windows-wsl2`, which cadence should it have? Facts: 0068's MINGW64 job ran at `every`. The
new job builds cerastes and verifies 89 examples. The rehearsal took about 10.5 minutes on the box; on GitHub's
4-vCPU Windows runner with nested virtualization it is expected to take well under an hour, beside Linux and macOS
jobs that take 4 to 5 hours. Standard runners cost nothing for this public repository. Options:
(a) `every`: every pull request and push runs it, and a change that breaks Windows is caught before merging; it adds
one parallel job, and adds no wall-clock time (**recommended**, as in 0068).
(b) `nightly`: the nightly run and dispatches; a break shows up the next morning.
(c) stay at `dispatch`: it runs only when asked for, and it can go stale unnoticed.
Promoting it is a one-line change of `cadence` in `scripts/ci_toolchains.toml`, plus the cadence assertions in
`scripts/test_run_tests.py` (`test_a_windows_profile_is_never_a_reference`, the matrix tests).

The planning questions are all answered. Q-S2-1 (the two-chunk limit: "M4.5f4 and if it's too large a row of its own") and Q-S2-2 (the lint's
two admissions: "Follow recommendation", S9) were answered inline and are in `internal/questions.md` with questions
555 to 561 of this planning.
