# Handoff after the re-plan of 2026-12-04 — M4.5e2 session 4 is next

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything that used to be here is in `internal/notes/` (notes per consuming session, process know-how: its
`README.md` lists the files), `internal/questions.md` (every settled question, and §8 as it stood) and in git
(`git show 2bd31a32:internal/handoff.md`, the 2,579-line file before this re-plan; older states are named at the top
of `internal/questions.md`). A session adds nothing here but its own state, steps and open questions.

**The next session is M4.5e2 session 4,** an execution session, from `.claude/plans/m4-5e2-remaining.md` (§0 has the
command and what to read). It lands Part C, builds Flips X2, applies record 0067 (the lint) and the narrowed Part D,
and writes the sorts. The re-plan that set this up is `.claude/plans/m4-replan-2-efficiency.md`.

## 1. State

- **Git.** `main` holds everything through this re-plan's commit; `origin/main` is at `b6ccecaf` (record 0066's
  commit `2bd31a32` and this re-plan are not pushed). The branch `m4.5e2-s3` was fast-forwarded to `main` by the
  re-plan, with its working tree untouched.
- **Part C is built, proved and audited, NOT committed.** It is the working tree of `.claude/worktrees/m4.5e2-s3`
  (179 changed paths under `src/`, `tests/`, `doc/`, `scripts/` and `internal/encoding.md`; the list:
  `internal/pending/m4.5e2/replan-2/wt-dirty-before.txt`) and the local ref `refs/tmp/e2-wt09` (restore commands:
  the plan's §0). Its commit waited on two things, both settled now:
  - question 532: the owner answered "Admit"; the three lint patch pairs are applied first in session 4;
  - round C-f's finding F1 (fail closed: a cast form the base verified is rejected): decided by the owner's decision 4
    as option (3), keep the code, correct the texts and pin the form (record 0065 item 10, "Decided").
- **Built and committed** (`plan.md`'s Done table): everything through M4.5e1e2; of M4.5e2, Parts A and B (session 1)
  and X (session 2). **The full check** was last green on `315cbae4` (session 2: 19,050 passed, 0 failed, long tier).
  Session 4's full check covers Part C, X2, the lint, record 0066's change and this re-plan.
- **No wrong program that verifies is known** after sessions 1 to 3's audits (Part C: three rounds and three re-reads).
- **The Viper lint** is decided by record 0067: trust-point rules stay a gate; the row rules freeze behind a Silicon
  mutation check if spike S55 (session 4) says so.
- **EDG** pins `f0ed5525af` of `cerastes-verifier/edg-compiler` (record 0066). Any checkout other than `m4.5e2-s3`
  needs once, before its first `check.sh`: `git submodule sync third_party/edg && git -C third_party/edg fetch --prune origin`.
  An EDG pin move is pushed first (`git -C ~/Documents/compiler push cerastes-verifier cerastes`), then cerastes.
- **vlibc** `6e41fbe`, **vlibm** `1e6982e`, the website: unchanged. vlibc's text promising `realloc`'s contract in
  M4.5e2 is stale (`internal/notes/side-sessions.md`).
- **This workstation** (Ubuntu 26.04 x86-64, 16 threads; `/tmp` a 15 GB tmpfs). Worktrees kept: `m4.5e2-s3`,
  `m4.5e2-s3-local` (session 3's baseline `build/e2s3-base/`, read by session 4's proofs), `m4.5e2-audit` (removed at
  session 4's close). Ten older worktrees and four merged branches are listed in the cleanup script below. No docker
  container of the project runs here; no stray verifier process.
- **The box** (`matt@clang4.cpp.al`), checked read-only on 2026-12-04: no `cerastes` container, zero zombie
  processes, 570 GB used of 874 GB. `~/cerastes-s8/run.sh`'s `setup` starts containers WITHOUT `--init` (PID 1 is
  `bash -c "…; sleep infinity"`), the likely source of the thousands of zombies the owner removed: whichever session
  next uses the box adds `--init` there first. The lanes' directories under `~/cerastes-e1e2/` were not inspected.
  Box rule (the owner, through 2026-12-06, kept until told otherwise): at most 24 jobs in all outside 21:00 to 05:00
  UTC.
- **M4.5e2 sessions used: 3 of 5** (re-estimated by the re-plan: 5, likely 6).

## 2. Owner steps

1. **Review the re-plan's commit** (documents only: `plan.md`, this file, `internal/notes/`, `internal/questions.md`,
   record 0067, record 0065's amendments, `.claude/plans/m4-replan-2-efficiency.md` and `m4-5e2-remaining.md`,
   `.claude/agents/orchestrator.md` and `test-mutator.md`, `internal/status.md`). Then push `main`:
   `git -C /home/mborland/Documents/cerastes/cerastes push origin main` (nothing new in the EDG fork).
2. **Run the cleanup script** (about 20 GB; ten worktrees of finished sessions whose commits are in `main`, and four
   merged branches; it never touches a worktree with uncommitted changes):
   `bash internal/pending/m4.5e2/replan-2/cleanup.sh` (a dry run), then the same with `--run`. Two worktrees hold
   uncommitted changes and are left for you to inspect: `m4.5e1e2c-e` (2 paths) and `m4.5e1e2b` (6,845 paths).
3. **Start session 4** (first check that `git -C .claude/worktrees/m4.5e2-s3 rev-parse HEAD` equals `git rev-parse main`):
   `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3 && claude --agent orchestrator --model opus --effort xhigh`,
   first message `M4.5e2, session 4, from Step 0 (.claude/plans/m4-5e2-remaining.md)`.
4. **Answer §8 when convenient;** nothing in it blocks session 4.

## 3. Notes for later sessions

In `internal/notes/<session>.md` (`internal/notes/README.md` has the table). Session 4 reads only the blocks its plan
cites.

## 4. Rules for every session

- **The rules live in three places:** `CLAUDE.md` (invariants, commands, conventions), `plan.md`'s "Session protocol"
  (planning, running and cleanup rules; the consumer rule in M4), `.claude/agents/orchestrator.md` (the execution
  session's standing rules: reading, questions, audits, commits, stopping, cleanup, document budgets).
- **Pre-approved** (owner): a session may retire or re-expect exactly the rejection pins its plan lists (its "Flips"),
  and no others; a pin whose construct stays rejected keeps its `expect:` line, and only its message and `Pins:`
  comment name the new session. A new test's `expect:` line may be corrected after its first run, each listed in the
  status entry (question 160).
- **The ensemble:** the orchestrator (Opus at `xhigh`), the soundness-auditor (Fable at `xhigh`, a fresh instance per
  round), Sonnet agents with disjoint files (edg-backend: `src/backend`, `src/driver`, build; il-analyst: `src/vir`,
  `src/viper`, probes, spikes, one holder of `lower.cpp` at a time; test-mutator: `tests/`, the harness, and the lint
  again after record 0067's spike; a lint-owner until then). Only the orchestrator calls the advisor. Every agent
  writes its reports to `build/<session>/<role>-report-<n>.md` too.
- **Questions:** the advisor first; a question that blocks a commit or a part goes to the owner the moment it blocks
  (the question dialog, a push notification first when the owner may be away); the rest at the close, each in full:
  whether it is fail closed or unsound first, the facts, every option with its consequence, a recommended default.
  Settled questions are appended to `internal/questions.md`.
- **Tests:** on this workstation or the box, whichever is faster; the plan lists every run; `check.sh` once, after the
  last code change; a baseline (`scripts/regen_vpr.py` and the VIR self-test) before any change to `src/`, and
  `scripts/vprdiff.py` against it after each item.
- **Worktrees and builds:** each session works in its own worktree (`.claude/worktrees/<session>`, submodules cloned
  with `--reference` to the main checkout's stores, then `silver` inside Silicon, then `scripts/bootstrap.sh`), never
  builds in the main checkout, and serializes builds with `flock build/<session>/build.lock cmake --build build/cmake`
  (`lockf` does not exist on this workstation; session 4 continues in session 3's worktree `m4.5e2-s3`).
  Operational know-how (snapshots with a temporary index, the box's lanes, doc pitfalls, tool pitfalls):
  `internal/notes/process.md`.
- **Containers** are started with `docker run --init`, named for what they are, and removed at the close unless this
  file names them for the next session.
- **Commits:** local, without asking; no Claude attribution trailer (`CLAUDE.md`); the owner pushes; a retired test is
  deleted in the working tree and its deletion staged only in the commit that lands its feature.
- **The close:** the cleanup on every machine and the document budgets (`.claude/agents/orchestrator.md`, "Closing the
  session"); this file rewritten within 250 lines.

## 5. Known gaps carried

Moved to `internal/notes/m8.md` ("Known gaps carried").

## 6. Process notes

Moved to `internal/notes/process.md`; the rules that every session needs are in §4.

## 7. Acceptance

Each session's acceptance commands are in its plan (`.claude/plans/`); the results of finished sessions are in
`internal/status.md` (the latest entry) and the commits it names.

## 8. Questions for the owner (open; only R1 bears on session 4, and its default is built unless you answer first)

**R1. The strict reading of the consumer rule for three narrowed parts** (fail closed either way: a form not built is
rejected at its C line). Decision 1 as approved counts tutorial examples and the owner's named examples as consumers.
Under it the re-plan KEEPS, narrowed: a walking pointer local (D2, for the tutorial's "Pointer arithmetic"),
`cerastes_old` in a loop invariant in one form (D3, for the tutorial's `inc_all`), and `malloc(n * sizeof(int))` with
`free` and loops (H1, for the tutorial's "An array on the heap" and your merge sort of question 462). No owed VeriFast
port needs any of the three (the consumer audit, `internal/notes/consumer-audit-2026-12-04.md`). *Options:*
(1, recommended, and what session 4 builds unless you answer otherwise before its Part D starts) keep them as approved: about one session (most of it H1, whose soundness obligations come with any
n-slot block); (2) the strict reading (ports, acceptance and vlibc only): all three to M8, the tutorial's sections
and the merge sort dropped, M4.5e2 ends after session 4.

**R2. BRiCk's license.** `plan.md` says BRiCk "has a compatible license". The research of 2026-12-04
(`internal/notes/references.md`) read it: most files are under the "BedRock Open-Source License" (LGPL-2.1 with an
AGPL-style network clause), two are AGPL-3.0-or-later, and its C++ semantics is mostly axioms. *Recommended:* treat it
as ideas only for M7's records, like VerCors; the plan's note now carries the assessment beside your sentence. No
soundness content.

**R3. `CLAUDE.md` loads `plan.md` into every session and every agent** (`Plan: @plan.md`). After the re-plan it is
37.8 KB (about 9,500 tokens per agent; it was 80 KB), and the Sonnet implementers never use the roadmap. *Options:*
(1, recommended) replace `@plan.md` with the plain path `plan.md`, so planners and orchestrators read it when their
protocol says and agents do not load it (one character to revert); (2) keep the import. No soundness content.

**For review only (no decision waiting):** the questions settled with the advisor in session 3 (506 to 544) and the
items of session 3's list that the re-plan routed (its 5: narrowings 536, 539, 541, 543; its 7: older internal errors,
now in `internal/notes/m4.8.md`; its 8: the lint's zero-form amount rule, `internal/notes/s9.md` under record 0067,
and the pages' arrows, fixed in session 4's pages step) — all in `internal/questions.md`.
