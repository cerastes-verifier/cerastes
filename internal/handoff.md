# Handoff after M4.5f5 session 4 (2026-12-10) — the row M4.5f5 is done (record 0073 accepted); the next session is the planning of M4.5f3

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**M4.5f5 (Owning trees and mutual cycles; plan `.claude/plans/m4-5f5-owning-trees-and-mutual-cycles.md`, record 0073)
is done in four sessions, the plan's "four, likely five".** Session 4 committed Part D (Commit 6, `d71dc7db`): the
three consumer programs as tests (a binary search tree, folders that own items that own folders, entries that own
records with shelves of entries), the tutorial chapter "A tree that owns its subtrees", the Memory, Annotations,
Verifying and Error messages pages, and small text and guard fixes in `src/` proved behaviour-neutral. Record 0073 is
accepted with its "As built" section; `plan.md`'s rows say done. The next row is M4.5f3 (Lemmas and ghost sequences),
which needs its planning session first.

## 1. State

- **Git.** Branch `m4.5f5` (worktree `.claude/worktrees/m4.5f5`) = `main` at session 4's start (`007d2482`) plus
  `d71dc7db` (Commit 6) and the close-out commit. **Not on `main`, not pushed** (§2 step 1).
- **Built in the row:** record 0073 items 1 to 16 as amended (its "As built" lists every commit). Not built, each
  refused at its C line with its home (M4.6, M4.8, M8): record 0073 "Not built"; listed limits, each pinned as it
  behaves: record 0073 "Listed limits"; what M4.5f3 inherits: `internal/notes/m4.5f.md`, "What the row leaves M4.5f3".
- **The full check:** green on the box (long tier, `d71dc7db`, 2026-12-10). Tests: 23,369 passed, 0 failed, 12 skipped.
  VIR self-test: 4,332 passed. Lint: 9,974 files clean. Docs: 0 problems. The status entry has the details.
- **No wrong program that verifies is known.** Open and NOT fail closed, older than this row, about the Viper lint and
  not a C program: the plain-contract permission hole (home S9, the owner's; `internal/notes/s9.md`).
- **EDG** pins `f0ed5525af`, unchanged. **vlibc** `1636715`, **vlibm** `1e6982e`, unchanged.
- **Machines.** The box's lane `~/cerastes-e1e2/base` is at `d71dc7db` with its build (an older row's lane, kept for the
  next full check); no container of this row runs. The workstation's `refs/tmp/e2-s4-frz4` and `refs/tmp/f1-s1-freeze`
  are older rows', kept.

## 2. Owner steps

1. **Merge the row:** `git -C /home/mborland/Documents/cerastes/cerastes merge --ff-only m4.5f5` on `main` (`main` has not
   moved since session 4 started: a fast-forward), then push `main` when you want it on GitHub.
2. **Answer the question in §8** before or at the planning of M4.5f3 (fail closed; it names a home).
3. **Start the planning of M4.5f3** as a planning session (`plan.md`, "Session protocol"), from the main checkout or a
   new worktree; it reads `internal/notes/m4.5f.md` ("M4.5f3" and "What the row leaves M4.5f3") and
   `internal/notes/references.md` §8.
4. **Remove the worktree after that planning:** `git -C /home/mborland/Documents/cerastes/cerastes worktree remove
   .claude/worktrees/m4.5f5`. Its `build/` holds the build products and the session directories `build/m4.5f5/s1` to
   `s4` (the agents' reports, briefings and state logs, not committed); what a later session reads is committed under
   `internal/pending/m4.5f5/`. Keep `.claude/worktrees/m4.5f2` until the lint's freeze (S9).
5. **Review what this session settled without you:** `internal/questions.md`, the block "M4.5f5 session 4" (your answer
   Q-s4-1 is there too), and the status entry's deviations.

## 3. The next session's first steps

- **The planning of M4.5f3** (row 4 of `plan.md`'s order; `plan.md`'s table gains S13, "Deeper automatic folds", at
  that planning: `internal/notes/s13.md`). Its inputs: `internal/notes/m4.5f.md` (section "M4.5f3" with the owner's
  directions after the advisor meeting: a traversal that keeps its structure is written with Viper's magic wands, not
  with `lseg`; strings of unknown length by wands if a spike shows they work, else as the other Viper front ends do;
  ghost values in C++ syntax) and the section "What the row leaves M4.5f3" (a walk that keeps its list or tree in a
  loop; a recursive call on a subtree written or borrowed before it; a call into a recursion cycle from a loop; D5;
  the unmapped Silicon error at an instance measure, §8); record 0073 and its "As built"; the ports `reverse.c`,
  `sum_full.c`, `push_all.c`. Its planning names the consumers and sizes the row on this code.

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
  round), Sonnet agents with disjoint files (edg-backend: `src/backend`, `src/driver`, build, `internal/encoding.md`,
  `internal/il-inventory.md`; il-analyst: `src/vir`, `src/viper`, one holder of `lower.cpp` at a time; test-mutator:
  `tests/`, the doc examples, the harness, `scripts/viper_mutate.py`; the lint-owner, a test-mutator instance: the
  lint). Only the orchestrator calls the advisor. Agents write reports to `build/<session>/<role>-report-<n>.md` too.
  Replace an agent at about 350k tokens of context, from its state file.
