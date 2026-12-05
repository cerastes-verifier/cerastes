# Handoff after M4.5e2 session 4 (2026-12-04) — M4.5e2 session 5 is next

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**The next session is M4.5e2 session 5,** an execution session, from `.claude/plans/m4-5e2-remaining.md` §3 (H1
narrowed, the merge sort, the row's close). Session 4's entry in `internal/status.md` says what it did.

## 1. State

- **Git.** The branch `m4.5e2-s3` holds session 4's seventeen commits on top of `main` (`38c070b4`): NOT PUSHED and
  not yet in `main` (owner step 1). The worktree `.claude/worktrees/m4.5e2-s3` is clean.
- **Built and committed in M4.5e2:** Parts A and B (session 1), X (session 2), C (session 3, committed in session 4),
  and in session 4: Flips X2, Part D narrowed (D2 needs no rule; D3 is `cerastes_old(a[k])` in a loop invariant's
  quantifier), the insertion sort and the quicksort, the Silicon mutation check (`scripts/viper_mutate.py`, record
  0067 items 2, 8 to 10, 16) and six new G gates of the Viper lint (record 0067 item 15).
- **The row freeze of record 0067 is built and PARKED, not in effect** (item 14): `refs/tmp/e2-s4-frz4` holds it
  (`scripts/lint_viper.py`, `scripts/test_lint_viper.py`, `scripts/testdata/freeze/`), BASED ON `a62e9a36`: it lacks
  the two gates of `04d141dd`, so it lands by re-applying its diff (`git diff a62e9a36 refs/tmp/e2-s4-frz4`) onto HEAD,
  never by checking its files out. `check.sh` still refuses
  on every lint finding. **For session 5:** H1's new Viper shapes may be refused by the row rules; record 0067 item 5's
  "do not freeze" branch applies (a lint-owner lane writes the admissions) unless the owner answers Q4 otherwise.
- **The full check:** green on the box at `43a7754f` (`CERASTES_LONG=1`, 48 jobs, about one hour): 19,690 passed,
  0 failed, 12 skipped; the VIR self-test's 4,111 cases passed.
- **No wrong program that verifies is known** after session 4's ten audit reads.
- **Left for session 5:** spike S53, then H1 (record 0065 items 16 to 19 as narrowed: `malloc(n * sizeof(int))`,
  `free` of the n-slot block, loops over it, in one function), the merge sort, and the row's close (record 0065
  accepted for the items built, M8 for the rest; `plan.md`'s row done).
- **Baselines for session 5** (worktree `m4.5e2-s3`): `build/m4.5e2/s4/final/regen` (8,188 entries) and
  `build/m4.5e2/s4/final/vir` (4,111 cases) are the tree at `d607559b`, session 4's last commit (regenerated after the
  insertion sort's move to `tests/long/`).
- **EDG** pins `f0ed5525af` of `cerastes-verifier/edg-compiler` (record 0066), unchanged; **vlibc** `6e41fbe`,
  **vlibm** `1e6982e` unchanged.
- **This workstation:** worktree `m4.5e2-s3` kept (session 5 continues there). Removed: `m4.5e2-s3-local` and
  `m4.5e2-audit`. Two older worktrees with uncommitted changes are the owner's to inspect (`m4.5e1e2c-e`, `m4.5e1e2b`).
  The box: the lane `~/cerastes-e1e2/base` is kept (built, at `43a7754f`) for session 5's full check; no container
  runs; the other lanes were removed.
- **M4.5e2 sessions used: 4 of 5** (estimate 5, likely 6).

## 2. Owner steps

1. **Review session 4's commits and push:** `git -C /home/mborland/Documents/cerastes/cerastes merge --ff-only m4.5e2-s3`,
   then `git -C /home/mborland/Documents/cerastes/cerastes push origin main` (nothing new in the EDG fork).
2. **Answer §8 if you wish** (each question has a default that session 5 takes).
3. **The Windows side branch (record 0068), independent of session 5:** PR #42 (branch `windows-mingw64`). Its
   `check (windows-mingw64)` job runs on every event since `508ebb13` (the profile is at `every`; record 0068 item 4).
   Merge the PR when its checks are green. Then fast-forward local `main` and `m4.5e2-s3` to it before step 4.
4. **Start session 5** (check first that `git -C .claude/worktrees/m4.5e2-s3 rev-parse HEAD` equals `main` after step 1):
   `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3 && claude --agent orchestrator --model opus --effort xhigh`,
   first message `M4.5e2, session 5, from H1 (.claude/plans/m4-5e2-remaining.md)`.

## 3. Notes for later sessions

In `internal/notes/<session>.md` (`internal/notes/README.md` has the table). Session 5 reads
`internal/notes/m4.5e2.md`'s block "From M4.5e2 session 4" (the baselines, the HEAD-lint method, the mutation check
at a part's end, commits from snapshots, the encoder texts that still name M4.5e2).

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
  (`lockf` does not exist on this workstation; session 5 continues in the worktree `m4.5e2-s3`).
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

None blocks session 5; each has a default that session 5 takes if you do not answer. All are fail closed: none can
make a wrong program verify.

**Q1. The lint freeze: are the `requires` rows of a method with a body gates or warnings?** (Record 0067 item 12;
audit A3's finding 7.) Under the freeze, a row rule's finding prints as a warning (it no longer fails `check.sh`) only
in an `ensures` or a body statement of a method with a body. A3 found that a `requires` row is assumed inside the body
and checked only where the same file holds a call, and in a sample over half of such methods have no caller in their
file; so a dropped `requires` row would be caught neither by Silicon nor, once frozen, by the lint. *Options:* (1,
default) keep every `requires` finding a refusal, as built: the freeze then covers fewer rows; (2) let `requires` rows
of a method that has a caller in its file be warnings too: more of the lint's false alarms go away, at the cost of a
gate where no caller checks the row.

Follow default

**Q2. Record 0067's premise, measured.** The record froze the row rules behind a Silicon mutation check. Session 4
measured: about 85 % of mutants survive per test (most rows a test does not target); a full run over the corpus takes
8 to 15 hours; the "new group" bookkeeping does not converge (shapes are per program, duplicate rows shadow each
other, twins bring new groups), so the session replaced it with "each row a part adds is shown exercised"
(record 0067 item 16). The freeze as built is narrower than approved (positions, G helpers, `exhale` and the lexical
gate stay refusals). *Options:* (1, default) keep the freeze and the mutation check as now; S9 stays unplanned;
(2) plan S9 as "retire the row rules the mutation check covers"; (3) return to the lint as a full gate (no freeze).

Follow default

**Q4. How the row freeze lands.** The freeze is built and parked (record 0067 item 14). Its four re-reads found no G
finding made a warning by the freeze itself, but each found another lexical route by which a Viper file the encoder
does not write passes the lint while Silicon reads an unchecked assumption (six routes, each now refused); in three of
the four the unfrozen lint still refused the repro through a row rule while the frozen one only warned. The lint reads
text, Silicon reads tokens. *Options:* (1, default) build a token-level check on Silicon's own parser (the parsed
program, not the text) before the freeze lands; planned by the next planning session (S9 or its own short session);
session 5 keeps the lint as a gate and a lint-owner lane for H1's shapes; (2) land the parked freeze now, with the
six gates, and keep patching routes as they are found; (3) drop the freeze.

Follow default

**Q3. Spike S55's threshold rests on the mutation tool's JVM flags** (`-XX:TieredStopAtLevel=1 -XX:+UseSerialGC`;
the same verdicts on 24 mutants): 54.6 minutes projected with them, 118 without (the sampled branch). *Default:*
accept the reading (ADOPT); the sampled branch would change only how many mutants run per part.

ADOPT

**Q5. Windows beyond the checkout (record 0068 item 7; a side session of 2026-12-04, branch `windows-mingw64`).**
Fail closed today: `bootstrap.sh` refuses Windows, so cerastes neither builds nor verifies there, and nothing can verify
wrongly. No session is planned; M8's platform entry is the home. Stage 1 is built: clones work under MSYS2's MINGW64
and Git Bash (the 16 AppleDouble `._*` files are gone, `.gitattributes` keeps LF), `scripts/check_paths.py` in
`check.sh`'s lint refuses Windows-invalid and case-colliding paths on every platform, and CI's `check-windows` job checks
a real Git for Windows checkout and parses the scripts with MSYS2's bash (at `every` from PR #42, see
§2). *Options:* (1, default) stop at stage 1: Windows building stays an M8 entry, MinGW64 beside MSVC; (2) plan stage 2
as its own side session: build cerastes under MINGW64 (an EDG MinGW configuration in the fork, a Windows process
layer for the driver's `posix_spawn`/`waitpid` code in `src/driver/silicon.cpp`, a `MINGW64_NT` branch of
`bootstrap.sh` with Windows pins of Z3, clang-format, sbt and JDK 17, MSYS2 path conversion); soundness is
unchanged, it is rehearsed by cross-compiling in a container and proved only by a dispatch; (3) plan stages 2 and 3
(the tests as well): stage 3 is a soundness question, since MinGW's target is LLP64 (32-bit `long`, 16-bit unsigned
`wchar_t`) under mingw-w64's headers while the encoder's integer facts are LP64; it needs a record that either reads
the target's sizes (an encoder change with its own audit) or refuses an LLP64 target (fail closed), and a third
reference or exclusions for every expectation that depends on the system headers.

**For review only (no decision waiting):** questions Q-s4-1 to Q-s4-13 settled in session 4
(`internal/questions.md`, the block "M4.5e2 session 4"); the pinned false alarms that session 4 added for M8 (the cast
form of F1; D3's entry reads owned only through a cell or a loaded pointer; a walking pointer placed only by an
ordering), in `internal/notes/m8.md`; the six lexical routes the freeze's re-reads found and the gates that now refuse them (record 0067 item 15: the class
stays open, Q4); `scripts/lintcmp.py` and `scripts/lint_mutate.py` still read `.vpr` files with newline translation
(not the gate; `internal/notes/s9.md`).
