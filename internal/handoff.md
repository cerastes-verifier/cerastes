# Handoff after M4.5e2 session 5 (2026-12-05) — the row M4.5e2 is closed; the next session is the planning session of M4.5f1

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**The next session is a planning session for M4.5f1 Predicates** (`plan.md`, M4, "The order of what is left", row 1
now), which also plans the token-level check of the Viper lint that the owner chose in session 4's Q4 (default
option 1: a check on Silicon's own parser before record 0067's row freeze lands; S9 or a short session of its own).
Session 5's entry in `internal/status.md` says what it did.

## 1. State

- **Git.** The branch `m4.5e2-s3` holds session 5's commits on top of `main` (`13720dfe`): H1 `6c2790b9`, the merge
  sort `fc238077`, the audit's fixes `cd1f5221` and the close-out commit. NOT PUSHED and not yet in `main` (owner step
  1). The worktree `.claude/worktrees/m4.5e2-s3` is clean.
- **M4.5e2 is closed** (record 0065 accepted for the items built; M8 for the rest, item 1 as amended). Built over five
  sessions: Parts A and B (pointer arithmetic, differences, orderings and updates in code), X and X2 (question 343's
  explicit row), C (pointer arithmetic in annotations), D narrowed (a walking local, `cerastes_old(a[k])` in a loop
  invariant's quantifier), H1 narrowed (session 5: `(T *)malloc(n * sizeof(T))` for the eight standard integer
  types, `free` of the whole block, loops over it, in one function), and three sortedness-only sorts (insertion sort,
  quicksort, merge sort with a heap temporary; question 462). Record 0067's Silicon mutation check
  (`scripts/viper_mutate.py`) and the lint's lexical gates are in; the lint stays a full gate.
- **The row freeze of record 0067 is built and PARKED, not in effect** (item 14): `refs/tmp/e2-s4-frz4`, BASED ON
  `a62e9a36` (it lacks the two gates of `04d141dd` and session 5's admissions): it lands, if ever, by re-applying its
  diff (`git diff a62e9a36 refs/tmp/e2-s4-frz4`) onto HEAD, never by checking its files out. The owner's Q4 answer
  (session 4, "Follow default") puts a token-level check first.
- **The full check: GREEN** on the x86-64 box at `cd1f5221` (`CERASTES_LONG=1 scripts/check.sh`, 24 jobs, 2026-12-05
  07:33 to 09:56 UTC): 19,951 tests passed, 0 failed, 12 skipped; the VIR self-test 4,166; the long tier ran. The
  close-out commit changes documents only, plus two new tests (`tests/memory/heap_array_walk_pointer.c` and its twin
  `tests/memory/negative/heap_array_walk_pointer_past_end.c`), which ran alone and passed, with the lint clean on their
  Viper; they are not in that run.
- **No wrong program that verifies is known** after session 5's audit round H1 (91 probe files) and its re-read.
- **Pinned false alarms added for M8** (fail closed; `internal/notes/m8.md`, "Added by M4.5e2 session 5"): a pointer
  into a heap structure's `int` member loses its loop place in a unit that allocates `int` arrays (audit H1 issue 2;
  workaround: name the structure pointer in the loop); the T1 and T2 rows of a heap array stand behind the liveness
  rows (never the first error).
- **EDG** pins `f0ed5525af` of `cerastes-verifier/edg-compiler` (record 0066), unchanged; **vlibc** `6e41fbe`,
  **vlibm** `1e6982e` unchanged.
- **Machines.** This workstation: no container or process of the session left; kept the worktree (its
  `build/m4.5e2/s5/` holds the state log, the agents' reports and the full check's log, 2.5 MB; its `build/m4.5e2/`
  also holds sessions 1 to 4's scratch, about 1.3 GB, which goes with the worktree) and `refs/tmp/e2-s4-frz4` (the
  parked freeze). The box `clang4.cpp.al`: no container or process of the session left, no zombies; kept the lane
  `~/cerastes-e1e2/base` (detached at `cd1f5221`, 12 GB with its build) so that the next execution session's full
  check can start from it (move it with a bundle of the new commits).
- **M4.5e2 sessions used: 5 of 5** (estimate 5, likely 6).

## 2. Owner steps

1. **Review session 5's commits and push:** `git -C /home/mborland/Documents/cerastes/cerastes merge --ff-only m4.5e2-s3`,
   then `git -C /home/mborland/Documents/cerastes/cerastes push origin main` (nothing new in the EDG fork).
