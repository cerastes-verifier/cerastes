## M4.5e1e2, Part W — the type witness in the emitted Viper and the lint's proving tools (2026-12-01/02): three commits; the full check green on the box (18,577 tests passed, 0 failed); M4.5e1e2 is done; a PLANNING session for M4.5e2 is next; for the owner: six questions (438 to 443), and nine settled with the advisor while you were away (429 to 437)

**What a reader needs first.** The Viper that cerastes emits now names, on the head line of each method
built from a C function and on `program_start`'s, the structure type of every structure-pointer formal and result
and of every global or `static` local of structure type: `// cerastes:struct-types p_p__0=struct_0_S …` (record
0064 item 17, "The type witness"; question 405, approved by the owner as question 413). The comment adds no line,
so no position map moved, and the existing Viper of every test changed by that comment and nothing else (Flips
W, proved by byte identity after stripping it). The Viper lint reads each row group rooted at such a name under
the table of the type the head names, so a unit with two global arrays of structures of two element types lints
clean when its text is right, and question 405's mutants (a group stated at the other type's counts, entry
intact) are refused, **except** a structure global's group in `program_start` restated together with its own
length fact, which lints clean in one-type and two-type units alike (question 439). The lint's mutation battery and its corpus comparison are committed tools
(`scripts/lint_mutate.py`, `scripts/lintcmp.py`, each with a self-test that `check.sh` runs). The diagnostics that
named M4.5e2 for forms the re-plan sent elsewhere are re-pointed (the owner's answer to question 423; their own
commit). **Three audit readings (round LW, its re-audit LW2 and a third reading LW3) found no wrong program that
verifies and no internal error.** The third reading found no blocking item: it corrected the record's account of what pins the run of the
entry's type (a should-fix, text only, taken in the record; a test docstring that says the same goes to S9, because
the code was frozen for the full check by then). What they did find were verified programs that the new lint refused
although the lint before Part W accepted them (the way two structure types' tables are combined, question 433):
fixed twice, the second time by withdrawing the rule's clause that caused it. Three lint admissions remain, each
equal to the lint before Part W and pinned as a test: questions 439, 438 and 440 below. **Part W's stated proof
item "an entry dropped … is refused" is NOT met** for a unit with a row or matrix allocation of scalars at the
same member key (question 440). **M4.5e1e2 is done** (`plan.md`'s Done row); **a planning session for M4.5e2 is
next.**

Plan: `.claude/plans/m4-5e1e2f-arrays-of-structures.md` as amended on 2026-12-01 (Step 0, Part W with audit round
LW and Commit 1, the close-out). The owner's first message was "M4.5e1e2W". Record 0064 item 17 ("The type
witness", written before its code and amended before each lint change), accepted for the items built. Branch
`m4.5e1e2f-arrays-of-structures`, worktree `.claude/worktrees/m4.5e1e2f`. Session from 2026-12-01 16:25:55 UTC to
2026-12-02 03:17 UTC (10 hours 52 minutes). **Sessions used against planned for this row: one of one, at about 1.4 times the plan's
eight hours** (Step 0 planned 1 h, took 22 minutes; Part W planned 3.5 h, took about ten and a quarter hours (16:31 to the commits at 02:50, three of them a wait on one agent) including three audit
readings; the close-out planned 3 h). M4.5e1e2 as a whole took six execution sessions under its name (the first, the continuation's four, and Part W)
and three plannings.

**Before the branch, on local `main`:** `8a323319`, the owner's inline answers to the re-plan's questions 421 to
428 and to the merge, committed as written (the main checkout held them uncommitted; handoff §2 warns that an
auto-stash merge once dropped a section). Merged into the branch as `8ae0d0f2` (one conflict, in handoff §8's
last section; main's text taken, since it holds the answers). `8ae0d0f2` is the session's base.

**Done** (commits on `m4.5e1e2f-arrays-of-structures`, local, no Claude trailer):
- `352bd50c` **Commit 1**: the type witness (`src/vir/lower.cpp`, `lowered.h`, `src/viper/emit.cpp`), the 13
  self-test cases, the lint's reading of the witness, `scripts/lint_mutate.py` and `scripts/lintcmp.py` with their
  self-tests, `scripts/box_lane.sh`'s job counts, the six tests, the fixtures, record 0064 item 17,
  `internal/encoding.md` §6 and the developer guide. Its tree is the snapshot `refs/tmp/e1e2f-j5`.
- `2a7f2463` **Commit 2**: question 429, the re-pointed diagnostics (`src/backend/encode.cpp` 49 lines,
  `src/vir/check.cpp` 14). Its tree is `refs/tmp/e1e2f-j5q`.
- the closing commit: record 0064's status line, this entry, `internal/handoff.md`, `plan.md` (M4.5e1e2's Done row,
  M4.5e2 without a seam, S9's row), `internal/pending/m4.5e1e2f/` (the session's reports, briefings, state log,
  tools and the audit probes' sources).

**What was built, by size.** `src/`: `src/vir/lower.cpp` +59, `src/vir/lowered.h` +3, `src/viper/emit.cpp` +5
(the plan estimated 80 to 200 lines), and 13 VIR self-test cases `e1e2w_*` (`selftest_cases39.inc` +410,
`selftest.cpp` +2), two-type units among them. Question 429: 49 string literals in `src/backend/encode.cpp` and 14
in `src/vir/check.cpp`, one token each. `scripts/`: `lint_viper.py` +412/−31, `test_lint_viper.py` +618/−25, `lint_mutate.py` 578 and `lintcmp.py` 217 new with self-tests (433 and 154), `box_lane.sh` +265/−14 (the box
rule's job counts per lane and its window table), `check.sh` (the two new self-tests; `VIR_CASES_MIN` 3631 →
3644), `bootstrap.sh`; `scripts/testdata/`: 79 fixtures given an entry (46 and 7 taken from the regeneration, 26 by
hand and checked from source), 19 new fixtures (8 from the two-type self-test cases, 9 from the audit
rounds' probes and the shapes written for them, 2 others). Tests: six new files
(`tests/memory/lint_two_types_main.c` and `lint_two_types_atoms.c`, verified and `native-ok`; four error twins).
Docs: `internal/encoding.md` §6, the developer guide's `soundness.adoc` and `testing.adoc`; no user page describes
the lint's tags, so none changed (plan §12).

**Hours, by step** (times from `date -u`, in the state log `internal/pending/m4.5e1e2f/orchestrator-state.md`):
Step 0 16:26–16:48. The lowering 16:31–17:55 (il-analyst; the joined proof j1 at 17:48; the six tests' first run
17:49–17:54). The lint 16:31–21:09 (lint-owner-1 to its 450k-token replacement at 17:44, lint-owner-2 until
21:09; nothing else could move from 17:56 to 21:08). The box's window opened at 21:09:29. Audit LW 21:29–22:53 on
the joined tree; the fixes 22:59–23:50; the re-audit LW2 23:52–00:40; the preflight 23:55–00:13 (and the harness
self-test, 16 minutes); the second fix 00:47–01:54; LW3 01:57–02:46; the full check 02:01:34–03:15;
the close-out from 02:02.

**Runs** (plan section 4's budget; the capped table until 21:09 UTC, the window's after):
- Step 0: the baseline (regeneration and VIR self-test output at the base), R1 and R3 on frozen binaries, the
  lint's corpora.
- Each lowering snapshot's proof (il-analyst, lane `il`: 3644 lowering cases, 586 rejection cases, 0 errors at
  il04); the joined proof on j1 and again on j2 (edg-backend, lane `work`): **the regeneration of every test's
  Viper and the VIR self-test output differ from the baseline only by the witness comment** (1437 regenerated and
  726 VIR files witness-only, 0 other; every `.map` identical); `rejections.py --base` identical.
- The six new tests once, timed (lane `work`, 17:49–17:54): five passed (24 to 53 s);
  `lint_two_types_atoms_call.c` ran past 120 s in c23 and was withdrawn undecided (question 435); its replacement
  `lint_two_types_atoms_one_call.c` passed in both modes in 43 s (21:19).
- The lint: at each snapshot (lint34, lint39, lint42, lint47) its self-tests, `lintcmp.py` against the base lint
  over the joined tree's regenerated and VIR files (j1's, then j2's: 7,643 and 3,644 files; **0 real files newly
  refused** each time; newly clean only the
  80 lines of the two-type global units) and over the twelve kept audit corpora (0 newly clean), `lint_mutate.py
  --base` (**0 regressions** in every class; `program_start` count-restated 0 of 238 and `ensures false` 0 of 430, each
  restating one row group at a time, so they do not cover question 439's consistent restatement),
  the plain lint (0 problems on 11,287 files). Phase B on lint47 reproduced every figure of the phase B before it
  line for line.
- Question 429 on its trial tree (lane `work`): the regeneration (7,643 files) and the VIR output (3,644 files)
  identical to the tree without it; `rejections.py --base` identical (2,720 runs).
- The preflight (23:55–00:13, on j3q, whose `src/` and `tests/` equal the final tree's): `format.sh --check`,
  `py_compile`, shellcheck, `VIR_CASES_MIN`, the EDG configuration, the walker oracle, the docs build and
  `check_doc_examples.py` (source and `--html`), `--check-headers`, `mutate.py --validate`, the harness
  self-test, the 13 new VIR cases through the harness; its lint items are phase B on lint47.
- The audits' probes (lane `audit`); LW3 stopped one uncapped `lint_mutate.py` run at ten minutes and reported it
  as a timeout, then ran it capped.
- **The session's six new test files once on the Mac** (02:01:49–02:02:13, on the tree of j4q, which is Commit 2's but for record 0064's text): 24 passed, 0
  failed, `native-ok` Apple clang 4, GCC 4.
- **The full check** (`CERASTES_LONG=1 CERASTES_JOBS=32 scripts/check.sh`, `~/cerastes-s8/p-ubuntu-26.04`, tree
  `69b92060` of j4q, which is Commit 2's but for record 0064's text: `git diff --stat refs/tmp/e1e2f-j4q 2a7f2463`
  shows only that file, +16/−7, which no step of `check.sh` reads but by its name): **green**: `check.sh: all green`, exit 0,
  long tier ran; started 02:01:34 UTC, last written 03:15:09 UTC (73 minutes, the audit lane busy beside it until
  02:46). Tests 18,577 passed, 0 failed, 12 skipped (the directory of VeriFast originals and eleven `platform: macos`
  files), `native-ok` runs clang 3,511 and GCC 3,511; the Viper lint over the regeneration: 7,643 files clean; the VIR
  self-test: 3,644 lowering cases and 586 rejection cases, 0 problems, its Viper 3,644 passed and lint clean;
  `test_lint_viper.py` 1,482 OK, `test_lint_mutate.py` 33 OK, `test_lintcmp.py` 12 OK. These counts are Part W's,
  so the binaries were rebuilt for it. The summary lines are `internal/pending/m4.5e1e2f/reports/check-summary.txt`.
- **Outside the budget:** edg-backend ran `test_lint_mutate.py` and `test_lintcmp.py` once on the Mac (16:48;
  python unit self-tests); lint-owner-1 and -2, the auditors and edg-backend ran some python scripts with the box
  host's python 3.14 over ssh rather than in a lane container (counting and comparison scripts, no test).

**Deviations:**
1. `8a323319` on local `main` before the branch (above).
2. The re-pointing of question 423's alternative is work the plan did not hold (the owner's answer; question
   429 says how it ran; its own commit).
3. The il-analyst began editing the lowering from the plan's section 7 a few minutes before record 0064 item 17's
   text landed (16:3x UTC; invariant 6's order). The record says what section 7 says, plus the cases.
4. The snapshot name `il04` was used for unproved attempts first and re-pointed to the proved commit.
5. Audit round LW started on the joined tree before the bound-local reader (question 436) was snapshotted; the
   delta went to the same auditor in the same round.
6. The replacement twin of question 435 uses the positive test's own callee with a `reads` atom, not `owns` as
   the advisor's ruling worded it (it stays one edit from a verified program).
7. lint-owner-3 also typed a local that is a plain copy of a witnessed formal (a tightening beyond its brief;
   in the record).
8. Three audit readings instead of one round and one re-audit: the advisor ruled the third the last cycle.
9. The full check started before the third audit's verdict and before the commits, on Commit 2's tree but for record 0064's text, corrected after LW3 (the
   advisor, call 7: the code was frozen first, since under the last-cycle ruling no audit outcome changes
   `src/`, `tests/`, `scripts/` or `doc/` in this session).
10. The Mac run was made on the same tree (j4q) before the commits were cut.
11. Commit 1's tree is the tree LW3 read (j4) but for the two sentences of record 0064 item 17 that LW3 asked for
    (its finding 1 and note 2), written after its report and not read again by an auditor.

**Expectation corrections:** none. No `expect:` line was edited. One new error twin was withdrawn undecided
before any row of it was settled (question 435) and replaced by a twin under a new name, registered before its
one run.

**Cuts:** none of Part W's scope. Not met: Part W's proof item that a dropped entry is refused, for units with a
row or matrix allocation of scalars at the same member key (question 440).

**Questions settled with the advisor** (handoff §8, "Part W (2026-12-01)"): 429 (how 423's re-pointing runs),
430 (no witness on a Viper `function`'s head; M4.5f1's), 431 (which roots carry an entry), 432 (an entry whose
type has no allocation), 433 (how the lint combines its runs when two types' tables collide: settled three times,
after two audit readings), 434 (the stale audit corpora), 435 (the slow twin), 436 (the bound local's count),
437 (an entry on a formal that is not a structure pointer). Advisor calls: eight (one of them checkpoint 5).

**For the owner** (handoff §8, "Questions for the owner (after Part W, 2026-12-02)"): 439 first (a structure
global's group in `program_start`, restated consistently, lints clean; `program_start`'s facts are assumed),
then 438, 440, 441, 442, 443.

**Surprises:**
- The lint's combine was the hard part: a clause meant to keep loaded pointers honest refused verified programs
  in every shape where a group loads a pointer of a colliding type, and only the audit's hand-built programs
  showed it (the regeneration has no such file). Withdrawing it moved no figure of any battery.
- What the run pinned to the entry's type decides: no emitted text measured (lint47 equals "any run clears" on
  2,264 files) and no mutant of `lint_mutate.py`'s classes, since the per-fact reader refuses a full restatement in
  every run (88 of 88). But a partial restatement (the rows and the quantified per-element facts at the other
  type's count, the root's own fact left) is refused by the pinned run alone, and a real-text self-test already
  pinned it: the lint-owner's report 7 said otherwise, and audit LW3 corrected it (finding 1; the record says so).
- The test-mutator's `atoms_call` twin ran past 120 s; the replacement, one edit from a verified program,
  passes in 43 s.
- `scripts/box_lane.sh --self-test` fails inside the lane containers (no git identity there); it runs on the Mac,
  where the tool runs, and is not a step of `check.sh`.
- The lint-owner lost two tests from its file in a batch edit between two of its own snapshots (lint46); the
  self-test count showed it and lint47 restored them. Nothing was cited from the snapshots in between.

**First step of the next session:** a planning session for M4.5e2 (`plan.md`, "Session protocol": the opening
prompt with `M4.5e2`, in plan mode). Handoff §4.2 has its brief, record 0065 is its record, and the owner's answer
to question 427 stands: M4.5e2 has no seam.
