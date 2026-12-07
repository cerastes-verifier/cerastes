# Handoff after M4.5f2 session 1 (2026-12-06) — the next session is M4.5f2 session 2, from Part D

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**The next session is M4.5f2 (Recursive predicates), session 2**, an execution session: row 1 of `plan.md`'s "The
order of what is left". Its plan is `.claude/plans/m4-5f2-recursive-predicates.md` (approved 2026-12-06); session 1
built the plan's sessions 1 and 2 (Parts R, A, B and C), so session 2 starts from **Part D** (the plan's §5: Part D,
predicates in loops and measures, Commit 4; Part E, `sum.c` and `popn.c`, Commit 5), and Part F with the row's close
follows (the plan's §6). The row may close in three sessions instead of four.

## 1. State

- **Git.** Branch `m4.5f2` (worktree `.claude/worktrees/m4.5f2`), on `main`'s `07aac9d9`: record 0070 filed
  (`5a57fc04`), Commit R (`9586685c`), S57's fixtures (`0e904520`), Commit 1a (`a20f3180`), Commit 1 (`c20c8ffc`),
  Commit 2 (`56a8ff51`), Commit 3 (`1712b267`). **Not merged, not pushed.** `main` itself holds the planning's commits,
  also not pushed (§2).
- **Built** (record 0070, its two "As built" sections): recursive predicate bodies (`p == NULL || (…)`, a link, one
  nested instance), nullable instances, `fold`/`unfold` rows from the body, the null `fold`; value clauses with the new
  error category `fold`; recursive getters (measure written or implied, `ensures`); the port of VeriFast's `stack.c`.
  **Not built yet:** predicates in loops and measures (Part D), `sum.c` and `popn.c` (Part E), the tutorial chapter,
  the pages' full text and the acceptance list test (Part F).
- **The full check is green** on `1712b267` (the box, long tier, 2026-12-06 22:51Z to 2026-12-07 00:23Z): tests
  20,830 passed, 0 failed, 12 skipped; `lint_viper` 8,706 files clean; the VIR self-test 4,227 + 870 cases, 0 problems.
- **No wrong program that verifies is known.** Every audit's blocking finding was fixed and re-read; all three were
  in the Viper lint (an extra liveness permission beside an instance; a getter `__wf` `requires` naming `hva_`, then the
  same spelled `requires(`), the last closed and swept; its residual admissions are listed in `internal/notes/s9.md`.
- **The row freeze of record 0067 is still PARKED** (`refs/tmp/f1-s1-freeze`, `refs/tmp/e2-s4-frz4`); M4.5f2's lint
  rules are G rules either way.
- **The accepted Silicon warning (record 0062 item 11) stays `pf_`-only**: S57 (g) found it on no correct fixture; it
  appears for a getter whose body has a branch no instance reaches (exit 3, a listed limit: record 0070, As built).
- **EDG** pins `f0ed5525af`, unchanged. **vlibc** `6e41fbe`, **vlibm** `1e6982e`.
- **Machines.** The box `matt@clang4.cpp.al`: the lane `~/cerastes-e1e2/base` at `1712b267` (built; the next full check
  bundles `1712b267..<branch>`; image `cerastes-e1d:26.04`, always `docker run --init`); no container or process of
  ours (the containers `cerastes-vlibc-shim*` and `fedora` there are not ours). This workstation: the worktree
  `.claude/worktrees/m4.5f2` (built; `build/m4.5f2/s1/` holds session 1's reports and state files); no container or
  process of ours; the refs `refs/tmp/e2-s4-frz4` and `refs/tmp/f1-s1-freeze` kept (the parked freeze).

## 2. Owner steps

1. **Review and push.** `main` is 6 commits ahead of `origin/main` (the planning of M4.5f2 and two documentation
   commits of another session; checked at the close) and is an ancestor of the branch `m4.5f2` (session 1's eight
   commits, the last its close), so `main` fast-forwards to `m4.5f2` if you agree: `git -C
   /home/mborland/Documents/cerastes/cerastes merge --ff-only m4.5f2` on `main`, then `git -C
   /home/mborland/Documents/cerastes/cerastes push origin main`. Nothing new in the EDG fork.
2. **Start M4.5f2, session 2** in the same worktree:
   `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f2 && claude --agent orchestrator --model opus --effort xhigh`,
   first message `M4.5f2, session 2, from Part D (.claude/plans/m4-5f2-recursive-predicates.md)`.
3. **Review the points settled in session 1** without you: every block of `internal/questions.md` headed "M4.5f2
   session 1" and its two bullet blocks after Q-B1 (the getters' bound idiom D1/D2, where a predicate cycle is reported,
   the null `fold` over a non-nullable predicate, the ports' read of `head`, the rulings on Part A's first run, the M8
   homes of the direct form over a nesting predicate and of an enumerator in a clause, Part W not run, the lint's
   name rule withdrawn to keep your "H'").
4. **Nothing of earlier sessions is left to remove** (checked at the close: the worktrees `m4.5f1`, `m4.5e1e2b`,
   `m4.5e1e2c-e` are gone; `refs/tmp/` holds only `e2-s4-frz4` and `f1-s1-freeze`, **never to be deleted**). The
   `claude/…` worktrees and branches belong to other sessions.

## 3. The next session's first steps

- An execution session: the plan's §5 (Part D, Part E) and §6 (Part F), §7 to §10, all of it; this file; record 0070
  (it wins over the plan: items 9 to 13 for Part D, and its two "As built" sections); `internal/pending/m4.5f2/s1/README.md`
  (what Part D inherits); `internal/pending/m4.5f2/planning/loops.md` ("Decisions for the plan") and record 0038 item 3
  and 0047 item 10 as the plan's Part D names them. Nothing else at start.
- **First:** a new baseline at the branch's tip (`regen_vpr.py`, the VIR self-test, `rejections.py` into
  `build/m4.5f2/s2/base/`), with the build in the existing worktree (`scripts/bootstrap.sh` first if anything moved).
