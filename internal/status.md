# Status

Session log, newest first. Each entry says what is done, what is not, any surprises, the decision records added and
the exact first step for the next session. Trimmed at the end of M4.4c (owner, 2026-10-26) to the latest entry and a
history table; the full log up to M4.4c is `git show 1fcc43b:internal/status.md`, M4.4c's entry is
`git show fce46de:internal/status.md`, M4.4d's `git show 9017105:internal/status.md`, M4.5a's
`git show 72e30b3:internal/status.md`, S5's `git show 794e960:internal/status.md`, M4.5b1a's
`git show bdc6bd0:internal/status.md`, M4.5b1b's `git show 8003dca:internal/status.md`, M4.5b1c1's
`git show eab4058:internal/status.md`, M4.5b1c2's `git show a5e3e30:internal/status.md`, M4.5b1c3's
`git show 5ffb1a2:internal/status.md`, M4.5b2a's `git show 38877b4:internal/status.md`, M4.5b2b's
`git show 1bfa705:internal/status.md`, M4.5c1's `git show cbdcce5:internal/status.md`, and M4.5c2a's
`git show 7f11706:internal/status.md`, M4.5c2b's `git show d26a87c:internal/status.md`, and M4.5d1's
`git show 9d98fe8:internal/status.md`, M4.5d2a's `git show bb41d55:internal/status.md`, S6's `git show 9255b93:internal/status.md`, M4.5d2v's `git show c2bc48d:internal/status.md`, S7's `git show a660abc:internal/status.md`, M4.5d2b1's
`git show c1b691d:internal/status.md`, S8's `git show 15bcdc6:internal/status.md`, M4.5d2b2a's
`git show 19d977a:internal/status.md`, M4.5d2b2b's `git show e3f4b9f:internal/status.md`, M4.5d2b2c's
`git show 023ea50:internal/status.md`, M4.5d2b2d's `git show d88a457:internal/status.md`, M4.5e1a's `git show 685034b:internal/status.md`, M4.5e1b's `git show 7964d33:internal/status.md`, M4.5e1c's `git show c65f618:internal/status.md`, M4.5e1d's `git show 4e28487:internal/status.md`, M4.5e1e1's `git show f07d80a:internal/status.md`,
the first session of M4.5e1e2's `git show ae622e5:internal/status.md`, the first session of its
continuation's `git show 493a923:internal/status.md`, the second session of its continuation's
`git show 42880a1:internal/status.md`, the third session of its continuation's
`git show cd6ffb4:internal/status.md`, and the fourth session of its continuation's
`git show 8a323319:internal/status.md`; the re-plan of M4 and the planning of what is left of M4.5e1e2 (both
2026-12-01) are `git show 9b785a0a:internal/status.md`.

## Planning of M4.5e2 (2026-12-02): one plan for five sessions expected, approved; the handoff, this file and `plan.md` consolidated; no `src/`, no test, nothing run on the box; an EXECUTION session of M4.5e2 is next

**What a reader needs first.** M4.5e2 (pointer arithmetic and heap arrays) is planned in full:
`.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md`, approved by the owner on 2026-12-02. It is one plan
for every session of the row, written for the ensemble of 2026-12-01 (an Opus orchestrator at `xhigh`, four Sonnet
agents of which one holds the lint, the Opus soundness-auditor, the advisor), with each agent's briefing in its
section 14. **Record 0065 is not written yet:** the plan's section 7 holds its rule text, and the first session's
orchestrator files it before any code (the owner's answer to question 444). Nothing in `src/`, `tests/` or
`scripts/` changed, and nothing was run: the planning read the tree at `d3438ec6` with three read-only surveys
(the encoder's and the lowering's sites for pointer arithmetic; the heap model; contracts, pins, fixtures, pages
and the port), and the planner checked their soundness-relevant claims against the source (marked in the plan's
section 5). **Nothing unsound was found or is known.**

**The size, and the owner's answer.** `plan.md` had the row at "2 (3 to 4) sessions; not surveyed". The surveys
size it at 5,960 to 10,700 `src/` lines and 2,250 to 4,300 of lint: **five sessions expected, six to seven
likely.** That is the tripwire of "Against depth", rule 3, so the owner was asked before the plan was written
(question 446) and chose **"One row, consecutive"**: pointer arithmetic first (Parts A, B, X, C, D, E), then heap
arrays (H1 to H4), predicates after it. `plan.md`'s figure is now 5 (6 to 7); each status entry reports sessions
used against 5, and at the close of a tenth session the owner is asked again. **Sessions used against planned for
this row: none of five** (this planning is not an execution session).

**The owner's answers at this planning** (the question dialogs; handoff §8 has each with its alternatives):
- **444** record 0065: "Plan carries it" (question 422 had said the planning writes it).
- **445** the team: "Keep the lint-owner" (four Sonnet agents alive at once).
- **446** size and order: "One row, consecutive".
- **447** question 229: "Keep `permission`" for a plain `*p` one past the end; `*(p + i)` and `p[i]` get the
  `out-of-bounds` row; the `*p` row's message says the pointer may be one past the end (Flips P: maps only).
- **448** question 343's explicit row: "Uniform, narrow fallback" (Flips X, its own commit).
- **449** the sized and aligned forms: "All four now" (`realloc`, `free_sized`, `aligned_alloc`,
  `free_aligned_sized`, with a ghost alignment fact per block), against the planner's recommendation to send the
  aligned pair to M8.
- **466** the four deferrals at the row's edge: "All four as planned" (two atoms on one parameter: M4.8; element
  atoms and ranges on a global or member base: M8; heap arrays of structures with an array, owning or marked
  member: M4.8; an `owning(n)` count on a member or global that is not a constant: M8).
