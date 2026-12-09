# Handoff after M4.5f5 session 1 (2026-12-08/09) — trees as data committed; the next session is M4.5f5 session 2, from Part B

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**M4.5f5 (Owning trees and mutual cycles; plan `.claude/plans/m4-5f5-owning-trees-and-mutual-cycles.md`, record 0073)
has used 1 of its 4 (likely 5) sessions, on plan.** Session 1 filed record 0073 after probe P90 and spike S59's first
group, ran S59's second group (every row of both groups took its Expected branch; the record is amended by them and by
the audits), and committed Part A: a **tree node** (a structure whose owning members all point to itself) as data:
its node predicate, sites over it, the written instance, the inserted and written `fold`/`unfold`, the store's value
rule, the folds per link with the sibling row, and the pair row `a == null || a != b` between node instances (the
false alarm of two empty lists lifted). A tree cannot yet be walked by a recursive function: that is Part B.

## 1. State

- **Git.** Branch `m4.5f5` (worktree `.claude/worktrees/m4.5f5`) = `acb6ecc1` (`main` when the session began) plus
  `ec3cd5eb` (record 0073 filed), `cd6f4118` (S59 group 1 as viper-smoke fixtures), `b346e982` (record amended by S59
  group 2), `678cfbe8` (Commit 1a: behaviour-neutral plumbing), `50948e74` (S59 group 2 as fixtures), `1d23712e`
  (Commit 1: trees) and the close-out commit. **Not on `main`, not pushed** (§2 step 1).
- **Built:** record 0073 items 1 to 9 and 12 for a node whose links all point to its own type, item 6 whole, item 16
  for these shapes. Refused with a message naming the part that builds it: an instance over the result and a
  function's instance measure (Part B), a payload (Part P), a link to another node and mutual cycles (Part C).
- **The full check:** GREEN on the box at `1d23712e` (long tier, 2026-12-09 00:37 to 02:14 UTC): 22,363 tests passed,
  0 failed, 12 skipped; the lint 9,458 files clean; the VIR self-test 4,272 passed.
- **No wrong program that verifies is known.** Open and NOT fail closed, but about the Viper lint, not a C program,
  and older than this row (the base lint passes it too): a duplicated permission in a contract with no predicate
  instance passes the lint when spelled another way, as fractions or under a guard (the owner: its home is S9;
  `internal/notes/s9.md`).