2. **The worktree `.claude/worktrees/m4.5e2-s3`** (sessions 3 to 5) is no longer needed once step 1 is done; it holds
   only build outputs. Remove it when you wish (`git worktree remove --force .claude/worktrees/m4.5e2-s3` from the main
   checkout); the parked freeze stays in `refs/tmp/e2-s4-frz4`.
3. **Answer §8 if you wish** (each question has a default that the next session takes).
4. **Start the planning session of M4.5f1** (`plan.md`, "Session protocol": planning).

## 3. Notes for later sessions

In `internal/notes/<session>.md` (`internal/notes/README.md` has the table). M4.5e2's notes are closed
(`internal/notes/m4.5e2.md`); what later rows need from them is in `internal/notes/m8.md` (the forms sent to M8 and
the pinned false alarms), `internal/notes/m4.8.md` and `internal/notes/s9.md` (the lint).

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
  (with a lint-owner lane while the row rules stay a gate: record 0067 item 5)). Only the orchestrator calls the advisor. Every agent
  writes its reports to `build/<session>/<role>-report-<n>.md` too.
- **Questions:** the advisor first; a question that blocks a commit or a part goes to the owner the moment it blocks
  (the question dialog, a push notification first when the owner may be away); the rest at the close, each in full:
  whether it is fail closed or unsound first, the facts, every option with its consequence, a recommended default.
  Settled questions are appended to `internal/questions.md`.
- **Tests:** on this workstation or the box, whichever is faster; the plan lists every run; `check.sh` once, after the
  last code change, with the default `TMPDIR`; if its only failures are new timeouts and the fix only adjusts those
  tests' limits, run just those tests and be done, never a second full check (owner, 2026-12-04); before it, choose the fastest way to
  run the whole suite (the box at no job cap between 21:00 and 05:00 UTC beats this workstation's default 8 jobs, about
  5 hours) and clean up wherever it ran (owner, 2026-12-04; the recipe is the memory note `fastest-full-check`); a baseline (`scripts/regen_vpr.py` and the VIR self-test) before any change to `src/`, and
  `scripts/vprdiff.py` against it after each item.
- **Worktrees and builds:** each session works in its own worktree (`.claude/worktrees/<session>`, submodules cloned
  with `--reference` to the main checkout's stores, then `silver` inside Silicon, then `scripts/bootstrap.sh`), never
  builds in the main checkout, and serializes builds with `flock build/<session>/build.lock cmake --build build/cmake`
  (`lockf` does not exist on this workstation).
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

## 8. Questions for the owner

None blocks the next session; each has a default that the next session takes if you do not answer. **Both are fail
closed: none can make a wrong program verify.**

**Q1. A false alarm pinned in H1: a pointer into a heap structure's `int` member, in a unit that allocates `int`
arrays.** (Audit round H1, issue 2; record 0065's "As built (session 5, the audit's fix batch)".) In a translation unit
that allocates an array of `int` anywhere, a loop over a pointer to an `int` that is not the start of an allocation the
function holds (`int *r = &s->count;` with `s` a structure on the heap) loses the object `r` points to unless the loop
also names `s`, so a correct program is reported (`permission`). The same function verifies in a unit without an `int`
array. Pinned by `tests/memory/negative/heap_array_loop_struct_member_ptr_unit.c`; the workaround is on the memory page.
*Options:* (1, default) keep it pinned with M8 as its home; (2) fix it in a short session before M4.8 (a second place
for such pointers, today's one-cell place under the negated token guard: new semantics, a full audit round).

Fix this before M4.8.

**Q2. Silicon's time on the merge sort's twins moved by a factor of five on whitespace alone** (the leak twin: 81 s to
431 s in C23 on the same program with one blank line moved; `tests/memory/negative/merge_sort_array_{wrong,flip,leak}.c`
take 70 to 86 s alone in C23 and stay in the regular tier, as session 4's insertion-sort twin does; all three passed
in both modes in session 5's full check). *Options:* (1,
default) keep them in the regular tier; a full check that times them out moves them to `tests/long/` under your
timeout rule; (2) move all three to `tests/long/` now (they then run only nightly and with `CERASTES_LONG=1`).

Move them to long tests

**For review only (no decision waiting):** questions Q-s5-1 to Q-s5-10 settled in session 5 (`internal/questions.md`,
the block "M4.5e2 session 5"); the expectation corrections of new tests (`internal/pending/m4.5e2/s5/expect-corrections.md`;
one self-test case's expected rejection fragment, `src/viper/selftest_cases43.inc:233`, changed with its message when the
text's home moved from M4.5e2 to M8); the pinned false alarms and limits added for M8 (`internal/notes/m8.md`, "Added by
M4.5e2 session 5"); the lint notes not taken (`internal/notes/s9.md`, the session-5 block).