- **467** question 237's fix changes existing programs' Viper: "Pre-approve, narrow fallback" (Flips D1, its own
  commit).
- **438 to 443** (Part W's questions): the owner had written "Follow recommendation" under each in the main
  checkout; committed as written before anything else (`9b785a0a`). S9's row in `plan.md` already held 438 to 442
  by default; 443 stands as done.

**The planner's defaults, for the owner's review** (questions 450 to 465; the plan's section 15 and handoff §8;
each fail closed): an ordering comparison in an annotation is a statement ("one object and ordered") and draws no
row, so its negation is not the opposite ordering (450); pointer arithmetic in a `pure` body stays rejected (451);
an element atom is the range of one element (452); a `calloc`'d structure accepted today keeps its per-element
zero clauses, so no existing Viper changes there (453); programs with no array allocation of a type keep their
heap Viper byte for byte (454); an owner never holds an interior pointer (455); `owning(n)`'s count (456); the
accepted size spellings (457); C++'s `null + 0` by a spike with a fallback (458); `realloc(p, 0)` is
`precondition` also for `vlibc_realloc` (459); a walking pointer's fact without changing an existing loop's Viper
(460); the tutorial gains sections, not a chapter (461); the insertion sort is written for cerastes (462);
`aligned_alloc`'s alignment is a constant (463); stale texts are re-pointed when touched (464); question 343's row
opens the second session (465).

**Done by this session** (documents only; local `main`, no Claude trailer, not pushed):
- `9b785a0a`: the owner's inline answers to 438 to 443, as written.
- The planning commit: the plan; `internal/handoff.md` consolidated (3,059 lines to 1,659: §3 regrouped by the session
  that consumes each note, 786 lines to 685; §8's answered questions 224 to 443 as a digest; the section numbers
  unchanged; the file as it stood is `git show 9b785a0a:internal/handoff.md`); this file (the two
  documents-only entries of 2026-12-01 are rows of the history table now); `plan.md` (its history paragraph cut
  to what is live; M4.5e2's row and estimate; what the plan sends to M4.6, M4.8 and M8; the wrong citation of
  record 0050 item 6 corrected); a superseded note on `internal/pending/m4-replan/c-m4-5e2-inventory.md`.
- The branch `m4.5e2-s1` and the worktree `.claude/worktrees/m4.5e2-s1` from that commit (source only).

**Corrections the surveys made to earlier documents** (the plan's section 5.7): the lint's `alloc_contract` pins
an address-taken local's allocation, not the heap (the heap's `len == 1` pin is `view_problem`'s prefix);
`owns_block(&p[1])` is rejected before the site the inventory named; the offset of an address constant is
`variant.address.offset` in bytes; `calloc` already has its contract in vlibc (record 0050 item 6 is about the
four functions declared without one); there are no `s24*` fixtures.

**Deviations from the approved plan's Part II** (the plan's section 16 as approved; the saved plan's section 16
says what was done):
- Row 1 of `plan.md`'s table "The order of what is left" (Part W, done) was kept, not removed: the text around the
  table cites its rows by number.
- The handoff's pointers name `9b785a0a` (the commit with the owner's answers) as the file before the
  consolidation, where the approved text said `d3438ec6`.
- §8's digest starts at question 224, not 287: the block "Answered 224–286" was already a digest and is its
  first row.
- §8 gained a subsection the approved text did not name, "Reviews still outstanding from before this planning":
  the drafting agent found rulings with no line of the owner's (below), and they are listed, not dropped.
- The saved plan differs from the approved file outside its section 16 in five places, none a rule: the head (the
  two-part note replaced by "approved by the owner that day"), the "Part I" header removed, the pointer of the
  handoff's old state, the name of audit round 4's probe `c/d2c.c` beside its text in section 15, and one sentence
  of section 15 put in the past tense (`diff` of the two files shows only these hunks).