- **EDG** pins `f0ed5525af`, unchanged. **vlibc** `1636715`, **vlibm** `1e6982e`, unchanged.
- **Machines.** Nothing of the session runs anywhere; no container kept. The box keeps the lane `~/cerastes-e1e2/base`
  at `1d23712e` with its build (the next session's full check uses it). The box's 52 zombies run as `matt` but all sit
  under another project's container (`cir-lib-m63-a0`), none the session's; `docker restart cir-lib-m63-a0` clears
  them when that project is idle (not run here: not this session's container).

## 2. Owner steps

1. **Take the session onto `main` when you want it there.** `main` moved after the branch began (five documentation
   commits of 2026-12-08, now `1ce2d7c1`: the survey of fold synthesis and magic wands, the row S13), so a fast-forward
   is not possible: `git -C /home/mborland/Documents/cerastes/cerastes merge m4.5f5` (then push `main`). It has one
   conflict, in `internal/questions.md`, where both sides append a block at the end: keep both (`main`'s "The advisor
   meeting (2026-12-08)" first, then this session's "M4.5f5 session 1" blocks). Session 2 continues on `m4.5f5`.
2. **Start M4.5f5 session 2:** `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5 && claude
   --agent orchestrator --model opus --effort xhigh`, first message `M4.5f5, session 2, from Part B`.
3. **Review what this session settled without you:** `internal/questions.md`, the block "M4.5f5 session 1".

## 3. The next session's first steps

- **M4.5f5 session 2** starts at the plan's §4 (Part B: recursion, Commit 2; then Part L: the loop items, Commit 3), in
  the worktree `.claude/worktrees/m4.5f5` (built; `build/m4.5f5/s1/` holds this session's reports, state log and
  briefings until the owner removes the worktree; its baselines were deleted). First: a new baseline at the branch
  tip (`scripts/regen_vpr.py`, the VIR self-test, `scripts/rejections.py`) into `build/m4.5f5/s2/base`; the plan's
  start-up reading for a later session (the plan, this file, record 0073) plus
  `internal/pending/m4.5f5/s1/audits/auditor-report-2.md` (Audit A).
- **Carried into Part B** (record 0073 items 5, 10, 11 and the facts rows of S59 (r)): a twin of a call on an unheld
  parameter states that the parameter is neither NULL nor the measure's own (S59 (r)); a second call on a consumed
  subtree reports two errors at one call; Audit AL's note: a fold on demand over a literal `null` is admitted by the
  lint anywhere a fold on demand may stand: check it beside a recursive call's `decreases PL(p)` (a mutant settles it).
- **Carried into Part L:** record 0073 item 14 as amended (the hand-over's own empty instance first); the lint mutant
  L6 flips under the owner's rule (§4) only if Part L's emitted form matches it. The Step 0 list of test cases the
  Flips did not name (the self-test case for Commit 3; the lint cases D5, A1 for Commit 2): retired under that rule.
- **Sessions:** 1 of 4 (5) used.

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
  and no others; in M4.5f5 also (owner, 2026-12-09) a VIR self-test case or a lint test case whose asserted refusal a
  record 0073 item lifts, retired with that commit and replaced by a positive case plus a twin that stays refused,
  each listed in the status entry; a pin whose construct stays rejected keeps its `expect:` line, and only its
  message and `Pins:` comment name the new session. A new test's `expect:` line may be corrected after its first
  run, each listed in the status entry (question 160).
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
  `format.sh --check` until `git add -N`. **A lint audit's oracle is the base lint** (the lint at the session's start,
  `git archive <base> scripts`): a mutant the base lint also passes is pre-existing (it goes to S9), not a round's
  finding (M4.5f5 session 1 needed four lint rounds before this was the rule). Check for a running tool with
  `ps -eo args | awk '$1 ~ /python/ && /run_tests.py|viper_mutate.py|lint_viper.py/'` (a `pgrep -f` with the pattern
  matches its own shell).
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
`internal/notes/s9.md` (the lint's open admissions; the block "Added by M4.5f5 session 1": the pre-existing
plain-contract permission hole and the tree rules' admissions). M4.5f5 session 1's details:
`internal/pending/m4.5f5/s1/` (audits A1, A, AL, the re-reads, the base-lint table, the lint mutants, S59's reports and
generators, the mutation lane's owed groups).

## 6. Process notes

`internal/notes/process.md`. From M4.5f5 session 1: the harness refuses an agent's second hand-back, so every report
must also be a file (`build/<session>/<role>-report-<n>.md`); several agents' later reports reached the orchestrator
only that way. An agent's `rm -rf` of a directory's contents is refused by the permission check: give agents fresh
output directories instead. `run_tests.py` reads a body comment that starts `// twin:`, `// expect:` or `// mode:` as
a header line (refused after code): hand-written fixtures say `// S59 twin:`. Tree mutants cost about 60 s each under
`--exhaleMode=2`: a part's mutation lane on this workstation needs a sample (`--max-per-class 2`) and targeted lanes on
the twins of each new row. Take clock times from `date -u`, never by estimate. A part's spike fixtures are filed as
tests in the same step that runs them, or the step is lost.

## 7. Acceptance

Each session's acceptance is in its plan (§10 of M4.5f5's); the results of finished sessions are in
`internal/status.md`.

## 8. Questions for the owner

None is open. The two questions of this session (test cases the Flips did not name; the lint's plain-contract
permission hole) were answered by the owner on 2026-12-09: `internal/questions.md`, the block "M4.5f5 session 1".