- **What session 1 learned that session 2 should use:** (a) the agents finish fast; audits and their re-reads are the
  critical path, and the lint's audits each found one more spelling of the same hole: brief the lint's rules as
  positive identification of whole lines, and have each lint re-read sweep the part's own mutant corpus with spelling
  variants rather than hunt (session 1's corpora were not kept: their substance is in `s9.md`); (b) a pin written for a form a later part of the same row builds must be listed as a Flip, or not written (the
  owner's question Q-B1); (c) S57's D1/D2: a method knows a getter's value only through its `ensures`, so an invariant's
  arithmetic over a getter needs the getter's `0 <= r && r <= INT_MAX`; (d) a twin whose getter `ensures` fails holds
  no caller of that getter (a failing `pg_` `ensures` drops the function's axiom, so every caller fails too); (e) cut each part's
  commit from a snapshot of exactly its paths (untracked pre-registered tests pollute a joined run), and run one
  joined proof on the final tree; (f) times in the state log come from `date -u`, never from estimates.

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
  up wherever it ran (the recipe: the memory note `fastest-full-check`; the box's lane `~/cerastes-e1e2/base` is at
  `1712b267`, so the next bundle is `git bundle create <b> 1712b267..<branch>`).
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

Moved to `internal/notes/m8.md`; the lint's open list is `internal/notes/s9.md`; M4.5f2's remaining parts and M4.5f4's
and M4.5f3's notes are `internal/notes/m4.5f.md`; session 1's details for later commits are
`internal/pending/m4.5f2/s1/README.md`.

## 6. Process notes

Moved to `internal/notes/process.md`; the rules every session needs are in §4.

## 7. Acceptance

Each session's acceptance commands are in its plan (M4.5f2's §10); the results of finished sessions are in
`internal/status.md` (the latest entry) and the commits it names.

## 8. Questions for the owner

None blocks the next session. The owner answered one question during session 1 (Q-B1, "Retire in place"); the
points settled without the owner are in `internal/questions.md` for review (§2, step 3). **One thing to know, with a
recommended default:** the Viper lint (a guard against encoder bugs, not part of `cerastes verify`) still admits three
listed kinds of hand-edited Viper under which a must-fail test then verifies: a leak row moved or deleted (record
0067's row presence), a contradiction in a method's own `requires` (which the lint cannot tell from a user's contract),
and `requires false` in an ordinary function's definition check (`f__wf`, a listed admission). cerastes's own output
never has them (fail closed for every program it verifies); they are in `internal/notes/s9.md`. *Recommended default:*
keep them as listed limits, with the leak-row presence rule built by Part D (which writes the back edge's leak rows)
and the rest by the lint's freeze (S9); the alternative, a lint round now, would delay Part D by about a session.