- Who drafted: two agents on Opus wrote the regrouped §3 and the §8 digest into the session's scratchpad; the
  planner read both, moved three notes (ruling 353 to M4.5f3; a quantifier base form to M8; one unverified note
  restored under M4.8), added two (questions 378 and 416), shortened the digest's copy of questions 430 to 437
  to a line each and assembled the file with a script. The itemised list of what was left out of §3, each with
  its old line range and reason, the digest's check list and the two scripts are
  `internal/pending/m4.5e2/planning/`.

**Advisor calls:** four (the approach before the surveys returned; the design positions; the finished plan; the
close).

**What the consolidation found** (a script compared every test file name, `internal/pending/` and `build/` path
and question number of the old §3 with the new handoff, the plan and `plan.md`: nothing live is in none of them):
- **Reviews that are still outstanding** (no decision is waiting): the advisor's rulings 358 to 362, 364 to 368,
  370 to 372, 375, 376, 378, 387, 388 and 392 of the continuation's third session, the planner's defaults 414 and
  416 to 418 of 2026-12-01 and the advisor's rulings 430 to 437 of Part W have no line of the owner's. They are
  listed in handoff §8 ("Reviews still outstanding from before this planning") and in its last list, item 18.
- **Question 378's fix was never built** (fail closed either way: a category): `v[0].a[1] = v[0].a[1]++` is
  reported `unsequenced` where its siblings are rejected `unsequenced_modification`; record 0064 item 11 still
  says "pending". It is in §3's M4.8 list now.
- **Question 416's texts were never re-pointed:** `src/vir/check.cpp` 1440, 4138 and 6139 and three texts of
  `src/backend/encode.cpp` still name "Part F". In §3's M4.5e3 notes now.
- Removed from §3, each named in `git show 9b785a0a:internal/handoff.md`: the notes M4.5e2's plan digests (its
  section 15) and the "for the next session" notes of M4.5e1e2's finished sessions (the encoder draft of Part E,
  the snapshot mechanics, rulings since built).

**Surprises:**
- The row is two and a half times its guessed size; the heap half alone is about three sessions, because one
  slot per heap block is assumed at about thirty sites of the lowering and by the lint's view rule.
- Two range atoms on one parameter are refused today (record 0060 item 1: M4.8), so the classic
  `owns(a[i]) && owns(a[j])` waits for M4.8 even after the element atom lands; the owner confirmed it (466).
- `realloc`'s contract fits neither of the two shapes the encoder reads for every trusted `void *` routine,
  called or not: the reader must land in both repositories before vlibc's header changes, or every unit that
  includes `<stdlib.h>` exits 3.
- Question 237's fix changes the Viper of existing programs that verify today (the advisor caught that the
  plan's first draft said it did not); it is Flips D1 now, pre-approved (467).

**First step of the next session:** an execution session, started with `claude --agent orchestrator --model opus
--effort xhigh` and the first message `M4.5e2 (.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md)`. It
starts at the plan's section 6 (Step 0) on the branch `m4.5e2-s1`: the box lanes, the baseline, probe P86 and
spike S51, record 0065 filed from section 7, then Parts A and B.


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
2026-12-02 03:21 UTC (10 hours 56 minutes). **Sessions used against planned for this row: one of one, at about 1.4 times the plan's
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
  tools and the audit probes' sources): `b573ca98`.
- a corrections commit after it: the handoff's §3 and §4.2 still named Part W as to come; this entry's advisor
  count, a section title and its end time.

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

