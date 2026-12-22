# Handoff after the planning of S16 (2026-12-22): three older holes go to one side session (questions 727, 763 and 671); next: S16 session 1

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**This file is `main`'s.** Two rows are live on branches of their own, each with its own handoff, neither merged:
**M4.6** (branch `m4.6`, worktree `.claude/worktrees/m4.6`: sessions 10 and 11; `git show m4.6:internal/handoff.md`)
and **M4.7** (branch `m4.7`, worktree `.claude/worktrees/m4.7`; `git show m4.7:internal/handoff.md`). What this file
held of M4.6 session 9 until the planning (its state, its steps, the questions 671 and 672 that session 10 then
settled) is in `internal/status.md`, `internal/questions.md` and `git show 119d3d93:internal/handoff.md`.

**S16** (planned 2026-12-22; `.claude/plans/s16-leak-receiver-lend.md`; one session, likely two) builds three fixes
older than the rows that found them, in three lanes that run at once:
- **A, question 727 (unsound today):** a caller that drops a block handed back by a function without a body, beside
  an `owning` parameter of the same type, is reported as verified. The dropped clause is kept on both sides (your
  answer 781): in the contract of a function without a body, and in the return rows of a function with one.
- **B, question 763 (fail closed):** a loop beside a structure pointer that may be null reports a false `permission`.
  S11's null test goes to the receiver disjointness; the Viper of about 122 programs changes.
- **C, question 671 (fail closed):** some wrong programs outside the suite end in the internal check instead of
  `permission`. Your (b), both halves (answer 780): the predicate half is built; the provable-alias half is designed
  with the advisor and built only if a static test is found, else parked.

**A session that merges `main` expects exactly these older programs to change their Viper for S11:**
`internal/pending/s11/s1/va-list.txt` (38), `vb-list.txt` (52), and the self-test cases of `va-selftest.txt` and
`vb-selftest.txt`. S16's close adds its own lists.

## 1. State

- **Git.** `main` = `119d3d93` (S11 and your answers; pushed) + the planning's commit (documents only; **not
  pushed**). The branch `s16` and its worktree `.claude/worktrees/s16` are made from that commit: no submodules and
  no build there yet. `m4.6` (`72ca8497` at the planning, its session 11 running, uncommitted files in its worktree)
  and `m4.7` (`d38b89dc`, with the worktrees `m4.7-edg` and `m4.7-fork`) were not touched.
- **The full check.** None by the planning (no code). The last on `main`'s code: S11's at `b9c66632`, red only on
  seven Silicon timeouts under the box's load, which passed when run alone (`internal/status.md`, "S11, session 1").
- **CI.** The run of your push of `119d3d93` was not read by the planning: S16's first step.
- **Pins:** EDG `f6ef17b29e`, Silicon `6b540aa45e`, vlibc `3e4d20f`: unchanged.
- **Machines.** The planning built nothing, ran no verifier and no test, and used no other machine. It ran one
  read-only agent (the cold read) and left no process. The main checkout's `build/` is of 2026-12-06: stale, not
  used.
- **What the planning left:** the plan; `internal/pending/s16/planning/cold-read.md`; `internal/questions.md`, "The
  planning of S16" (780 to 785); the status entry; `plan.md`'s row 10.

## 2. Owner steps

1. **Start S16:** `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16 && claude --agent orchestrator
   --model opus --effort xhigh`, first message `S16, session 1, from Step 0
   (.claude/plans/s16-leak-receiver-lend.md)`.
2. **Tell M4.7's session its question numbers:** S11 took 750 to 772 and S16 takes 780 to 799, so M4.7 goes on from
   800 once it passes 749. It reads nothing of `main` before its Merge M.
3. **Review** `internal/questions.md`, "The planning of S16": 782 to 785 were settled by the planner (lane B's null
   test at all 122 programs, not narrowed to the 9; three lanes at once; the base is `main`; lane C's alias half has
   one candidate, and a mapped row at the return waits for you).