- **Questions:** the advisor first; a question that blocks a commit or a part goes to the owner the moment it blocks
  (a push notification, then the dialog); the 15-minute rule above; the rest at the close, each in full: whether it
  is fail closed or unsound first, the facts, every option with its consequence, a recommended default.
- **Tests:** on this workstation or the box, whichever is faster; the plan lists every run; `check.sh` once, after the
  last code change; the box has no job cap from 21:00 to 05:00 UTC (24 jobs outside it); the recipe:
  `internal/pending/m4.5f5/s2/full-check.md` (a bundle into the lane `~/cerastes-e1e2/base`, `docker run -d --init`,
  `scripts/bootstrap.sh --build-only`, then `CERASTES_LONG=1 scripts/check.sh`); remove the lane's old
  `build/s<n>-check.log` first or judge by the exit file and the log's time (session 4 met an older row's log of the
  same name); before it, the session's new VIR self-test `lc` cases through `run_tests.py --expect-passed <n>`; clean
  up wherever it ran.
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

`internal/notes/m8.md` (the forms M4.5f5 sends there, by session), `internal/notes/m4.5f.md` (what M4.5f3 inherits),
`internal/notes/m4.6.md` (a string payload), `internal/notes/m4.8.md` (a site that covers a payload beside a link leaf),
`internal/notes/s12.md` (a `return` inside a loop), `internal/notes/s13.md` (deeper automatic folds),
`internal/notes/s9.md` (the lint's open admissions). Cosmetic, not taken by M4.5f5: a literal `NULL` argument's map text
reads "the whole allocation `NULL->rec` points to" (72 lines of existing maps; the row cannot fire); the lint's message
"a second nested instance (a tree) is not built (record 0070: M8)" now applies to a user's predicate only. The row's
records: `internal/pending/m4.5f5/` (planning, `s1` to `s4`: state logs, audits, briefings, reports).

## 6. Process notes

`internal/notes/process.md`. From session 4: classify a family of message texts by the guards that reach them before
rewording, and reword string-only; take every `console` block from the frozen binary's run, and match the prose to
what it prints (a message may name the result `r`, not the variable the code used); a backtick right after a double
quote breaks a code span (`check_doc_examples.py --html` catches it); regenerate and lint once more after the last
test files change, even when `src/` does not.

## 7. Acceptance

Each session's acceptance is in its plan; the results of finished sessions are in `internal/status.md`.

## 8. Questions for the owner

1. **An unmapped Silicon error at an instance measure** (Audit D of M4.5f5 session 4, should-fix 2). **Fail closed:**
   the program is never reported verified; the tool exits with status 3 (a tool failure) and the right error is
   printed too. **Facts:** a recursive call that passes, in the measured position, a tree that is not a subtree of the
   measured one while the measured node is open (`annotations/decreases_tree.c` with `tree_both(t->left, u)` written
   `tree_both(u, t->left)`) prints the correct `termination` at the call, and also "cerastes: error: Silicon reported
   an error that is not a known kind: Accessing predicate instance might fail ..." with no C line (invariant 7). The
   base before this session prints the same. Silicon's termination check reads the caller's measure, `PL_tree(t)`,
   which is open at the call; the map has no row for that reason at the measure's clause. Mapping it adds a row to the
   map of every function with an instance measure, which the row's plan made a stop. Reproducer:
   `internal/pending/m4.5f5/s4/probes/P3_both_swapped.c`. *Options:* (a) M4.5f3's planning takes it, with its measure
   work (recommended: the same check is where M4.5f3's other measure would change; a test becomes possible once it is
   mapped, exit 3 has none); (b) a short side session now (about an hour: the map row reported as `termination` at the
   call, every instance-measure map regenerated and audited); (c) M8. *Default if unanswered:* (a).