**Questions settled with the advisor** (handoff §8, "Part W (2026-12-01/02)"): 429 (how 423's re-pointing runs),
430 (no witness on a Viper `function`'s head; M4.5f1's), 431 (which roots carry an entry), 432 (an entry whose
type has no allocation), 433 (how the lint combines its runs when two types' tables collide: settled three times,
after two audit readings), 434 (the stale audit corpora), 435 (the slow twin), 436 (the bound local's count),
437 (an entry on a formal that is not a structure pointer). Advisor calls: nine (checkpoint 5 the eighth; the ninth read the close).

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

## History (one row per session; the full entries are in `git show 1fcc43b:internal/status.md`)

| Session | Date | Branch, merge | Records | Outcome |
|---|---|---|---|---|
| Planning of M4.5e2 (documents only) | 2026-12-02 | local `main` (not pushed) | none (record 0065 is filed by the first session) | the plan `.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md` approved; the handoff, this file and `plan.md` consolidated; the entry above |
| Re-plan of M4 (documents only) | 2026-12-01 | local `main`, `c84e5c12` | none | the order of what is left, a home for every form deferred to M4.5e2, the rule against depth (`.claude/plans/m4-replan-order-and-homes.md`; questions 420 to 428); the full entry is `git show 9b785a0a:internal/status.md` |
| Planning of what is left of M4.5e1e2 (documents only) | 2026-12-01 | local `main`, `3d325a7b` | none | `.claude/plans/m4-5e1e2f-arrays-of-structures.md` approved (Part W; Parts G, M and F, which the re-plan moved to M4.5e4 and M4.5e3; questions 407 to 419); the full entry is `git show 9b785a0a:internal/status.md` |
| M4.5e1e2, Part W (its last session) The type witness in the emitted Viper; the lint's proving tools | 2026-12-01/02 | `m4.5e1e2f-arrays-of-structures` (not merged at the session's end; nothing pushed; local `main` one commit ahead of `origin/main`) | 0064, item 17 "The type witness" accepted as built | The head line of each method built from a C function and of `program_start` names each structure root's type (`// cerastes:struct-types`, question 405), no position map moved and every changed Viper text differs only by the comment; the lint reads each group under its own type's table, so a unit with two global arrays of structures of two types lints clean and a group stated at another type's counts is refused (but a structure global's group restated with its own fact: question 439); `lint_mutate.py` and `lintcmp.py` committed; the diagnostics that named M4.5e2 for forms sent elsewhere re-pointed (question 429); three audit readings, no wrong program verifies, two lint-combine regressions against the base lint found and fixed; three lint admissions equal to the base for the owner (438 to 440); the full check green on the box (18,577 passed, 0 failed); M4.5e1e2 done |
| M4.5e1e2 (the continuation's fourth session) The lint step; three dimensions for automatic locals and for a parameter that takes matrices | 2026-12-01 | `m4.5e1e2e-arrays-of-structures` (not merged at the session's end; nothing pushed; local `main` two commits ahead of `origin/main`) | 0064, for the items built (item 13 "Three dimensions", item 17 "The lint step as built") | Two steps by the owner's word, then a planning session: the Viper lint's known gaps worked through (its table keyed by structure type; older rules tightened; a hole of that change found by an audit round and closed; what the type key cannot tell listed, question 405); `int c[2][3][4]` and `v[i].m[j][l]` as automatic locals with invariant reads and every cell type; a parameter that takes matrices with ranges, contract reads, loops and two places in one contract; the encoder's depth-3 gate split by position; whole values and guarded ranges at this depth rejected (396, 397); two Part E pins that failed on macOS fixed (395); six audit readings, no wrong program verifies; closed inside three dimensions under the twelve-hour rule (402): static storage, members and a range over structures with a matrix member not begun; the third session's reports, lost with its worktree, partly read back from transcripts; the full check green on the box at Commit 9 `8bcf06d7` (18,557 passed, 0 failed, 12 skipped; the long tier ran) |
| M4.5e1e2 (the continuation's third session) Arrays of arrays through two dimensions; `v[i].a[j]`; structure values that hold a matrix | 2026-11-26/27 | `m4.5e1e2d-arrays-of-structures` (not merged at the session's end; nothing pushed) | 0064, for the items built (0024, 0028, 0039, 0059, 0060, 0063 amended) | Part E of the continuation plan through two dimensions, in three commits: matrices as locals, array-of-rows parameters (three spellings and through a typedef), globals, `static` locals and members, with ranges over rows, contract reads, loops and sequencing; an element structure with an array member of scalars (`v[i].a[j]`) in every storage, with the whole-element copy; computed types of arrays of arrays and of structures; structure values that hold a matrix passed, returned and copied whole under the limit of 7 cells; three internal errors of one family found after the first commit and fixed in the second and third (fail closed, question 392); six audit readings, no wrong program verifies; the Viper lint grew by about 2,580 lines with listed gaps, so the next session opens with a lint step (369); three dimensions not built (the owner's context condition), a matrix of structures not built (363), Part F not begun; the full check green on the box at Commit 7 `0a4eb26` (18,190 tests, the long tier included) |
| M4.5e1e2 (the continuation's second session) A structure with an array member on the heap, with owners and markers, behind a heap read, in loops | 2026-11-26 | `m4.5e1e2c-arrays-of-structures` (not merged at the session's end; `main` merged locally by the owner, not pushed) | 0064, for the items built (0040, 0045, 0047, 0052, 0054, 0055, 0058, 0063 amended) | Part D of the continuation plan's six: for a structure whose array members are arrays of scalars, heap storage (`calloc` up to 24 values, question 354), an `owning` or marked member beside the array, markers and `owning` on a pointer to it, contract places through a heap read, a partnerless `ensures` atom, loops that carry such blocks and owners, written `owns` atoms in loop invariants; a structure whose array member holds structures stays rejected there (348); two crashes fixed; two audit rounds and a short read, no wrong program verifies; a lint edit denied by the permission system and not made (357); the full check green on the box at `86442ce` (17,488 tests); closed at the split point (Part E would have passed fourteen hours); an unproved encoder draft of Part E on a branch of its own |
| M4.5e1e2 (the continuation's first session) `restrict` rejected; ranges over structures; arrays of structures in static storage and as members | 2026-11-26 | `m4.5e1e2b-arrays-of-structures` (not merged at the session's end) | 0064, for the items built (0028, 0037, 0040, 0043, 0044, 0045, 0047, 0052, 0054, 0060 amended) | Parts R, C1 and C2 of the continuation plan's six: every `restrict` parameter rejected (the unsound forms no longer verify on the branch), questions 322 and 325 built; `owns_range` and `reads_range` over structures with element reads in contracts; global, `static` and member arrays of structures with their contract reads and by-value passing up to 7 values; four audit reads, no wrong program found; question 343 open (an exit 3, fail closed), 338–342 and 344–347 settled with the advisor; closed at the split point after Part C2 under the 12-hour rule, Parts D, E and F to a further session from the same plan; the full check green on the box at `46f34fb` |
| M4.5e1e2 (first session) Arrays of structures in code; `restrict` | 2026-11-25 | `m4.5e1e2-arrays-of-structures` (not merged at the session's end) | 0064, for the items built (0012, 0037, 0043, 0059, 0060, 0063 amended) | Parts A and B of six: leaf paths and the traps closed; automatic local arrays of structures in code; question 304's rejection as the compilers measure it; `restrict` found unsound on `main` by audit: every form found but the last is rejected, one is recorded open and unsound (item 19, question 326 for the owner); S48 in full (79 fixtures); closed at split point 1 under the 12-hour rule, Parts C–F to the continuation, which was planned afterwards (`.claude/plans/m4-5e1e2b-arrays-of-structures.md`; the owner: reject `restrict`) |
| M4.5e1e1 Arrays of scalars in structures and static storage | 2026-11-25 | `m4.5e1e1-arrays-of-scalars`, PR #37 `76fc7b1` | 0063 (0012, 0024, 0028, 0041, 0043, 0044, 0059, 0060, 0061, 0062 amended) | global and `static` arrays, array members, array typedefs and `sizeof`, C array literals, structure copies and by-value passing up to 7 array elements; a compound-literal sequencing hole open since M4.5c2a closed; questions 301–309, no cut; the full check run by the owner after the session (green) |
| M4.5e1d Pure functions and the exact sum | 2026-11-24/25 | `m4.5e1d-pure-functions`, `68384d1` (fast-forward) | 0062 (0006, 0010, 0011, 0012, 0013, 0024, 0025, 0037, 0041, 0042, 0044, 0061 amended) | a `pure` function that is called or has a contract as a Viper function with its definition check; self-recursion with `decreases`; applications in checks, contracts, calls and loop invariants; the exact sum verifies; testing moved to the x86-64 box; Silicon's prover cap; questions 273–286, no cut |
| M4.5e1c Quantifiers | 2026-11-23/24 | `m4.5e1c-quantifiers` | 0061 (0006, 0011, 0028, 0029, 0037, 0038, 0041, 0059, 0060 amended) | `cerastes_forall` with an inlined `pure` body in contracts, loop invariants and checks; `f__wf` variant M; the fill loop, max, the carrays port, the tutorial chapter; S45 (r) for e1f; Part D cut to M4.5e2 (question 260); questions 253–263 (256–263 built overnight, for review) |
| M4.5e1b Ranges in contracts | 2026-11-11/12 | `m4.5e1b-ranges-in-contracts` | 0060 (0011, 0028, 0029, 0037, 0038, 0039, 0040, 0042, 0059 amended) | `owns_range`/`reads_range` in contracts, element reads in contracts, calls and returns over ranges, loops over parameters' ranges, markers over ranges, `owning(n)` on a parameter, `restrict` with a range, array parameters (two new tags), the carrays port; questions 238–246 |
| M4.5e1a Arrays inside one function | 2026-11-11 | `m4.5e1a-arrays-in-functions` | 0059 (0011, 0012, 0024, 0028, 0032, 0038, 0039, 0042, 0043, 0054 amended) | local arrays as blocks, `a[i]`, `&a[i]`, `p[i]`, the decay, initializers with C's zero fill, `out-of-bounds`, the marked range rows in the driver, loops carrying arrays, sequencing, `sizeof(a)`, `uninit` on arrays; #175, #1162, #138 as errors; array designators rejected (234); the `offset_of == 0` backstops (235) |
| M4.5d2b2d `not_invalidating`, `--strict-owner`, marked fields | 2026-11-10 | `m4.5d2b2d-invalidation-profile` | 0058 (0029, 0042, 0052, 0054, 0055 amended) | `cerastes::not_invalidating` checked at the definition (taken implies returned; `p->q == old(p->q)` spliced, a bodiless borrow's tie implied); `--strict-owner` (P4417R0's p4 and p6); `ref_to_uninit` on fields (marked closures keep flags only where tied) and on pointers to structures with owning fields (closing nothing); N1; two older exit 3s fixed (0054's kept row, the return rows' order), a third to M4.8 |
| M4.5d2b2c Loop limits, long-running tests | 2026-11-10 | `m4.5d2b2c-loop-limits` | 0056, 0057 (0016 amended) | six of d2b2b's loop false alarms lifted (a site the loop cannot fill keeps its flags, the value set of a lone owner, a leaf's ghost through an alias, `main`'s global leaf under an entry snapshot, a site's cells as places, chains at any depth), the escape scan, two exit 3s fixed; five pins kept under the written-invariant rule; the long-running tier (`tests/long/`, `CERASTES_LONG=1`); question 196's two programs past 1800 s, to M4.8 |
| M4.5d2b2b Owning fields | 2026-11-09/10 | `m4.5d2b2b-owning-fields` | 0055 | `owning` on members: the closure of every atom over owning fields (acyclic, any depth), the value rule at stores, named leaves (struct locals, globals, `static` locals, by-value copies) as owners in memory, copies, loops; P4417R0's `[[owner]]` mapped; the session tools `regen_vpr.py` and `vprdiff.py`; seven loop limits pinned for d2b2c |
| M4.5d2b2a Owners in memory | 2026-11-09 | `m4.5d2b2a-owners-in-memory` | 0054 | block sites through loads and on globals; owning and marked globals, `static` locals and address-taken locals (the deep atom; static owners exempt at `main`'s end); written `owns_block` invariants; loop carriers by current state lifting d2b1's four false alarms; the static struct leaf cover; d2b2 split (owning fields and P4418R0 to d2b2b) |
| S8 CI toolchain profiles | 2026-11-06 | `s8b-ci-profiles`, PR #33 | 0053 (0001, 0016, 0031 amended) | CI asserts declared majors and records exact builds; toolchain profiles (`scripts/ci_toolchains.toml`), a matrix with a `profiles` job, cadences `every`/`nightly`/`dispatch`, exclusions; the guard as rules and a schema; GCC builds of cerastes and EDG; a builder evaluation-order bug found by GCC fixed |
| M4.5d2b1 Partnerless results, owning locals | 2026-11-05 | `m4.5d2b1-results-locals` | 0052 | `ensures` atoms with no partner (covered by implicit atoms or given an output amount; bodiless contracts fresh results only), owning automatic locals (leaks at every exit and reassignment, loops), marked locals and P4222R3's strict rules, block-site guards over memory, `cerastes_owns_vlibc_block`, two d2a holes closed; written `owns_block` invariants cut to d2b2 |
| S7 Code style | 2026-11-05 | `s7-code-style` | 0051 (0001 amended) | cerastes's tool code in the owner's Boost style: the pinned clang-format 23.1.3 (`format.sh`, a `check.sh` step, fail-closed guards), then brace initialization, `U` and one declarator per declaration; proved by `object_identity.py` (objects and IR at every commit, macOS and Linux; tokens) and by `.vpr`/`.map` identical over the suite and the VIR self-test; the docs lockfile fixed |
| M4.5d2v vlibc's allocator | 2026-11-04/05 | `m4.5d2v-allocator` | 0050 (0047 amended) | the M4.5d2a re-audit's B1–S3; vlibc's allocator (`vlibc_malloc` and six more, a C23 core over trusted glue, sanitized and threaded tests); blocks know their allocator (the token's value); the pairing check; contract-less library routines; vlibc allocations rejected in C++; two older exit-3 holes fixed; vlibc and vlibm in the owner's Boost style |
| S6 Tutorial and developer guide | 2026-11-04 | `s6-tutorial` | 0049 | a VerCors-style tutorial (seven chapters, 20 verified programs and 24 failing variants, both modes) and a developer guide (eight pages) as sections of the one site; the overview rewritten; the website's landing page; a chapter per concept from now on (questions 131–133) |
| M4.5d2a The heap | 2026-11-03/04 | `m4.5d2a-heap` | 0047 | vlibc's `malloc`, `calloc`, `free` (trusted, reserved identifiers, shapes not names); typed views at `void*` → `T*` (one object, `sizeof(T)`); heap blocks with the free token; `invalid-free`; leaks by `forperm` (after `l_end`, at back edges; `main` included); `owns_block`; `owning`/`ref_to_uninit` on functions; sequencing over block sites; loops over blocks held through locals; d2 split (d2v allocator, d2b) |
| M4.5d1 vlibc in cerastes | 2026-11-03 | `m4.5d1-vlibc` | 0046 | `third_party/vlibc` pinned and guarded; vlibc's shim first in verify mode; library files by path; trust from vlibc's tags, "does not return" from vlibc, reserved names, attributes by position; three routes redirecting trusted calls closed (older than vlibc); `trusted_libc_reason` gone; d2's dependency map |
| M4.5c2b Places through a heap read | 2026-11-03 | `m4.5c2b-heap-read-places`, PR #26 | 0045 | contract and invariant places through loads (`**pp`, `*gp`, `p->q->x`, `*s.q`, `*r.q`) with the entry-state rule, the post-state reading, amounts that follow objects, bodiless ties, heap-reading guards, `eb`/`lb` loop places, written atoms through loads and on struct places, `restrict` over load roots; `live(r.q)` to M4.5d2 |
| M4.5c2a Struct values and struct storage | 2026-11-02/03 | `m4.5c2a-struct-values`, PR #25 | 0044 | by-value struct parameters and results as tuples of leaves, `f().x`, C++ temporaries, compound literals (C objects, C++ values), struct globals and `static` struct locals, member measures, `restrict` beside by-value structs; invariant reads through a loaded pointer pinned; M4.5c2 split, heap-read places and written struct atoms to M4.5c2b |
| M4.5c1 Struct objects | 2026-11-02 | `m4.5c1-struct-objects`, PR #24 `8f45843` | 0043 | C structures with member blocks, struct locals as blocks, `.`/`->`, pointers to members, initializers, copies, `struct S *` objects with `WF_S`, contract atoms on struct places with overlap per leaf cell, markers per leaf; `restrict` closed beside loaded pointers (a hole since 0037); M4.5c split, owning fields and P4418R0 to M4.5d2 |
| M4.5b2b Initialization through pointers | 2026-11-02 | `m4.5b2b-init-markers` | 0042 | P4222's markers (`uninit` on locals, `ref_to_uninit`/`must_init` on pointer parameters), every call flag row `uninitialized`, `--strict-init` with the `// verify-options:` header, the loop row on every loop place (question 89, fixing 0038's nested-loop exit 3); M4.5b2 complete |
| M4.5b2a Globals and `static` locals | 2026-10-30 | `m4.5b2a-globals`, PR #22 `38877b4` | 0041 | mutable globals and `static` locals as `unique` blocks, `program_start` for `main` with initial values by linkage, frames through `owns(g)`/`reads(g)`, implicit atoms for `static` locals; M4.5b2 split, the markers to M4.5b2b |
| M4.5b1c3 Pointers to pointers, owning, `*result`, written atoms | 2026-10-30 | `m4.5b1c3-pointers-to-pointers` | 0040 | `T**` at any depth and pointer cells, `[[cerastes::owning]]` on parameters, `*result` as a value, written `owns`/`reads`/`live` in loop invariants (question 68's false alarms gone); conversions and contract comparisons across `const` rejected (a hole since 0037 closed); M4.5b1 complete |
| M4.5b1c2 Sequencing and placement | 2026-10-29 | `m4.5b1c2-sequencing` | 0039 | writes to cells inside expressions, sequencing on objects (`unsequenced`; same-object shapes rejected like the compilers), calls beside accesses, `return &local;` rejected (R14), `c ? owns : reads` path-precise and partners by path, function measures over memory |
| M4.5b1c1 Loops and jumps | 2026-10-29 | `m4.5b1c1-loops` | 0038 | loops over memory with automatic permission invariants ("every place held"), invariants and loop measures over memory, scope exits at jumps; written atoms in invariants cut to b1c3, function measures over memory to b1c2; the `address_of_local.c` port |
| M4.5b1b Pointer parameters and contracts | 2026-10-28/29 | `m4.5b1b-pointer-params` | 0037 | pointer parameters and results, `&param`; `owns`/`reads`/`live`/`old` in both spellings with ghost amounts; framing per path; `permission` at calls and returns; `pointer-comparison`; `restrict` on owned C parameters |
| M4.5b1a The model, address-taken locals | 2026-10-28 | `m4.5b1a-pointers` | 0032–0036 | the `Block` domain and its four axioms; address-taken locals as blocks, `&`, `*`, NULL, `==`, liveness and scope exits inside one function; `null-dereference`, `permission`, `lifetime`; C's incompatible pointer types as errors |
| S5 Linux CI | 2026-10-28 | `s5-linux-ci` | 0031 | `check-linux` on `ubuntu-26.04` in both tiers; Linux bootstrap; glibc `assert`; the same EDG language on both platforms; eight macOS-only tests tagged |
| M4.5a Memory-model design, `\|`/`^` masks | 2026-10-27 | `m4.5a-memory-design` | 0027–0030 | the C memory model designed and audited (E2, four axioms, member blocks, liveness), ownership annotations, vlibc; `\|`/`^` constant masks decided; S5 Linux CI next |
| M4.4d Exact sets, constant masks | 2026-10-27 | `m4.4d-exact-sets` | 0026 | preconditions and comma values get exact sets, with today's as the fallback; one `requires` per argument accepted; constant masks as remainders, the `bit_mask.c [c23]` hang gone; hooks `force_base_sets`, `drop_exact_set` |
| M4.4c Writes outside the chain, `void` `?:`, `-Wall` shapes | 2026-10-26 | `m4.4c-writes-void-warnings` | 0025 | finding A fixed (a flagged read is an access); writes and snapshots leave the chain; a `void` `?:` statement is an `if`; warnings in `verified`/`error` tests; the static-assertion cross-check in bodies; 13 `-Wall` shape rules; M4.4e planned |
| M4.4b2 Values the front end computes | 2026-10-26 | `m4.4b2-front-end-values`, `8bff6ba` | 0024 | static assertions checked as written (file scope through source sequence lists, now on); wrapped character literals are `conversion` errors; types computed from a constant rejected in `sizeof`/`typeof`/typedefs until M4.5e |
| M4.4b1 Bitwise operators | 2026-10-23/24 | `m4.4b1-bitwise`, PR #9 `effc63f` | 0023 | `& \| ^ ~` and `&= \|= ^=` exact (prelude functions per width with proved range postconditions); seven bitwise `-Wall` shapes rejected; multi-character literals refused; item 5's truth values one verdict in both modes |
| M4.4a No wrapping | 2026-10-23 | `m4.4a-no-wrapping`, PR #8 `00f60d2` | 0022 | unsigned arithmetic and conversions checked (`overflow`, `conversion`, `shift`), `c_wrap` gone; lowering's internal errors exit 3; enumeration `==`/`!=` with possibly negative operands rejected |
| M4.3b Calls in expressions | 2026-10-23 | `m4.3b-calls`, PR #7 `58d208c` | 0021 | calls in guarded operands and loop conditions; the dependency-chain rule (`unsequenced_calls`); explicit termination checks; `self_assignment` |
| M4.3a Side effects in expressions | 2026-10-22 | `m4.3a-side-effects`, PR #6 `d694606` | 0020 | assignments, `++`/`--` and commas as values; C's sequencing rule (`unsequenced_modification`); the first `-Wall` shapes |
| M4.2c Locals without an initializer | 2026-10-22 | `m4.2c-uninitialized-locals`, PR #5 `1c1cc29` | 0019 | category `uninitialized` by a ghost flag; jumps past such declarations; EDG #2656 fixed on fork branch `0022` (pin `f0ed5525af`); `-Wswitch`'s rules |
| M4.2b2 Enumerations | 2026-10-22 | `m4.2b2-enumerations`, PR #4 `4622259` | 0018 | enumeration types with value ranges, every conversion into one checked |
| M4.2b1 Named constants and case values | 2026-10-21 | `m4.2b1-named-constants`, PR #3 `ae2d2a4` | 0017 | `const`/`constexpr` globals and case values checked in each method's prologue |
| S3 Mutation triage | 2026-10-21 | `mutation-triage`, PR #2 `915e372` | — | 17 tests strengthened, 33 twins, 436 reviewed equivalents |
| S2 CI | 2026-10-21 | `ci`, PR #1 `e1f2860` | 0016 | `check.sh` on GitHub's `xcode-27` runner, required on `main` |
| S1 EDG upstream merge | 2026-10-21 | `edg-upstream-merge` | — (0001) | fork `cerastes` merged upstream `main`; 0020's Linux failure was stale box binaries |
| M4.2a Jumps and ends | 2026-10-21 | `m4.2a-goto-noreturn-assert` | 0015 | outward-and-forward `goto`, `noreturn` (category), trusted `abort`/`exit`/`_Exit`, `assert` as `check` |
| M4.1 Control flow | 2026-10-20 | `m4.1-control-flow`, `29a3dd3` | 0014 | `break`, `continue`, `do`, `switch`; the plan re-sequenced (new M4) |
| M3 close-out | 2026-10-20 | `worktree-m3-closeout`, `bfeda03` | — | M3 acceptance, mutation run |
| M2 re-look and M3 Scalar encoder | 2026-10-16/19 | — | 0010–0013 | VIR, emitter, driver, scalar encoding, termination |
| EDG bugs 0003–0007 | 2026-10-15 | fork branches | — | fixed, branches for the owner's PRs |
| M2 Annotation layer | 2026-10-14/15 | — | 0005–0009 | `[[cerastes::…]]` registration in the EDG fork, `<cerastes.h>`, the fork pin |
| M1.5 Documentation site | 2026-10-14 | — | 0004 | Antora docs at cerastes.dev/cerastes/doc/ |
| M1 IL inventory · Gate G1 | 2026-10-13 | — | 0002, 0003 | G1 PASS; in-process back end |
| M0 Bootstrap | 2026-10-13 | — | 0001 | toolchain pins, harness, `check.sh` |