4. **Push `main`** when you like (the planning's commit holds documents only).
5. **The merges of `m4.6` and `m4.7` into `main`** are their own handoffs' steps. If `main` moves while S16 runs, S16
   merges it before its full check (the plan's §0, "Merge M").
6. **When you like, a side session: the parallel lint** (your request of 2026-12-19; `git show
   119d3d93:internal/handoff.md`, §3, last item, and M4.6's handoff).

## 3. The next session's first steps (S16 session 1)

- **Read** the plan (all of it), this file (§4 binds), and the record items the plan's §0 lists (about 85 KB in all).
- **CI first:** the run of the push of `119d3d93`.
- **Who else is live:** `pgrep -af 'agent orchestrator'` with each `/proc/<pid>/cwd`; the plan's §0 gives the shares
  of the machine by it. **Never `cd` into another session's worktree.**
- **Step 0** (the plan's §3): edg-backend's bootstrap, baseline and frozen binaries (the base, and `3ed5d389^` for
  table T-C1) while the three il-analysts read for tables T-A, T-B, T-C1 and T-C2; then Commit R (records 0055 item
  3 and 0065 item 19d, the advisor first), the three lane worktrees from it, and the lanes.
- **Lane A first** on every shared resource: it is the unsound one. **Lane C's code only behind its gate** (its
  tables settled by hour 4.5, no compaction); otherwise it is session 2.
- **The tools** of `internal/pending/s11/s1/tools/` and `internal/pending/m4.6/s9/tools/` name other worktrees:
  copies with this worktree's paths, never the originals.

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
  mutation lane keeps its Viper in a private `--vpr-dir`. **Run every lint with `CERASTES_JOBS=1`.** **No-Silicon
  probes go through the regeneration hook** (`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py`).
  If the desktop dies, resume with `--resume`. **The owner's rule (2026-12-16): "if you kill a run make sure that you
  cleanup everything"**: after any stopped or timed-out run, check `ps` for its z3/java and kill the process group; run
  direct Silicon under `setsid` or GNU `timeout`; budget by memory too (about five `strcmp`-heavy runs at once on 29
  GB). The watchdog in `internal/pending/m4.6/s3/` (`watchdog.sh`) kills orphaned provers: start one per session
  (its argument is its life in seconds: a session that spans days restarts it; session 9's ended unnoticed),
  stop it at the close.
- **Pre-approved** (owner): a session may retire or re-expect exactly the rejection pins its plan lists (its "Flips"),
  and no others; a pin whose construct stays rejected keeps its `expect:` line. A new test's `expect:` line may be
  corrected after its first run, each listed in the status entry (question 160).
- **The ensemble:** the orchestrator (Opus at `xhigh`), the soundness-auditor (Fable at `xhigh`, a fresh instance per
  round), Sonnet agents with disjoint files (edg-backend: `src/backend`, `src/driver`, build, `internal/encoding.md`,
  `internal/il-inventory.md`; il-analyst: `src/vir`, `src/viper`, one holder of `lower.cpp` per worktree; test-mutator:
  `tests/`, the doc examples, the harness, `scripts/viper_mutate.py`; the lint-owner, a test-mutator instance: the
  lint). Only the orchestrator calls the advisor. Agents write reports to `build/<session>/<role>-report-<n>.md` too.
  Replace an agent at about 350k tokens of context, from its state file; brief a fresh instance per phase of a large
  part. Auditors cannot write files: they write their report to a scratch file and hand back its path, the verdict and
  the blocking list. **Give each pin set to one agent** (session 5 asked two test-mutators for the same re-read pins and
  got an exact duplicate).
- **Questions:** the advisor first; a question that blocks a commit or a part goes to the owner the moment it blocks;
  the rest at the close, each in full: whether it is fail closed or unsound first, the facts, every option with its
  consequence, a recommended default. **Never the question dialog (`AskUserQuestion`): it blocks the whole session
  until answered** (session 7 lost seven hours to one at 05:43Z while the owner slept). Always, present or away: a push
  notification, the question in text in the session, a 15-minute background timer (`sleep 900` with
  `run_in_background`), work on meanwhile; at the timer, build the recommended fail-closed answer and log it (the owner,
  2026-12-19: "I still like the push notifications ... I just want them to expire after 15 minutes").
- **Tests:** on this workstation or the box, whichever is faster; the plan lists every run; `check.sh` once, after the
  last code change; the box has no job cap from 21:00 to 05:00 UTC (24 jobs outside it) and is shared with others'
  CI (its load reached 1,300 on 2026-12-17/18 and 1,500 to 2,600 on 2026-12-19 from 29 drone containers: choose the
  machine by load, not cores; check `uptime` and `free -g` first; the owner, 2026-12-18: in the uncapped window use as
  many jobs as memory allows, not just 24, always under `docker run --init --memory <n>g`: S11 filled the box once; 2026-12-19: more than 24 at the weekend if the load is low; session 6 ran 80 of 172 cores (251 GB) and three `strcmp`
  long-tier runs passed 900 s, though they finish within 459 s on a quiet machine and session 5's check at 48 jobs was
  green: the cause is not confirmed; their limit is now 1800 s); the recipe:
  `internal/pending/m4.6/s6/briefings/full-check.md` (a bundle into the session's own lane, never another's; `docker run -d
  --init`, `scripts/bootstrap.sh --build-only`, then `CERASTES_LONG=1 scripts/check.sh`);
  clean up wherever it ran.
- **The EDG fork:** edited only in a worktree of `~/Documents/compiler` (the clone's own checkout is the owner's); a
  build against it with `CERASTES_EDG_SRC` only in a cerastes worktree of its own; the EDG suites on the box by
  `internal/notes/side-sessions.md` lines 59 to 125, never beside a box full check; never rebase or force-push; the
  upstream merge is M5b's (question 579); the owner pushes. An EDG change in a side session is a stop.
- **vlibc:** edited only in its working clone `/home/mborland/Documents/cerastes/vlibc`, by one owner at a time; a
  build against an unpinned vlibc with `CERASTES_VLIBC_SRC` only in a cerastes worktree of its own; commits local and
  without attribution; the owner pushes vlibc before a cerastes commit that pins it (`scripts/vlibc_tree.py check`).
- **Audits and commits by snapshot** (`internal/notes/process.md`): each item's snapshot cut through a temporary
  index, its audit on an audit worktree (`git worktree add --detach`, `third_party/*` and `build/edg`, `build/tools`
  symlinked to the main worktree's, the frozen binaries and a `build/env.sh` pointing at them). A lint audit's oracle
  is the base lint. Audits first, the mutation lane after. A cut script builds the commit object, the assembled tree is
  checked in a detached checkout (`scripts/format.sh --check`, `run_tests.py --check-headers`), then it lands.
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

`internal/notes/m8.md` (its last blocks, "From S11" the newest), `internal/notes/s14.md`, `s15.md`, `m4.8.md`,
`s12.md`, `s13.md`, `s9.md`, `m5.md`, `m4.5f3.md`. M4.6's "Not built" list with its homes is record 0075's; what
M4.6's sessions 10 and 11 and M4.7 carry is in their branches' handoffs. On `main`'s code:
- **S16's three** (above): 727 unsound; 763 and 671 fail closed.
- **Unsound in principle, stated:** two files can hold one `static` structure (question 726, found by M4.7: the page
  is M4.7 session 3's, the fix M6's contract manifest); a program's own text that reads a configuration macro
  (question 667: built on the branch `m4.6`, not in `main` yet).
- **Rule P's homes** (fail closed, M8): a `pure` application mapped to its callee's atoms; the stated forms `n >= 1`
  and `owns(**pp)`; an ordering stated by atoms; a designation through a loaded pointer whose links are tied.
- **Question 668's listed limits** (exit 3, fail closed; record 0075 item 9): a pointer-local copy that is assigned,
  has its address taken or is copied again; a place through a loaded or global pointer; a structure with an array
  member lent whole; an owned range lent to a `reads_range` callee beside another read of the field; a
  `cerastes_live` site; a callee that keeps a read cell (S16's lane C narrows this one); two places lent in one call
  with no group; a slow wrong `strcpy` pair.
- **S11's false alarms left with M8** (`internal/notes/m8.md`, "From S11"; the first bullet is S16's lane B).
- **The lint** (lint layer only; `internal/notes/m4.8.md`): Audit QL2's D1, D2, N1; two parked tests; the grouping
  pass (your answer 659); the read chains' range arms and the `offset_of == 0` terms (S11).
- **Part M:** `argv[i]` outside `main` fails `lifetime`; the argument strings are not modelled (581).
- **The checker crashes** on an `ensures` nested about 205 levels deep in an ordinary function.

## 6. Process notes

`internal/notes/process.md`. From this planning: [`main`'s handoff can list questions that an unmerged branch has
already settled (671 and 672 here): before planning on a handoff's §8, read `internal/questions.md` of every live
branch]; [a `cd` into another worktree in one Bash call moves the whole session there: `git -C` and absolute paths
only]; [the cold read found the one unsound point of the plan (a clause kept for a declaration that no body
proves): ask every rule that hands a caller something "who proved it, in the other file?"].

## 7. Acceptance

S16's, by its plan's §7: Commit R; Commit 1 (lane A: the leak reported, the body's side proved, V-A exact, Audit A
passed); Commit 2 (lane B: the pinned false alarm verifies, V-B exact, the Memory page without the limit, Audit B
passed); Commit 3 in this session or the next (lane C); the full check green once after the last code change; the
notes for M4.7's merge; the cleanup on every machine; the status entry (60 lines at most) and this file (250 lines
at most).

## 8. Questions for the owner

None is open. The planning's two were answered in its dialog (780: question 671 is (b), both halves; 781: lane A
builds both sides); `internal/questions.md`, "The planning of S16", has them with your answers of 2026-12-22 to 671,
672, 727 and 763.
