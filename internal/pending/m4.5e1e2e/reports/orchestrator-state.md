# Orchestrator state log — fourth session of M4.5e1e2's continuation (branch m4.5e1e2e-arrays-of-structures)

Times are `date -u`. After a compaction: read this file, then the plan's sections 2 and 11, then
`build/m4.5e1e2e/briefings/common.txt`.

## What the session is

- Owner's first message (2026-12-01 00:30 UTC): "M4.5e1e2d". No plan of that name; handoff §1 names the next
  session: the fourth of the continuation, plan `.claude/plans/m4-5e1e2b-arrays-of-structures.md`.
- **Scope, by the owner in this session:** asked "should we terminate this session and go to planning?"; I
  recommended no. Owner: "I did not intend to drop the third sessions question section. I think a short
  planning session is what is needed to move forward correctly". Asked which (dialog): **"Build two steps,
  then plan"**. So: Step 0, (a) the lint step, (b) three dimensions, close at the commit after three
  dimensions; the handoff names a PLANNING session next (a matrix of structures, question 363, which the
  owner wants built; a refreshed Part F). No matrix of structures, no Part F here.
- Base: local `main` `cd6ffb4c` (= `58a6ca88`, origin/main, plus two commits of this session, below). `src/`,
  `include/`, `tests/`, `scripts/`, `doc/` identical to `0a4eb26` (the last green full check).
- Worktree `.claude/worktrees/m4.5e1e2e`, session dir `build/m4.5e1e2e/`, lanes `~/cerastes-e1e2/*`,
  snapshot refs `refs/tmp/e1e2e-*`, questions from 395.

## THE OVERNIGHT RULE (owner, 2026-12-01 about 02:08 UTC, for THIS session)

"I am going to bed while this runs overnight. If you have questions default accept the recommended answer,
but document the question in the handoff for my review tomorrow". So: a question that is the owner's is NOT
waited for. It still goes to the advisor first; the recommended answer is taken (the fail-closed one wherever
soundness is in play: a rejection with a pin or a listed limit, never an acceptance that rests on an
unsettled soundness question); and each is written into `internal/handoff.md` section 8 under "Taken on the
overnight rule, for the owner's review" with its number, the soundness statement, the answer taken and the
alternative. Unchanged by the rule: nothing is pushed, nothing reaches GitHub, nothing this session did not
create is deleted, a denied permission stays denied, and the session closes at the commit after three
dimensions with a planning session named as next.

## Log

- 00:30–00:38 orientation (plan read in full; status entry; handoff §1–§3, §4 rules, §6; record 0064 items
  2, 3, 17 so far — NOT the whole record). Found: the owner's uncommitted edits in the main checkout
  (plan.md; handoff §8 answers, with the third session's question section dropped by an auto-stash merge);
  six depth-3 test drafts untracked in main's tests/; `.claude/worktrees/m4.5e1e2d` and its
  `build/m4.5e1e2d/` gone.
- 00:38 advisor consulted (answers). Advice taken: housekeeping first, ask the owner which planning.
- 00:38–00:43 housekeeping on local `main`:
  - reports read back from the transcripts of session 5906ab7b into the MAIN checkout's
    `build/m4.5e1e2d-recovered/` (ignored): 30 Write/Edit replays, 150 here-documents, 74 read results, 42
    hand-backs; auditors' probe sources from the box's audit lane (5,989 files, tgz identical by sha256).
    Not recovered as files: il-analyst 8, 9; edg-backend 1, 10, 13, 16, 19, 20, 18 but lines 37–116;
    test-mutator 10, 11, 12, 18, 23; auditor E3b and S5 other than as hand-backs.
  - commit `90d45d6` (main): the owner's two files byte for byte.
  - commit `cd6ffb4` (main): handoff section restored + the owner's answers of 11-30 logged;
    `internal/pending/m4.5e1e2d/` (six drafts moved out of tests/ as `.c.txt`, nine recovered reports, README).
- 00:43 branch + worktree created; submodules by reference; `scripts/bootstrap.sh` exit 0 at 00:46
  (`build/m4.5e1e2e/bootstrap.log`). `build/m4.5e1e2e/prev/` = copy of the recovered directory. `box.env`
  written. Box: reachable, load 33 (other users' drone CI), 187 G free.
- 00:46 agents launched: edg-backend-1 (Step 0: lanes, baseline, frozen), test-mutator-1 (reading and rule
  plan; R1, R3 and the lint step once the work lane is built).

- 00:48 record 0064 item 13 gained the bullet "Three dimensions" (rule text before code; uncommitted in the
  worktree). Not yet seen by the advisor: checkpoint 1 is due with il-analyst-1's report 1.
- 00:48 il-analyst-1 launched (report 1 from reading, then slices 0 and 1 in proved sub-steps).
- 00:49 Step 0's last items: `npm ls @antora/logger`: one hoisted 3.2.3, the others deduped. `gh run list`
  (record only, question 176): the push run of PR #39's merge on main is `failure` (run 46049660361), PR #38's
  is `success`; the nightlies of 11-28 and 11-29 were cancelled at 6 h; tonight's is in progress.
  (The three times above this line were first written from memory and corrected against `date -u` at 00:49.)

- 00:50 **macOS CI red on main, found from the Step 0 CI record:** `check (macos-27)` of run 46049660361
  fails `tests/memory/negative/matrix_row_truth_const.cpp` [c++20] and `matrix_row_truth_const_c.c` [c23]:
  twelve `assert(...)` rows whose rejection tag differs by platform (both platforms reject: fail closed).
  **Question 395** to the owner (invariant 1), not via the advisor first (an `expect:` change outside the
  plan's flips is the owner's by plan section 11; the advisor has not seen it).
  **Owner, 00:52: "Follow recommendation for 395"** = move the six rows of each file into platform-tagged
  files (`platform: linux` as today, `platform: macos` with macOS's tags).
- 00:52 reproduced on the Mac on the bootstrap's base build: `run_tests.py -v` over the two files, 0 passed,
  2 failed, the same twelve rows and no other (`build/m4.5e1e2e/q395/mac-run.txt`). A Mac run outside the
  budget: the box cannot show a macOS outcome. Task file for the test-mutator:
  `briefings/task-test-mutator-q395.md` (to send after its lint step's report).

- 00:56 edg-backend report 1 (Step 0 done, nothing failed): five lanes at cd6ffb4c, status empty, binaries'
  sha256 equal in all five; baseline in lane `base` `build/e1e2e-base/{regen,vir}`: 7,439 programs (0
  missing), 3,351 lowering + 554 rejection cases, 0 problems, lint clean on both (glob form for vir);
  frozen binaries `work:build/e1e2e-frozen/`; round trip about 1.5 min; box load 0.25–1.33, 187 G free.
- 00:57 test-mutator-1 told to go (R1, R3, lint step). edg-backend-1 resumed with Task 2
  (`briefings/task-edg-backend-2.md`: the encoder's gated depth-3 half re-read against the record's bullet;
  gate stays closed).

- 01:15 edg-backend report 2 (encoder's half, gate closed): the gated half nearly complete; three things
  built in `encode.cpp` (+33 −5): shape (ii) under the gate, values of depth 3 closed, the element copy
  rejected; snapshot `refs/tmp/e1e2e-edg2` (`44e8248`). Proof with the gate CLOSED: `rejections.py --base`
  identical (2,701 runs, 4,039 lines); regen 7,439 written, vprdiff 7,439 identical. With the gate open
  only `matrix_reject_slice4_staging.c` L20 and L25 change (the flips). No Silicon run at depth 3.
- 01:15 on disk, not yet handed back: il-analyst report 1 (plan, nine questions, the trusted allocation's
  text) and its state file: snapshots `il1` (slice 0: the split pin, mutant fails 8 cases), `il4` (1b: local
  cube, 18 cases through the harness, 3369/554, older outputs identical), `il7` (1c: row and matrix
  arguments, 26 cases, 3377/554). test-mutator report 1: R1 18 passed 0 failed (18 s); R3 2,701 runs 4,039
  lines → `s0/rejected-base.txt`; lint baselines clean (regen 7,439, self-test 3,351; `test_lint_viper.py`
  1,357 OK); the rule plan.
- 01:18 advisor: checkpoint 1 (the record's three-dimension text) and questions 396–399. Taken: 396 as one
  predicate; 397 with "not measured"; 398; 399 held until the lint's variant runs are combined per tied
  group, not per line, with a twin first; report 2 of the lint must list every newly clean line at a
  guard, amount or kept-flag site (those are the owner's under 374).
- 01:19 record 0064 item 13 amended (396, 397, 398: the nested length facts, the index words, one past the
  end, `alloc_arr_struct_<n>_<tag>`). Messages sent: test-mutator (399), il-analyst (396, 398, read
  edg-backend's report 2, Q3), edg-backend Task 3 (`briefings/task-edg-backend-3.md`: 396's predicate, 397,
  the 381 probe at depth 3).

- 01:29 edg-backend report 3: question 396 as one predicate (`whole_value_too_deep`: structure and type
  depth + index steps of the place >= 3, called from `object_value` and the struct-copy routine), 397
  built (dead while the gate is closed), 381 at depth 3 already refused by the encoder; snapshot
  `refs/tmp/e1e2e-edg3` (`8676519`, src/backend only; `encode.cpp` +77 −7 vs base). Gate closed:
  `rejections.py --base` identical, vprdiff 7,439 identical. MEASURED: every whole-value position of an
  element reaches the VIR cell by cell or as an `Aggregate`; `check.cpp` sees none (the encoder's rejection
  is the only one; scope, not soundness). Its Q6 (`t = *p` with `p = &v[i]`): stays accepted (the record
  says so now; a pair with shape (ii)). Record amended with the measured table.
- 01:29 edg-backend Task 4: a throwaway end-to-end probe `e2e1` in lane `edg` (edg3 + the il-analyst's
  latest proved snapshot + gate open): the cube drafts and ten forms as single-file probes (outside the
  budget), the unbuilt forms must stop cleanly, neutrality, real Viper for the lint's third binder.
  il-analyst-1 has snapshots up to `il10` (its state table lists il1, il4, il7 as proved; it has not
  handed back).

- 01:34 il-analyst-1 report 2 and hand-back (context past 350k; 502k tokens used): slice 0 PROVED
  (`refs/tmp/e1e2e-il1`); slice 1 shape (i), a local `T c[N][R][C]`, PROVED at `refs/tmp/e1e2e-il11`
  (alloc, access, scope exit, arguments, loop places, sequencing): 3,391 lowering / 555 rejection cases, 0
  problems; the 40 new cases through `run_tests.py --expect-passed 40` (40 passed, 18 s); 6,702 base output
  files byte-identical; a mutation per sub-step. Older cases changed: rc `e1e2e_rej_matrix_depth3_local`
  removed (now a positive), rc `arr_rej_array_of_arrays_local` re-pointed depth 3 → 4, the text pins of the 8
  `e1e2e_split_*_local_pick_*` cases. `MatLeaf` is a distinct type. Silent sites found and fixed:
  `split_candidates`, `elem_array_var`, `elem_addr`'s middle-level words. Listed limits: a cube cell read in
  a loop invariant or measure refused; no non-`int` cube case; no single-case times. NOT started: 1f (shape
  (ii)). `VIR_CASES_MIN` to become 3391 at this snapshot.
- 01:35 il-analyst-2 launched from the state file and `il11` (`briefings/briefing-il-analyst-2.md`): 1f
  shape (ii) local, 1g invariant reads of a cell (stop if it needs a new assumed fact), 1h cell types, then
  slice 2. Snapshot numbers from il20.

- 01:37 test-mutator-1 report 2 and hand-back (context spent, 355k): R1 18 passed / 0 failed; R3 base
  written; lint item 2 (369, `leaf_value` takes the type's own range) done, tightens only; lint item 1 (the
  table keyed by type) BUILT AND STOPPED at question 357's boundary as ruled: per-table runs combined per
  (declaration, receiver) group; the per-line twin lints clean, the per-group one refuses it (6 problems);
  regeneration (7,439) and self-test output (3,351) clean before and after; on the AUDIT corpus 6,338
  problem lines refused before are clean after (E3b 6,326→588, E3a 356→32, S4 408→224), of which by a
  line heuristic 3,074 at guarded well-formedness sites, 560 at amount sites, 18 at kept-flag sites; no rule
  function at those sites edited; no file went from clean to refused. `test_lint_viper.py` 1,357→1,360 OK;
  five self-tests that pinned the collision as refused now assert clean for right text and refusal for a
  count neither type states. Items 3 and 4 not started; 0 of 10 probes used. Snapshot of the two scripts:
  `refs/tmp/e1e2e-tm-lint2`. **Question 400 to the owner** (below); item 1 stays uncommitted until answered.
- 01:37 test-mutator-2 launched (`briefings/briefing-test-mutator-2.md`): Task A question 395; Task B the
  local cube's tests (cap 30) and lint rules from real text; Task C lint items 3 and 4 (ruling: a change
  at a guard, amount or kept-flag site that only refuses more is allowed, shown by set-diff).

- 01:42 test-mutator-2 report 3: question 395 DONE in the worktree (uncommitted): the twelve `assert` rows
  out of the two originals (a comment in place of each expect row; no line moved; `#include <assert.h>` a
  comment), four new files `matrix_row_truth_const_assert_{linux,macos}.cpp` and
  `…_assert_c_{linux,macos}.c`. Departure: in the two `static`-local functions the `assert` line became a
  cell read (`k = sm[1][0];`) because an unreferenced `sm` adds two front-end warnings. Lane `work`, frozen
  build: 4 passed, 0 failed, 2 skipped (the macOS files); `--check-headers` 6,713 ok; `rejections.py --base`
  differs only by these files (2,703 runs, 4,039 lines). **Mac, 01:42 (worktree build of 20:41 local, gate
  closed): 4 passed, 0 failed, 2 skipped (the Linux files)**: `q395/mac-run-2.txt`. So both platforms pass.
  test-mutator-2 resumed: README line for the four files, then Task B1 (B2 waits for e2e1), then C.

- 01:50 test-mutator-2 report 4 (part 1): README names the four 395 files; **B1 written, none run**: 28 new
  files (cap 30): 9 positives, 15 twins, 3 pins, S5's finding-5 twin `matrix_member_split_cell_wrong.c`;
  the staging pin's L20 row flipped to a comment (L25 untouched); `--check-headers` 6,741 ok (run on the
  Mac, python only: outside the briefing). Unchanged lint over il11's 40 cube self-test files: 379 problems
  (no rule for `alloc_arr_mat_*` or a three-binder quantifier yet). Rulings sent: B2 now from the il11 text,
  re-checked against e2e1's C-level text when it exists; no pin for an invariant read of a cube cell (1g is
  building it); the matrix truth test `if (c[i])` is `array_address_null_test` (measured by edg-backend;
  record amended); one more pair for `bool`, enum and pointer cubes.
  e2e1 (edg-backend Task 4) still running at 01:50; il-analyst-2 at snapshot il22 (1f-1).

- 01:54 **Owner: "400: accept as built"**: lint item 1 (the table keyed by type) stays. test-mutator-2 told;
  its residue (Rule A's understated 1, the union looseness) may be tightened in Task C; the two-receiver
  passing fixture is owed; the audit read checks the equivalence with single-type files.

- 01:57 edg-backend report 4 (e2e1, throwaway, lane `edg`; edg3 gate open + il7): NO mismatch, no internal
  error, no wrong verdict, both modes alike. The cube draft verifies (6 s), its twin gives one
  `out-of-bounds` at L13 in the third index's words; init/zero fill, `&c[i][j][l]`, a row and a matrix as
  arguments verify with failing twins; the three index messages; `uninitialized`. Unbuilt forms (a loop in
  a cube function, shape (ii), `int a[][2][3]`, a global cube, a cube member) all exit 2 at a C line in
  under 40 ms. Gate-open regen: 7,439 identical; `rejections.py --base`: only
  `matrix_reject_slice4_staging.c` differs (L20 no row; L25 two `unsupported_expression` rows). COST: a row
  or matrix of a fully initialized `[2][3][4]` cube passed to a range callee: 125–190 s (load 80–90).
  Unchanged lint over the 14 probes: 76 problems per mode (the `alloc_arr_mat`/`zero_arr_mat` methods and
  the three-binder scope-exit rows). edg-backend-1 at 511k tokens: its next task goes to a fresh instance.
- 02:00 audit snapshot `refs/tmp/e1e2e-a1` (`a5995ae1`) composed by me from refs: base + `src/backend` of
  e2e1 (edg3, gate OPEN) + `src/vir`, `src/viper` of il11 + the two lint scripts of tm-lint2 + `tests/` and
  record 0064 as in the worktree at 01:58. Shipped to lane `audit`, built (51 s), status empty. Audit
  worktree `.claude/worktrees/m4.5e1e2e-audit` (source only).
- 02:02 **audit round A1 launched** (`briefings/briefing-auditor-A1.md`): the lint step (items 1, 2), 395's
  files, the encoder's half, slice 1 shape (i). test-mutator-2 told of e2e1's text and the cost (smaller
  cubes in the pass tests before the first run).

- 02:05 test-mutator-2 report 4 (part 2): B1 now 30 files (the cap), none run: the cells pair (`bool`, enum,
  pointer cubes), the matrix null-test rows, every call or loop test on `int c[2][2][2]`; header check in
  the lane 6,743 ok. **B2 done**: `lint_viper.py` +49 −10: `alloc_arr_mat_*`/`zero_arr_mat_*` pinned by
  name with generated clause sets (nested length facts only; the flat form refused), `canonical_inner_binder`,
  the prefix tuples; the three-binder row rules already existed. `test_lint_viper.py` 1,360→1,370 OK; il11's
  40 cube files 379 problems→clean; e2e1's 14 C-level files 76→clean per mode; 25 + 140 mutants all
  refused; regen 7,439 and self-test output still clean; the audit-corpus lists byte-identical to r2. Ref
  `refs/tmp/e1e2e-tm-b2c`. Loop-place rows have only self-test text so far.
- 02:06 joined snapshot `refs/tmp/e1e2e-j1` (`d9d0ae64`) composed by me: a1's src (edg3 gate open + il11) +
  scripts and tests of tm-b2c + record 0064. **edg-backend-2 launched** (`briefings/briefing-edg-backend-2.md`,
  Task 5): ship to `work`, build, regen + vprdiff, self-test compare, `rejections.py --base`.
  test-mutator-2 (369k tokens) idle until j1 is built; then it runs B1 once, timed, and the lint.

- 02:11 edg-backend-2 report 5: **joined proof j1 in lane `work`** (HEAD `d9d0ae64`, status empty, build 50
  s): regen 7,491 written, 0 missing; **vprdiff vs baseline: 7,439 identical, 0 differences**; 52 new entries
  (26 cube programs × 2 modes); VIR self-test 3,391 / 555, 0 problems, all 6,702 baseline files identical, 80
  new; `rejections.py --base` (2,711 runs, 4,061 lines) differs exactly by (a) question 395's six files,
  (b) the staging pin (L20 no row; **L25 two `unsupported_expression` rows per mode where the header
  registers `unsupported_type`: not flipped, left**), (c) the four new cube pins, every row as registered.
  `VIR_CASES_MIN` must become 3391 at this snapshot (not changed yet). Not run there: Silicon on any cube
  program, the lint, `run_tests.py`.
- 02:11 test-mutator-2 told to run, once and timed, the lint over j1's regen and self-test output and the
  cube's 30 tests; a failure is classified and reported, no `expect:` line edited in that turn.

- 02:15 test-mutator-2 report 5 (on j1, lane `work`): lint over j1's regen (7,491) and self-test output
  (3,391): 0 problem lines; `test_lint_viper.py` 1,370 OK; the first C-level cube LOOP text accepted with no
  rule change; 1,224 one-line mutants of the 28 cube programs' three-binder rows all refused. **The cube's
  30 tests, first run, both modes, one invocation (27 s wall for 104 runs, load 55): 102 passed, 2
  failed**; 29 of 30 files as registered (every analogy-based expectation came out as registered; no twin
  verified, no positive errored). The failure: `negative/matrix_depth3_shapes_wrong.c`, both modes, a
  test-side defect (the designed `out-of-bounds` at L14 is reported; the front end also warns #550 `b` set
  but never used at L12). No `expect:` line edited. No per-test times (one invocation).
- 02:16 test-mutator-2 stopped by me (context spent; it reported background work of its own still running).
  **test-mutator-3 launched** (`briefings/briefing-test-mutator-3.md`): Task D (the approved one-line
  program fix of that twin: line 15 reads `b` too; one re-run) and Task C (the rest of the lint step, with
  item 1's residue and the two-receiver fixture).

- 02:55 **AUDIT ROUND A1 back** (53 minutes; 580k tokens; `auditor-report-A1.md` saved from the hand-back;
  probes copied to `build/m4.5e1e2e/audit-A1/` (769 files) with its Mac scratch): **no blocking finding; no
  wrong program verified and no exit 3 in 384 runs** (41 verified, 94 errors, 249 rejected); **lint item 1:
  "stands"** (differential over the 228 corpus files with newly clean lines: 6,262 line numbers, 0 that the
  base lint on the unit cut to one type does not leave clean). Should-fix: (1) the staging pin's L25 tag,
  and with the gate open `check.cpp` is the only refusal of every unbuilt depth-3 form (58 forms, all exit 2
  at a C line), messages still say "slice 4"; (2) the #550 warning in `matrix_depth3_shapes_wrong.c`; (3)
  no C-level pin or twin for: the unbuilt forms, the invariant-read refusal, the alias traps through a
  cube, the reach rule, sequencing in the first and second index; (4) lint item 2's residue (an enumeration
  leaf tested only by `lo <= 0 <= hi`; a literal outside the type; fields outside the fixed table). Notes:
  the snapshot's lint had no cube rule (landed since, B2); a stale comment; `sizeof(struct W[2])` open
  before shape (ii) has rows (sound); 396's predicate misses no position found; two lint notes not of this
  diff (plain-atom site untied: 380's family; `G2.cpp` verifies and its Viper draws 5 lint problems under
  both lints); 395: no row lost. NOT reproduced by it: any source mutation, the byte-identity runs,
  `rejections.py`, the 40 cases through Silicon, `test_lint_viper.py`, macOS. NOT read: the bodies of
  `selftest_cases38.inc`, `lower.cpp`/`encode.cpp`/`check.cpp` outside the hunks and the functions it names.
- 02:56 **Commit 8 `b4c4966a`** on the branch: the tree of `refs/tmp/e1e2e-tm-q395a` exactly (lint items 1 and
  2; question 395's six test files; 8 files, +611 −92; no `src/`), parent `cd6ffb4c`; `git reset -q` after
  the ref moved (working files untouched). The audited snapshot's versions of those 8 files are identical.
- 02:57 findings passed on: to test-mutator-3 (findings 6, 4, 3c–e as tests from the auditor's probes, 10);
  to il-analyst-2 (finding 1's texts and per-form list at its last slice; 1g against the five probe forms;
  the `t = *p` pair). Finding 1's pin and finding 3a wait for the commit's built set.

- 02:56 il-analyst-2 report 3 (read from disk; it did not hand back): **slice 1 COMPLETE at
  `refs/tmp/e1e2e-il47`**: shape (ii) (a local `struct W v[N]` with a matrix member: allocation, access,
  scope exit, arguments, `p = &v[i]`, loops, sequencing, 392's family), 1g (invariant and measure reads of
  a cell, both shapes: BUILT, no new assumed fact), 1h (`bool`, enum, pointer cells). 3,498 lowering / 571
  rejection cases, 0 problems; the 147 `e1e2f_*` cases through the harness (147 passed, 40 s); 6,702 base
  outputs byte-identical; five mutations. `VIR_CASES_MIN` → 3498. Removed older rc cases:
  `e1e2e_rej_local_array_of_structures_with_a_matrix_member`, `e1e2f_rej_cube_cell_in_loop_invariant`. A
  silent site found and fixed (`ap_perm` passed no leaf path). A new `check.cpp` Store rule by type and
  path. Limits: a fill loop then a read is `uninitialized` (as at two dimensions); a scalar member's write
  in a loop reaches the matrix leaf (reach by field). Its two wording questions: kept as emitted.
- 02:58 il-analyst-2 STOPPED by me (past 350k; it was in mid-turn: its last words "Now the refusal cases",
  acting on my queued message; the worktree's `src/vir` and `src/viper` checked equal to il47 at 02:58).
  Audit snapshot `refs/tmp/e1e2e-a2` (`93761421`) = j1 + il47's `src/vir`, `src/viper`; shipped to lane
  `audit`, built (47 s), status empty, gate open; the audit worktree moved to it.
- 03:01 launched: **il-analyst-3** (`briefings/briefing-il-analyst-3.md`: slices 2, 3, 4 from il47; snapshots
  from il60); **audit round A2** (`briefings/briefing-auditor-A2.md`: the rest of slice 1 and the cube's
  lint rules); **edg-backend-2 Task 6**: end-to-end probe e2e2 (j1 + il47, lane `edg`): shape (ii), invariant
  reads, cell types, whole values, the unbuilt forms; real Viper for the lint's shape (ii) rules.

- 03:13 edg-backend-2, interim message on e2e2 (j1 + il47): of 70 probes × 2 modes so far NO probe verified
  where it must fail; whole values rejected at their C lines; the six unbuilt forms exit 2 at a C line;
  steps 3 and 4 clean (7,439 identical; self-test 3,498 / 571 / 0; rejections as j1). **Two probes end in
  exit 3 by Silicon's 300 s timeout** (fail closed, no verdict): `*p = t; u = *p;` with `p = &v[i]`,
  symbolic `i`, a 5-cell `struct W` (positive and twin, both modes); the read-only `struct W t = *p;`
  verifies in 30 s. A smaller variant is running. So question 396's "through a pointer: accepted and right"
  is measured for the read only; the write through a pointer is a COST limit to list (pending report 6).

- 03:30 edg-backend-2 report 6 (e2e2 done; lane `edg` back on edg3, gate false): 70 + 11 + 6 probes × 2 modes:
  no probe verified where it must fail, no internal error; the draft member pair behaves as drafted; shape
  (ii), invariant reads (cube and `v[0].m[1][1]` row for row alike), measures, cell types, whole values
  (rejected at the C line), the six unbuilt forms (exit 2 at a C line): all as expected. **The one exit 3 is
  cost:** `*p = t; u = *p;` through `p = &v[i]`: no verdict in 300 s; with `--timeout=1200` (c23) the
  positive verifies in 532 s, the twin fails at its postcondition in 541 s. Record 0064 gained "Costs
  measured, listed". Neutrality: 7,439 identical; self-test 3,498 / 571 / 0, base files identical;
  rejections as j1. LINT (j1's scripts) over the kept Viper: cube and depth-2 probes clean; shape (ii)
  probes: the allocation and zero methods and the scope-exit rows (no rule yet), and a NEW KIND:
  "`old[label]` outside item 8's loop conjuncts" on every loop over a shape (ii) object (15 files): a
  kept-flag-shaped row, i.e. question 357's boundary → **question 401** when the test-mutator reaches
  shape (ii)'s lint rules. Not run: c++20 of w7 with the long timeout; quiet-box times.

- 03:31 advisor on question 401 (the lint's kept rows on loops over shape (ii)): NOT ruled yet; two things
  unmeasured. Taken: (1) edg-backend-2 Task 7 measures j1's lint over il47's whole self-test output, by kind
  and case family, and lints each later il snapshot; (2) the ordinary rules for shape (ii) (allocation, zero
  fill, scope exit) are written FIRST, then the loop files re-linted with no further edit: clean → 375's
  case, with three refusing twins; `old[label]` lines remain → 383/384's case: `check.cpp` refuses a loop
  over such an array. Also: the authority for 401 is the overnight rule (375 was never the owner's answer);
  the change in its own functions; the next audit round reads it; the three-dimension lint rules go ahead
  of the lint step's remaining items.
- 03:33 test-mutator-3 report 6 (it had finished before my reorder reached it; stopped by me at 439k
  tokens right after): **Task D done** (`matrix_depth3_shapes_wrong.c` L15 reads `b` too: passes both modes,
  18 s). **Task C done as far as it goes**: closed by tightening, each with a twin on real text: 380
  (unquantified length conjuncts must be a count an allocation states), 379 (loop-invariant and marked rows
  tied to the range's length facts), 373 a–c; finding 4 (an enumeration's range consistent across the
  unit; a literal inside the field's range); finding 6's comment; the two-receiver fixture. TWO ADMISSIONS
  (neither an amount, guard or kept-flag rule by its account): 390's shape 1 (an element copy whose source
  is an element of a global array: `bound_locals` `decay_roots`; it says the rule is wider than its text:
  it also covers matrix globals) and finding 10b (`lint_globals`: the five-globals unit G2 now clean). Not
  closed, listed: Rule A's length 1, the union looseness, 390's shapes 2–6, the scope-exit completeness
  rule, the `ensures` amount tie. Proof: `test_lint_viper.py` 1,370→1,385 OK; `test_run_tests.py` 1,287 OK;
  headers 6,753; the lint over j1's regen (7,491) and self-test output (3,391): 0; audit corpora 1,536→1,514
  problem lines, NEW 0, GONE 22 (the admission of shape 1). **Finding 3's twins: 10 new files** (alias
  traps through a cube, loop reach, sequencing in the first and second index), run once on j1, all pass
  (21–32 s). Two older lint self-tests edited (none relaxed). 8 of 10 probes used. A FAIL-CLOSED FALSE
  ALARM found: after a loop whose body passes `c[i]` to a range callee, a true claim about ANOTHER cube
  fails (reach by field); removed from its positive, saved in `lint3/removed_other_cube_by_callee.c`.
  Snapshot `refs/tmp/e1e2e-tm-d16` (= j1 + scripts and tests); the worktree's scripts and tests equal it.
- 03:34 **test-mutator-4 launched** (`briefings/briefing-test-mutator-4.md`): Task E (shape (ii)'s ordinary
  lint rules, then the measurement that decides 401), Task F (shape (ii), invariant-read and whole-value
  tests, cap 40; the false-alarm pin). The lint diff of Task C and Task E is NOT audited yet: round A3.

- 03:39 edg-backend-2 report 7 (measurement; j1's lint over il47's self-test output, 3,498 cases): **676
  problem lines, all in the 85 `e1e2f_wmat_*` cases** (shape (ii)); none of the 3,351 older cases and none
  of the 62 cube cases (loops, invariants, measures, cell types) draws a line. Four kinds, the same four as
  the C-level e2e2 probes: allocation method (85), zero fill (69), `forall` outside the shapes "no local
  matrix of this method" (455), `old[label]` (67 lines in 26 loop/invariant/measure cases). Every
  `old[label]` line is the same Viper line as a `forall` line, and by its reading of the lint the kept-row
  line is emitted whenever the row on that line is not accepted: the refusal follows from the unrecognised
  allocation (READ, not tested: test-mutator-4's Task E2 is the experiment). `lintmeas/lintmeas.sh <name>
  <vir-ref> <scripts-ref>` is its standing tool for each later il snapshot. Lane `edg` back on edg3.

- 04:01 il-analyst-3 report 4 and hand-back (453k tokens): **slice 2's first part PROVED at
  `refs/tmp/e1e2e-il81`**: a row parameter whose row is a matrix in code (2a) and in contracts (2b: the
  contract read `a[e][e2][e3]`; `same_elem_base` now compares every index step), `owns_range`/`reads_range`
  over matrices with calls and returns (2c: a distinct `RLeaf`; `range_leaves` and `leaves_of` now stop
  loudly on a matrix where they wrapped it silently as a scalar leaf), the tie of 367 (2f). 3,529 / 581, 0
  problems; the 31 new cases through the harness (31 passed, 9 s); 6,702 base files identical; seven
  mutations. Re-pointed: rc `arr_rej_pointer_to_array_parameter` (cases28) to depth 4. **An exit 3 found
  and fixed**: two calls of a callee that owns a matrix range in one expression. NOT built, refused by
  `check.cpp`: loops in a function that holds a matrix range; two places in one contract with a matrix
  range; ranges over `struct W`; slices 3 and 4. `VIR_CASES_MIN` → 3529 at il81.
- 04:01 **il-analyst-4 launched** from il81 (`briefings/briefing-il-analyst-4.md`): 2g loops over a matrix
  range, 2h two places in one contract (pairing rows, alias traps), 2i ranges over structures with a matrix
  member; snapshots from il90. edg-backend-2: `lintmeas.sh` on il81 with tm-d16's scripts (report 8).

- 04:06 edg-backend-2 report 8 (measurement: tm-d16's lint over il81's self-test output; 3,529 / 581 / 0):
  every older case (3,351), every cube case (62) and the 8 `e1e2f_mp_*` cases CLEAN; 975 problem lines =
  the known 676 of the 85 shape (ii) cases + 299 in the 23 `e1e2f_mprange_*` cases, in two NEW kinds: N1
  (216: a three-binder range row whose inner bound "no length fact of this `requires` states") and N2 (83:
  the two-level length fact of a matrix row parameter is not the one-level form the recogniser takes). No
  kept-flag or guard site; 48 of the N1 lines are `reads` rows with an amount, but N1 is the same row
  shape whatever the row's kind. Read, not tested: N2 causes N1. For the test-mutator after Task E.

- 04:10 **AUDIT ROUND A2 back** (71 minutes; 621k tokens; `auditor-report-A2.md` saved from the hand-back;
  probes copied to `build/m4.5e1e2e/audit-A2/`, 1,481 files, with its Mac scratch): **no blocking finding;
  930 runs, no wrong program verified, no internal error**; 15 runs exit 3, each the driver's own timeout.
  The matrix-leaf clauses of `alloc_arr_struct_<n>_<tag>` are the record's; no second site of the `ap_perm`
  kind found; the 107 new cases each give their header's verdict through Silicon; A1's 6,782 self-test files
  byte-identical on this build. Should-fix: (1) the staging pin's L25 (as A1); (2) the #550 warning (fixed
  since); (3) no C-level test for shape (ii), the invariant reads, the cell types (Task F), the new
  `check.cpp` Store rule unreachable from C (pinned by a self-test case only), and the self-test's element
  shapes are only `{n, m}`, `{m, n}`, `{p, m}`; (4) COST: one initialized array of `struct WM` beside an
  initialized structure local of the element type passes 300 s (273–408 s); a six-leaf element with a
  20-value initializer likewise. Notes: (5) the lint's `norm_viper` drops grouping parentheses, so a
  regrouped allocation clause lints clean (older than this session; no verdict found that it flips); (6)
  the lint refuses shape (ii)'s text (no rule yet); (7) the cube's lint rules refuse 16 mutants over other
  cell types; (8) two `check.cpp` backstops not reachable from C (`place_through_index` and `ReportAt`; a
  compound literal's hidden object); (9) message wordings and a stale text at `check.cpp:647`; (11)
  `--strict-init` cannot declare a shape (ii) local without an initializer (older rule). Its mistake,
  disclosed: `cerastes-vir-selftest --help` wrote 6,996 files into the lane's root; it moved them under
  `build/audit-A2/vir`; lane status empty. NOT reproduced: any source mutation, byte identity against the
  base, the regeneration, `rejections.py`, `test_lint_viper.py`. NOT read: `lower.cpp` and `check.cpp`
  beyond the hunks and the functions it names, the case bodies, `encode.cpp`.
- 04:12 passed on: to il-analyst-4 (finding 3's three element shapes with the two mutations re-run on them;
  finding 8's two backstops; the stale text; the cost rule for its cases); to test-mutator-4 (the audit's
  table of probes fit to become tests; the cost rule; finding 5 as a tightening or a listed gap). Record
  0064 gained the single-array cost paragraph.

- 04:37 test-mutator-4 report 7 (343k tokens): **Task E done and question 401 settled by measurement**: with
  the allocation rule for a matrix leaf (and its zero fill, nested length facts read on raw text, the leaf
  key) every shape (ii) loop file is clean; the `old[label]` kind disappears with the allocation rule alone
  (26 il47 files, 30 e2e2 files); NO edit in `index_row_problem`, the kept-row tests or any kept-flag, guard
  or amount function; the three kept-row twins on real loop text are refused. Set-diffs: j1's regen and
  self-test output 0→0; il47's whole self-test output 676→0; e2e2's 142 files 692→0; the six audit corpora
  identical. 3,165 + 11,279 mutants of real text all refused. An element with TWO matrix members is refused
  by the lint (no real text yet). **A2's finding 5 tightened** (raw text with grouping for the array
  allocations, zero fills and `alloc_arr_struct_*` leaf rows; the regroup mutants 0/30→30/30 refused); still
  open and listed: `alloc_struct_<n>_<tag>` and `copy_arr_<t>` compare normalized text (57 of 85 regrouped
  mutants pass). `test_lint_viper.py` 1,385→1,405 OK. Two hand-written fixtures' clause lines regrouped.
  Ref `refs/tmp/e1e2e-tm-e5`. Task F not started.
- 04:38 joined snapshot `refs/tmp/e1e2e-j2` (`0bf07db5`) composed by me = a2's src (edg3 gate open + il47) +
  scripts and tests of tm-e5 + record. edg-backend-2 Task 8: the joined proof j2 in lane `work`.
  test-mutator-4: Task F (writes; the lane is held until j2 is proved).

- 04:44 test-mutator-4 report 8 and hand-back (408k tokens; stopped at its limit): **Task F written, NOT
  run**: 34 files (cap 40): `tests/memory/matrix_depth3_member*.c` (13 positives) and their twins and pins
  under `negative/`, the member draft pair moved in verbatim, the whole-values pin (six rejected positions
  with a through-pointer read as its twin), `negative/matrix_depth3_loop_reach_false_alarm.c` (record item
  10's reach by field). Element `struct W { int n; int m[2][2]; } v[2]`, zero-filled or uninitialized
  arrays (the cost rule). On the Mac it ran `run_tests.py --check-headers` (6,787 ok) and native `clang
  -Wall -Wextra -Werror` over the 13 positives (python and the system compiler; no project binary). Three
  program-only defects fixed before any run. NOT written: the two-matrix-member lint rule; six-leaf and
  `a[6]` elements; the copies through a pointer (long-tier candidates); the nested structure beside a
  matrix; the "forms not built" pins; the two-row invariant twin. Snapshot `refs/tmp/e1e2e-tm-f1` (base j2).
- 04:45 **test-mutator-5 launched** (`briefings/briefing-test-mutator-5.md`): G1 run Task F's 34 files once on
  j2 when the lane is free; G2 the lint rule for two matrix members (and the other two element shapes); G3
  slice 2's lint rules (the two-level length fact; three-binder range rows); G4 slice 2's tests (later).
  il-analyst-4 is at il104 (2g, loops over a matrix range, proved at il94 by its state table).

- 04:45 edg-backend-2, interim on Task 8: **joined proof j2 in lane `work`** (HEAD `0bf07db5`, status empty):
  regen 7,511 files; **the 7,439 existing programs identical to the baseline**; against j1's regen only
  `matrix_depth3_shapes_wrong` differs (the test file was changed: Task D); VIR self-test 3,498 / 571 / 0,
  baseline and j1 files byte-identical; rejections as j1's record; the lint of the lane's tree: 0 over the
  regen (7,511) and 0 over the self-test output (3,498). `VIR_CASES_MIN` → 3498. Report 9 to follow.
  test-mutator-5 told the lane is its own: G1 (Task F's 34 files, once, timed).

- 04:46 edg-backend-2 report 9 (j2, in full): as its interim; 36 new programs reach Viper (72 entries);
  the ten audit twins are not rejections; nothing else of the cube's Viper changed between il11 and il47.
- 04:47 **audit round L3 launched** (`briefings/briefing-auditor-L3.md`), the LINT ONLY: the diff
  `93761421..d1957893` of `scripts/lint_viper.py` (+388), its self-test (+575) and fixtures = Task C (with
  its two admissions), Task E (shape (ii)'s allocation rule, on which 401 rested), finding 5's tightening.
  Snapshot `refs/tmp/e1e2e-tm-f1` shipped to lane `audit` (no rebuild needed: its src is a2's), the audit
  worktree moved to it. Its first checklist point is an EXPERIMENT on 401's claim (remove the matrix-leaf
  admission: do the `old[label]` lines return?). This read stands in for the owner's eye on question 357's
  boundary overnight.
- PLAN OF THE REST (my reckoning at 04:47, 4 h 17 in): Commit 9 = three dimensions through slice 2, cut when
  slice 2 is complete (il-analyst-4: 2h and 2i left), its lint rules and tests exist (test-mutator-5: G3,
  G4), a joined proof j3 has passed and an audit round A3 has read il47..j3's lowering. That lifts the
  staging pin's L25 by slice 2 itself (no tag flip). Slices 3 and 4 (globals, `static` locals, members) do
  not fit before the twelve-hour mark (12:30 UTC) with the close-out (about 2.5 h): to be put to the
  advisor at the split point after Commit 9.

- 05:00 il-analyst-4 report 5 and hand-back (421k tokens): **slice 2 through 2h PROVED at
  `refs/tmp/e1e2e-il110`** (`VIR_CASES_MIN` → 3618; 3,618 / 581 / 0; all 267 `e1e2f_` cases pass; base
  outputs identical; against il81 one output changed by design). 2g loops over a matrix range (il94: a new
  Param branch of `inv_row_elem` with NO bound rows, framed only through `inv_read_at`; `range_row_amount`'s
  `same_leaf` compares `cells2`); the A2 items (il97: 27 cases for the three element shapes, il22m fails 21
  of them, il39m2 fails 8; the two backstops; the refusal text); 2h two places in one contract (il110: the
  same-type slot row compares first CELLS since Silicon cannot prove it from a row slot; six alias traps as
  failing cases; forwarding; one call expression). Removed rc cases by name: `e1e2f_rej_mprange_loop`,
  `e1e2f_rej_mprange_two_pointers`, `e1e2f_rej_mprange_beside_a_cell_atom`. NOT started: 2i.
- 05:02 audit snapshot `refs/tmp/e1e2e-a3` (`c260a8b0`) = tm-f1 + il110's `src/vir`, `src/viper`; shipped to
  lane **`edg`** (lane `audit` is L3's), built (48 s), status empty, gate open; second audit worktree
  `.claude/worktrees/m4.5e1e2e-audit3`. **Audit round A3 launched** (`briefings/briefing-auditor-A3.md`):
  slice 2's lowering, il47..il110.
- 05:06 **advisor, the split (checkpoint 3) → QUESTION 402, taken on the overnight rule:** the lowering
  STOPS at il110; 2i, slice 3 and slice 4 are not begun and nothing is built ahead; Commit 9 = three
  dimensions through slice 2. Its other points, taken: a closing short audit read is budgeted (the end is
  nearer 12:00 than 11:00); il110's self-test output is linted now for kept-flag lines on the loop cases;
  the encoder's gate is to be split by position if that fits 30 minutes (then unbuilt forms keep the
  ENCODER's rejection and the record's sentence stays true; else the record is amended and `check.cpp`'s
  tags pinned; never an edit of the staging pin's L25 tag); **a clock: if slice 2's joined proof, tests and
  A3 are not all in hand by about 08:30, commit slice 1 only and leave slice 2 in its proved refs**; a
  lowering instance for bounded duties; C-level text of slice 2 for the test-mutator before A3 reports; my
  own writing starts now; this session's reports get committed under `internal/pending/m4.5e1e2e/`; when
  L25 lifts the staging file has no row left: retire it, list it for the owner; grep the new tests for
  platform macros (done 05:08: of 78 new test files only question 395's four use `assert`).
- 05:09 edg-backend-2 Task 9, in lane `il` (not `edg`): A the lint over il110's existing self-test output;
  B the gate split by position (30-minute box; snapshot edg4 if built); C the end-to-end probe e2e3 of
  slice 2. **il-analyst-5 launched** (`briefings/briefing-il-analyst-5.md`): the list of standing depth-3
  refusals by form and their texts re-pointed (no behaviour change), then stand by for A3's fixes; lane
  `il` is not its own until edg-backend returns it.

- 05:10 the user pages written in the worktree (uncommitted): `memory.adoc` gained "Three dimensions"
  (`[#three-dimensions]`), the two not-yet lists and the element-structure paragraph updated;
  `verifying.adoc` (two sentences); `error-messages.adoc` (the third index's wording). The row-parameter
  paragraph is to be checked against e2e3 and A3 before the commit. No new doc example file.
- 05:11 edg-backend-2, Part A of Task 9 (tm-f1's lint over il110's whole self-test output, 3,618 cases; 1,255
  problem lines in `lintmeas/il110-vir.txt`): CLEAN: all 3,351 older cases, the 62 cube, 85 `wmat`, 8 `mp`
  cases, and the A2 shapes `wm_*` (10) and `wn_*` (6). The 11 `wd_*` cases (two matrix members): 109 lines,
  the known refusal. All other lines (1,146) are in `mprange` (23/23 cases), `mpair` (34/34) and `mploop`
  (27/28) and are ONLY the kinds N1 (832) and N2 (314). **Loops: no line on an `invariant` line; the 331
  invariant rows of the loop cases, 115 of them `old[label]` kept rows, are all accepted as they are; no
  guard site; the 88 amount rows draw the same N1 text.** So slice 2's lint needs only the two-level length
  fact and the three-binder range rows: ordinary work, no question.

- 05:13 test-mutator-5 report 9: **G1: Task F's 34 files, first run on j2, both modes, serially: 30 of 34 as
  registered; no twin verified, no positive errored.** The 4 failures are test-side, one cause (#550 `v`
  set but never used): `matrix_depth3_member_sequencing.c`, `negative/…_sequencing_unsequenced.c`,
  `negative/…_cells_wrong.c`, `negative/…_loop_index_high.c`; in each the verdict is the registered one. No
  `expect:` line touched. Times with 12–15 s of start-up at loads up to 160: over 60 s
  `matrix_depth3_member_pointer.c` (60.7 s); over 120 s `negative/…_loop_invariant_entry.c` (126.6 s at load
  160). Lint: the 34 files' Viper clean; j2's regen 7,511 clean; self-test output 3,498 clean;
  `test_lint_viper.py` 1,405 OK. G2 (two matrix members): the refusal removed in `aggregate_array_problem`;
  the audit's two real files and three new real fixtures clean; `PartETwoMatrixTests` 15 tests (14 passed
  at its one run; the fifteenth's own count fixed, not re-run); one older self-test that pinned the refusal
  removed. Told: apply the four program-only fixes and re-run them; re-time the 126 s test; finish G2's
  proof against il110's `wd_*`, `wm_*`, `wn_*` cases; then G3.

- 05:17 il-analyst-5 report 6 (hand-back; waits for lane `il`): duty 1 done on the Mac at
  `refs/tmp/e1e2e-il120` (text only: `check.cpp` 29 lines, `lower.cpp` 10, cases 21; compiled; conditions
  (b)–(e) NOT RUN): a 19-row table of the standing depth-3 refusals by form (site, line, text, the tag
  `unsupported_expression` for every `check.cpp` refusal, the pin or "none"); the slice numbers gone from
  the texts; `local_array_reason`'s text was WRONG for a global or member `struct W` array (it said the
  element was at fault) and now says the place is not built; one new rc case (unrun). Its questions: (1) a
  `check.cpp` backstop for a guarded range atom over matrices (397: the encoder alone refuses it today): to
  be added with A3's batch, with its rc case; (2) truth tests, `return c[i][j];` and the whole-value
  positions rest on the encoder alone (known; pins take the encoder's tags); (3) texts that name plan parts
  ("Part F", "Part D", "Part C2's slice 3") left as they are; (4) for the planning: `row_whole_argument`'s
  `GlobalAddr` and `MemberAddr` branches would accept a cube global or member and are unreachable only
  because the declarations are refused; `holds_matrix_range` is unused.

- 05:20 edg-backend-2 report 10 (381k tokens): Part A as its message. **Part B BUILT: the encoder's gate
  split by position**, `refs/tmp/e1e2e-edg4` (`12de854b`, src/backend only): `array_vtype` takes a
  `DepthSite`; Local and RowParam OPEN; StructRange, Static, Member and Literal CLOSED, each rejected by the
  encoder at its C line with its channel's tag (`unsupported_annotation` for the range atom,
  `unsupported_type` for a global, a `static` local and a compound literal, `unsupported_declaration` for a
  member). Proof in lane `il` on `refs/tmp/e1e2e-a3e4` (a3 + edg4): regen 7,577, vprdiff 7,439 identical to
  the baseline and 7,511 identical to j2's; rejections differ from j2's record only by the new whole-values
  pin and the staging flip; a probe per position. **The staging pin's L25 VERIFIES with slice 2 in the
  tree** (its form is built: the planned flip; the file then has no row: retire it). **Part C, e2e3 (slice 2
  end to end, a3e4): no probe verified where it must fail, no exit 3**; the row-parameter draft pair as
  drafted (16 s; `postcondition` L14); the three spellings and a typedef'd one; each index with its words;
  `reads_range`; calls; forwarding; loops with a cell in the invariant; two ranges (one cube twice:
  `permission`); a range beside a cell of the same cube: `permission`. Kept Viper in `e2e3/vpr/`. Lane
  `il` back at il110. NOT audited: the edg3→edg4 encoder diff (the closing short read).
- 05:20 record 0064 item 13 gained "As built in the continuation's fourth session" (the built set, the
  encoder's switches and tags, the first-cells pairing row, the invariant read without bound rows).
  il-analyst-5 resumed: il120's proof, the format check, the 397 backstop. test-mutator-5 told (queued):
  e2e3's results for G4, the staging file retired with G4, the pins' tags from measured runs.

- 05:28 il-analyst-5 report 7: **`refs/tmp/e1e2e-il121` PROVED** (text re-pointing + the 397 backstop; 3,618
  lowering / 584 rejection cases, 0 problems; the outputs of il120 and il121 identical to il110's by sha256
  over 7,236 files; `format.sh --check`: 94 files conform, at both trees; three mutations). Its new rc
  case's fragment was a guess and wrong at the first run: fixed in the case, not the code (the text emitted
  for `p[e].m[j][l]` in a contract is the older heap-read text, misleading for this form: listed). The
  backstop refuses a guarded range atom over matrices or over structures with a matrix member in
  `range_sites`; cases for `||` only; the `?:` arm and `reads_range` are UNPROVED (to add with A3's batch).
  Rows 1–4, 7 (cube literal), 8, 9 of its table are behind an encoder rejection (measured); rows 5, 6,
  10–19 and the `(struct W[2]){}` literal were not probed against the split. `VIR_CASES_MIN` 3618.

- 05:55 **AUDIT ROUND L3 back** (the lint only; 68 minutes; 471k tokens; `auditor-report-L3.md` saved;
  probes and its tools copied to `build/m4.5e1e2e/audit-L3/`). Verdicts: **question 357's boundary: NOT HELD
  at one place, by effect** (admission (1), `bound_locals`' `decay_roots`: kept-flag-shaped `assert` rows
  over two member steps below a slot of a global array, refused before, are clean; synthetic text: the
  lowering emits no such chain; and a matrix global's row is tied to another structure's count); admission
  (1) "stands with a change"; admission (2) "stands with a change"; **the rules of (E) "stand"**: the claim
  behind 401 reproduces under three ablations (matrix-leaf rule removed → the `old[label]` lines return),
  59,869 mutants over shape (ii): 57,659 refused, the 2,210 clean are the OLDER row grammar (same on the
  cube and on two-binder rows at A2's snapshot). **FINDING 1, BLOCKING, older than its diff: in COMMIT 8's
  item 1 (the table keyed by type, which the owner accepted on round A1's "stands")**: in a unit with two
  allocation tables a per-table run stops at a `program_start` group it cannot read and its silence about
  the rows below counts as an explanation: `ensures false` in `program_start` lints clean, and Silicon then
  verifies the file; 1,841 of 2,417 `program_start` lines in 130 real two-table files can be so replaced;
  the session's base lint refused those units whole. Round A1 did not find it. (2) admission (2) newly
  refuses the real Viper of verifying programs with two global arrays of structures of two element types
  (their earlier "clean" was vacuous, by finding 1). (4) the regrouping weakness is still open in
  `program_start`'s one-binder rows (460/491), `alloc_arr_struct_*`'s length facts (32/639), `alloc_struct_*`,
  `copy_arr_*`, and a regrouped clause FLIPS Silicon's verdict on a failing check. (5) two matrix members
  refused though real text exists (G2, in progress). Notes 6–10 (380's tie by index and count; the older
  grammar's permission-free guard, heap-free amount, doubled field; the `len(` cut; no real-text twin for
  three rules; C bounds have no source in the lint). NOT reproduced: j1's regeneration, the authors' mutant
  batteries, any fix.
- 05:57 **QUESTION 403, taken on the overnight rule (fail closed; no advisor call: the audit's verdicts and
  the plan's rule for a blocking item decide it):** L1 the blocking hole is closed fail closed (an unread
  row is never explained; a unit with two global arrays of structures of two element types is then refused
  again, as on the base); L2 admission (1) is TAKEN BACK whole (the element copy from a global array is
  again an accepted shape the lint refuses, listed); L3 admission (2) stays; finding 4's regrouping is
  tightened if the test-mutator's context allows, else listed for the owner with the verdict flip.
  `briefings/task-test-mutator-L3.md` sent to test-mutator-5 (queued), ahead of G3 and G4.

- 06:05 **AUDIT ROUND A3 back** (slice 2's lowering, il47..il110, lane `edg`; 62 minutes; 651k tokens;
  `auditor-report-A3.md` saved; probes copied to `build/m4.5e1e2e/audit-A3/`): **no blocking finding; no
  wrong program verified and no internal error** (385 runs of 197 probes: 22 exit 0, 112 exit 1, 251 exit 2,
  0 exit 3; 926 re-runs of A1's and A2's probes: 875 identical, 51 explained; 49 of 50 registered files as
  registered). Should-fix: (1) the staging pin now VERIFIES (its L25 form is built; it finds no approved
  flip for it in the plan's section 9: the orchestrator's or the owner's); (2) **a range over matrices
  against a range over ROWS has no case at either level, and a one-line mutant of `leaf_ranges_disjoint`
  survives the whole self-test** (at C level five must-fail sequencing programs then draw no row; at a
  call the same mutant fails closed, exit 3; "nothing stands behind a sequencing row" reproduced on the
  Viper); (3) no C-level test for slice 2; (4) a message loses one `[0]` from the place text of an access
  through a matrix-row parameter when the second or third index is the literal 0. Notes: `VIR_CASES_MIN`;
  an invariant read with any index outside is `permission`; stale comments; costs as A2; a bodiless
  declaration whose `ensures` reads outside its range is reported at the declaration and a false check
  after a call of it draws no row in that run (older than this diff, same at depth 1; fail closed). It
  reproduced the 120 new cases through Silicon and one of the owners' mutations (21 of 27). NOT reproduced:
  byte identity against the base, the regeneration, `rejections.py`, the owners' other twelve mutations,
  the lint. NOT read: `lower.cpp`/`check.cpp` outside the hunks and the functions it names, the case
  bodies, `encode.cpp`.
- 06:07 passed on: to il-analyst-5 (finding 2's cases with the mutant m1 re-run; the `?:` and `reads_range`
  cases of the 397 backstop; finding 4 in a 20-minute box; the comments); to test-mutator-5, queued (the
  audit's table for G4 with finding 2's two rows first; the staging pin retired; the message defect; the
  pins' tags from its own run on j3). **QUESTION 404 (invariant 1, taken on the overnight rule): the staging
  pin `tests/memory/negative/matrix_reject_slice4_staging.c` is RETIRED with slice 2** (both its rows'
  forms are built; the third session treated a staging pin's lifted row as the plan's flip and listed it
  for the owner; same here). Alternative: keep the file with a comment and no row.

- 06:15 test-mutator-5 report 10 and hand-back (489k tokens, spent): **G2 proved** (two matrix members:
  `PartETwoMatrixTests` 18 tests; il110's 11 `wd_*` cases 109 lines → 0, everything else identical; one older
  self-test that pinned the refusal removed by name). **L1 done, fail closed** (audit L3's blocking hole:
  a `program_start` group is cleared only by a run that read every line of it; on the auditor's two-table
  file `ensures false` in each of 25 rows: clean in 23 with j2's lint, in 0 with the new one; its five other
  mutants refused; `AuditL3TwoTableTests` 4 tests; units with two global arrays of structures of two element
  types are refused again, as expected: the type-keyed repair was not small and is not done). By its
  reading no other reader stops early; its MEASUREMENT of that (a two-table body/contract battery) was
  still running: NOT FINISHED. **L2 done**: admission (1) removed whole; exactly its 22 corpus lines are
  refused again; the auditor's four grafts refused. L3: admission (2) stays. **G3 proved** (slice 2's lint
  rules: il110's whole output 1,255 lines → 0 over 3,618 files; e2e3's 46 C-level files clean;
  `PartEMatrixRowTests` 11 tests; 5,760 mutants: 5,320 refused, 440 accepted, all call-site `assert` rows
  over the argument temporary, tied to nothing by the lint, as at two dimensions: listed). The four
  program-only fixes pass; `loop_invariant_entry` shrunk (137 s at load 17 → 26 s). `test_lint_viper.py`
  1,438 OK. Snapshot `refs/tmp/e1e2e-tm-l3a` (base j2). NOT started: G4, finding 4 of L3.
- 06:16 joined snapshot `refs/tmp/e1e2e-j3` (`6b9de2d9`) composed by me: tm-l3a + `src/backend` of edg4 +
  `src/vir`, `src/viper` of il121 + record 0064 and `doc/` pages from the worktree. edg-backend-2 Task 10:
  j3's joined proof IN LANE `edg` (lane `work` may still run test-mutator-5's battery).
- 06:18 il-analyst-5 report 8 (338k tokens): **A3's batch PROVED at `refs/tmp/e1e2e-il124`** (3,631 lowering
  / 586 rejection cases, 0 problems; `VIR_CASES_MIN` → 3631; outputs minus the 13 new cases identical to
  il110's; format: 94 conform): finding 2: 13 cases `e1e2f_mrows_*` (five sequencing fails, two verifying,
  four pairing fails at a call, two verifying); **under the auditor's mutant m1 nine of the 13 fail** (the
  five sequencing programs verify; the four call cases lose their pairing row); 397's backstop: the `?:`
  arm does fill the guard list (read in `AtomCollector`); two more rc cases (four in all; all fail with
  the backstop off); finding 4's CAUSE FOUND BY READING, IN THE ENCODER (`encode.cpp`'s element-address
  text, a block written for two dimensions): not its file, not fixed; comments corrected. `il122` is a
  stale try: not to be joined.
- 06:18 **test-mutator-6 launched** (`briefings/briefing-test-mutator-6.md`): G4 (slice 2's tests from A3's
  table and e2e3, finding 2's rows first; the pins of the closed positions; the staging pin retired; test
  lane `edg` on j3 when told), then Task H (the two-table battery; L3's finding 4). **edg-backend-3
  launched** (`briefings/briefing-edg-backend-3.md`): Task 11 the message defect in the encoder (snapshot
  edg5, proved in lane `il`, text only, every existing program identical, or stop and list); Task 12 the
  final joined proof.

- 06:24 edg-backend-3 report 12 (131k tokens): **A3's finding 4 FIXED in the encoder,
  `refs/tmp/e1e2e-edg5`** (`a3fb899a`; 5 insertions, 1 deletion against edg4: a `row_base` flag keeps the
  two-dimension folded-decay text rewrite away from a row parameter's real index). Proof in lane `il` on
  `refs/tmp/e1e2e-j5` (`696e2b0f` = j3 + il124's `src/vir`, `src/viper` + edg5): vprdiff against the
  baseline 7,439 identical; against j3's regen 7,577 of 7,577 identical (the defect was in diagnostic text
  only); rejections byte-identical to j3's; format 94 conform; the auditor's probe y03 and two new ones in
  both modes: every text names the access as written; the three controls unchanged. The VIR self-test of
  j5 NOT run by it. It deleted its own malformed first ref `refs/tmp/e1e2e-j4`.
- 06:27 edg-backend-2 report 11 (394k; its last): **joined proof j3 in lane `edg`**: regen 7,577, vprdiff
  7,439 identical to the baseline and 7,511 identical to j2's; 69 new programs against the baseline;
  self-test 3,618 / 584 / 0 with the baseline's and j2's files identical; rejections against j2's record:
  the whole-values pin added and the staging pin `<verified>`, nothing else; the lint 0 and 0 (7,577 and
  3,618 files clean); `format.sh --check` 95 files (the new `selftest_cases38.inc`). I had read the same
  results from the lane's files at 06:25.
- 06:27 j5 shipped to lane `audit` and built (54 s; HEAD `696e2b0f`, status empty); the audit worktree moved
  to it. **The closing short audit read C4 launched** (`briefings/briefing-auditor-C4.md`): the encoder
  since A1 (the gate split; the message fix), the lowering since A3 (il110..il124), the lint since L3
  (L1's fix of the blocking finding, L2, G2, G3). test-mutator-6 told: G4 runs on j5 in lane `il`, at once
  when written; it writes j5's self-test output and lints it (the 13 `mrows` cases have not met the lint).

- 06:52 test-mutator-6 report 11: **G4 done: 32 new files, all passing in both modes on j5 in lane `il`**
  (13 positives, 14 twins, 5 pin files; names `array_rows_param_depth3_*`): the draft pair verbatim; A3's
  finding 2 (`sequencing`: 21 `unsequenced` rows including the five that mutant m1 lets through; `pairing`
  split in three; `trio`); `pairing_cell`, `spellings`, `bounds`, `calls`, `frame`, `tie`, `fill`, `inv`,
  `distinct_bounds`; the pins (closed positions and row-parameter misuse, every tag MEASURED); the staging
  pin deleted in the working tree. First run: 5 of 31 files failed, none a twin that verified or a positive
  that errored; all corrected and re-run to a pass: two question-160 corrections of new files' `expect`
  lines (a 3-D compound literal is `unsupported_expression` in C++: moved to a C-only pin; `bad_first_high`
  draws four rows) and three test-side fixes (`-Wunused-parameter` twice; GCC's `-Wstringop-overflow`).
  Slowest: `pairing_matrices_wrong.c` 98 s (load about 20); then 51 s, 49 s. Proofs in lane `il`: headers
  6,818 ok; `test_lint_viper.py` 1,438 OK; **j5's self-test written: 3,631 / 586 / 0 and its 3,631 files
  lint clean (the 13 `mrows` cases included)**; the lint over j5's regen (7,577) and over the new tests' 54
  Viper files: 0. Not turned into tests, by the cap: 16 rows of A3's table (listed in its report). Snapshot
  `refs/tmp/e1e2e-tm-g4c` (base j5). Told: Task H(1), the two-table battery outside `program_start`, then
  H(2), the regrouping tightening for `program_start`'s one-binder rows, time-boxed.

- 06:28 record 0064: the status line for this session and item 17's "The lint step as built"; `plan.md`'s
  M4.5 paragraph and the M4.5e1e2 row (a planning session next). edg-backend-3 given the first half of Task
  12 (06:53): `VIR_CASES_MIN=3631` in `scripts/check.sh`, the three-dimension paragraph of
  `internal/encoding.md`.
- 06:54 pages: `annotations.adoc` (ranges over matrices) and the tutorial's matrix paragraph (one sentence).
  **Docs built on the Mac** (the plan's preflight puts the docs there): `scripts/build_docs.sh` exit 0;
  `check_doc_examples.py` source: OK, 0 problems (26 pages, 392 examples); `--html`: first run FAILED with 2
  problems (my own text: a code span beside a double quote in "Three dimensions"), fixed, second run OK, 0
  problems (27 html files). Logs `build-docs-{1,2}.log`, `doc-examples-*-1.log`.

- 06:56 edg-backend-3, Task 12's first half done (text edits; nothing built or run): `scripts/check.sh`
  `VIR_CASES_MIN=3631`; `internal/encoding.md`: section 2 "Three index steps", section 3 "Three dimensions
  in the encoder" and "… in the lowering", the Part E paragraph's stale sentences reworded;
  `doc/modules/ROOT/pages/dev/soundness.adoc`: the list of trusted methods gained the row, matrix and
  array-of-structures allocations (one line). The docs must be rebuilt once more in the preflight.

- 07:08 **THE CLOSING AUDIT READ C4 back** (on j5 `696e2b0f`, lane `audit`; 41 minutes; 375k tokens;
  `auditor-report-C4.md` saved; probes copied to `build/m4.5e1e2e/audit-C4/`): **no wrong program verified,
  no internal error in 152 verify runs, no depth-3 form in a closed position reached Silicon, no built form
  newly rejected.** Verdicts: (E) the gate split HOLDS (23 files at closed positions rejected with the
  gate's text at the C line, 14 more by older rules; the seven call sites of `array_vtype` read); (E) the
  message fix is text only and works; (V) holds (the backstop refuses only what the encoder rejects first;
  guarded ranges over rows and over structures without a matrix member still verify; self-test 3,631 / 586
  / 0; the 13 `mrows` cases pass); **(L) L3's blocking finding: CLOSED** (2,349 `ensures false` mutants of
  `program_start` rows in 126 two-table files: 0 clean; 815 mutants against one-table controls: 0
  silenced); L2 confirmed (22 of 22 grafts refused; exactly the 22 lines); G2 holds (732 mutants, 0 clean).
  Should-fix: (1) LINT, older than its diff, came with the per-table runs of Commit 8: in a two-table unit
  a trusted group stated WHOLLY with the other table's count lints clean (a zero-filled global `struct Q
  gq[2]` restated with `struct R`'s count; a declared function's range rows likewise): the text has no
  witness of a global's or a formal's type → question 405; (2) the staging pin (deleted in the worktree
  since: 404); (3) LINT G3: a matrix-row parameter whose matrix has ONE row verifies and its Viper is
  refused (fail closed; no test has it); (4) two global arrays of two element types refused (listed).
  Notes: G3's accepted mutants are `assert` rows in methods with a body, including the end-of-body length
  fact (the method's `ensures` stands behind it, by reading); the closed positions' tags; the backstop is
  unreachable from C; in a BODILESS method whole-row replacements of contract rows (`ensures false`) lint
  clean, one-table too, older (a declared contract is the user's). NOT reproduced: the mutant m1 claim;
  the 440 of 5,760; a whole-corpus re-lint. NOT read: `test_lint_viper.py`; the new tests.
- 07:09 **QUESTION 405, taken on the overnight rule (lint only; nothing is changed tonight):** C4's finding
  1 is listed for the owner as the known residue of the type-keyed table of question 400, now shown on a
  TRUSTED method: a group restated consistently at another declared type's counts passes, where the base
  lint refused such units whole. Recommended for the planning: a type witness in the emitted text (the
  lowering names the structure type of a global's group and of a pointer formal), then the lint ties each
  group to its own type. Alternative: revert the type-keyed table (question 400). test-mutator-6 told
  (queued): H(3) the one-row matrix parameter, small or listed.

- 08:15 test-mutator-6 report 12 (Task H; 389k tokens; stopped by me afterwards: it had background sweeps
  of its own still running): **scripts/ FINAL at `refs/tmp/e1e2e-tm-h3c`** (base j5; the worktree's scripts/
  and tests/ equal it). H(1): NO sibling of the `program_start` hole found outside `program_start`: over
  314 two-table files and a 52-file one-table sample, `program_start` `ensures` mutants: 0 clean in both;
  body/contract `requires`/`ensures`/`assert` lines replaced by `false` are mostly clean in BOTH kinds of
  unit alike (the lint does not read those lines), and where it reads them two-table units are refused more
  often; NOT a paired test (C4's 815 paired mutants, 0 silenced, are); the E3b and S4 sweeps NOT complete.
  H(3): the one-row matrix parameter fixed (it was G3's rule): the real text 12 lines → clean, three kinds
  of twin. H(2): the regrouping weakness closed at `program_start`'s one-binder rows and
  `alloc_arr_struct_*`'s non-nested length facts (a one-binder row needs an `==>` outside every
  parenthesis; the auditor's two Silicon-flipping files are refused); its first form failed an existing
  hand-written test, which it did not edit: the rule was relaxed to accept a right-associative consequent.
  `alloc_struct_*` and `copy_arr_*` stay listed. Proof (lane `il`): `test_lint_viper.py` 1,446 OK; headers
  6,818; the lint over j5's regen (7,577), the new tests' Viper and the self-test output (3,631): 0; the six
  audit corpora: NEW 0, GONE 0. One `rm -f` of a file that did not exist was DENIED by the permission
  system; it did not work around it. H(2) and H(3) were made AFTER the closing read C4.
- 08:16 **the final joined snapshot `refs/tmp/e1e2e-j6` (`8017165c`)** composed by me: tm-h3c + record 0064,
  `internal/encoding.md`, `doc/` pages from the worktree; src equals edg5 and il124; every untracked file
  of the worktree under src, scripts, tests is in it. Against Commit 8: 196 files, +23,171 −361; `src/`:
  `encode.cpp` +173 −42, `check.cpp` +147 −18, `lower.cpp` +951 −151, `selftest.cpp` +22, the case files
  +4,914 −34; tests: 106 added, 1 deleted (the staging pin), README modified.
- 08:17 edg-backend-3 Task 12, second half: the final joined proof of j6 and the preflight's box steps, in
  lane `edg`. **A last short audit read H5 launched** on the 30 changed lines of the lint since C4 (H(2),
  H(3)), lane `audit` (j6 shipped there, HEAD `8017165c`). The full check starts only after both report.

- 08:18 docs rebuilt on the Mac on the final pages (`build-docs-3.log`): `build_docs.sh` exit 0;
  `check_doc_examples.py` source OK and `--html` OK (0 problems each). Closing documents drafted from this
  log: `status-entry.md`, `handoff-head.md`, `handoff-s3.md`, `handoff-q-final.md`,
  `handoff-draft-questions.md`.
- 08:23 edg-backend-3, interim: **THE FINAL JOINED PROOF, part A, is green on j6 (`8017165c`), lane `edg`**
  (status empty): the gates empty; regen 7,631 files, 0 missing; **7,439 existing programs identical to the
  baseline, 0 differences**; 192 new entries (96 programs × 2 modes); VIR self-test 3,631 / 586 / 0 with all
  6,702 baseline files identical; `rejections.py --base`: 0 MISMATCH; the differences from the base are the
  session's pins, question 395's files and the deleted staging pin, nothing else. Part B (the preflight)
  running.

- 08:44 **the last short audit read H5 back** (the lint's final 30 changed lines, on j6; 27 minutes by the
  clock, though its report says "about 75"; 209k tokens; `auditor-report-H5.md` saved): **H(2), the
  regrouping tightening: "stands"** (0 of 30,516 mutants that the old lint refused are clean now; no real
  file newly refused; both of L3's Silicon-flipping mutants refused; `program_start`'s one-binder rows and
  `alloc_arr_struct_*`: 0 regrouped mutants clean; `alloc_struct_*` 1,722 of 4,662 and `copy_arr_*` 780 of
  780 still clean: listed). **H(3), the one-row matrix admission: "stands with a change"**: at R = 1 the
  new line adds the count to `lens` but not the block to `tied`, so the receiver-and-field tie is skipped:
  a two-binder permission row over that block is clean where the old lint refused it, and in three real
  ranges of structures it lets a value permission be stated twice (an admission with an amount
  consequence: question 357's boundary). Its one-line change, tested in a scratch copy: h3c stays clean,
  the rows are refused again, output identical on 4,553 real files. Notes: an older regrouping one level
  down (`A ==> (G ==> (B && C))`), 7 of 151 cases, none in a trusted bodiless method; the relaxation for a
  right-associative consequent reopens nothing it could generate.
- 08:45 **QUESTION 406, taken on the overnight rule (lint only; fail closed):** the auditor's one-line change
  is made before the commit (the admission is not committed in the form that skips the tie).
  **test-mutator-7 launched** (`briefings/briefing-test-mutator-7.md`): that one line, refusing twins on the
  real fixture that fail before and pass after, and the proof in lane `il`. Alternative: take the one-row
  admission back whole. The preflight (edg-backend-3, lane `edg`) is still running on j6; its lint steps
  are repeated on the final scripts after this change.

- 08:55 test-mutator-7 report 13 (95k tokens; 10 minutes): **audit H5's finding 1 done:
  `refs/tmp/e1e2e-tm-h7`** (base j6; `lint_viper.py` +1 line, `test_lint_viper.py` +38): the lint is
  byte-identical (sha256) to the auditor's tested scratch copy; six refusing subtests on the real fixture
  (requires/ensures × value permission, flag permission, flag row): all six FAIL with j6's lint and pass
  with the new one; the fixture stays clean. Proof in lane `il`: `py_compile` OK; `test_lint_viper.py`
  1,448 OK (227 s); the lint over j5's regen (7,577) and the self-test output (3,631): 0; the set
  difference of problem lines between j6's lint and the new one over those and `scripts/testdata`: empty
  both ways. **THE FINAL TREE of Commit 9 is `refs/tmp/e1e2e-tm-h7`.**
- 08:55 edg-backend-3 told (queued): after the preflight on j6, ship tm-h7 to lane `edg` and repeat the lint
  steps and `test_lint_viper.py` on it. The preflight is in its self-test-through-Silicon step; the box's
  load was 255 at 08:55.

- 09:05 edg-backend-3 report 13: **THE FINAL JOINED PROOF AND THE PREFLIGHT GREEN** (lane `edg`): A on j6 (as
  its interim); B: `format.sh --check` 95 files; `py_compile`; `--check-headers` 6,818; `mutate.py
  --validate`; `test_run_tests.py` 1,287 OK (1,005 s); `test_lint_viper.py` 1,446 OK on j6;
  `test_walker_oracle` 79, `test_mutate` 299, `test_vlibc_contracts` 141, `test_object_identity` 45; the lint
  over the regen (7,631) and the self-test output (3,631) clean; the walker oracle (136 goldens), the tree
  and config checks, `shellcheck`. **Step 12 was cut by me**: check.sh's own run over all 3,631 self-test
  cases was stopped after 1,375 s (2,008 PASS, 0 FAIL; load 200–255: my instruction had over-asked); the
  session's 280 `e1e2f_*` cases: 280 passed, 0 failed, 139 s. Addendum on `refs/tmp/e1e2e-tm-h7`
  (`05fd93fd`): the diff against j6 is the two lint files; no rebuild needed; `test_lint_viper.py` 1,448 OK;
  the lint over both outputs clean; format and `py_compile` pass. Not run by it: the remaining 1,623 older
  self-test cases through Silicon; the docs (mine: done at 08:18 on the same pages).
- 09:08 **Commit 9 `8bcf06d7`** on the branch: the tree of `refs/tmp/e1e2e-tm-h7` exactly (tree `26b19033`),
  parent `b4c4966a`; 196 files, +23,210 −361; `git reset -q` after. The worktree then shows only `plan.md`
  modified and `internal/pending/m4.5e1e2e/` untracked (the closing commit's).
- 09:10 advisor, checkpoint 5 (before the box run): go, after clearing lane `work` and confirming the
  check lane by tree; run the new tests on the Mac alongside; reconcile the drafts (seven test-mutators,
  406, H5, the sizes, Commit 8 alone has the lint hole); a red check that needs a rerun past twelve hours
  is a question under the overnight rule.
- 09:11 container `cerastes-e1e2-work` restarted (test-mutator-6's sweeps); `ps` in `il`, `audit`, `edg`,
  `work`: nothing of ours running. Bundle `e1e2e-c9.bundle` shipped to `~/cerastes-s8/`; the check lane
  `~/cerastes-s8/p-ubuntu-26.04` at `8bcf06d7`, tree `26b19033` = Commit 9's = tm-h7's; no untracked or
  modified file under the tree's directories.
- 09:12:06 **THE FULL CHECK STARTED** (`CERASTES_LONG=1 CERASTES_JOBS=32 scripts/check.sh`, container
  `cerastes-s8-ubuntu-26.04`; log `check-e1e2e-c9.log`, `.start`, `.exit` in the check lane). Box load 74.
- 09:12 Mac: the worktree's build is current for Commit 9 (`ninja: no work to do`); **the session's 110 new
  test files running once on the Mac** (`build/m4.5e1e2e/mac-new-tests.log`), outside the budget.
- 09:13 closing drafts reconciled with Commit 9, H5 and 406; `internal/pending/m4.5e1e2e/` refreshed.

- 09:17 **Mac: the session's 110 new test files at Commit 9: 373 passed, 0 failed, 2 skipped** (the two
  `platform: linux` files; `native-ok` runs Apple clang 78, GCC 78), 09:12:44 to 09:17:14 UTC
  (`mac-new-tests.log`). No consent prompt. The closing documents say "removes the two failures of the
  last macOS CI run", not "green": a full check has not run on macOS.

## Agents alive

| Role | Instance | Task | State file | Briefing |
|---|---|---|---|---|
| (ended 05:55) soundness-auditor | L3 (launched 04:47) | the lint diff since round A2, on `refs/tmp/e1e2e-tm-f1` | (report saved by me to auditor-report-L3.md) | briefings/briefing-auditor-L3.md |
| (ended 07:08) soundness-auditor | C4 (launched 06:27, lane `audit`) | the closing short read on `refs/tmp/e1e2e-j5` | (report saved by me to auditor-report-C4.md) | briefings/briefing-auditor-C4.md |
| (ended 08:44) soundness-auditor | H5 (launched 08:17, lane `audit`) | the lint's last 30 changed lines, on `refs/tmp/e1e2e-j6` | (report saved by me to auditor-report-H5.md) | (in the Agent prompt) |
| edg-backend | (instance 3 done 09:05; none alive) | — | edg-backend-state.md | briefings/briefing-edg-backend-3.md |
| test-mutator | (instance 7 done 08:55; none alive) | scripts/ and tests/ FINAL at `refs/tmp/e1e2e-tm-h7` | test-mutator-state.md | briefings/briefing-test-mutator-7.md |
| (ended 04:10) soundness-auditor | A2 (launched 03:01) | round A2 on `refs/tmp/e1e2e-a2` | (report saved by me to auditor-report-A2.md) | briefings/briefing-auditor-A2.md |
| (ended 06:05) soundness-auditor | A3 (launched 05:03, lane `edg`) | slice 2's lowering on `refs/tmp/e1e2e-a3` | (report saved by me to auditor-report-A3.md) | briefings/briefing-auditor-A3.md |
| il-analyst | 5 (338k; idle, standing by) | A3's batch done at il124; only the closing read's fixes now | il-analyst-state.md | briefings/briefing-il-analyst-5.md |

## Test runs (budget: plan section 3)

- between 00:57 and 01:37 (times not logged per run) lane `work`, frozen build (test-mutator-1): R1 `run_tests.py -j 4` over the depth-3 pins and controls, both modes: 18 passed, 0 failed (18 s); R3 `rejections.py`: 2,701 runs, 4,039 lines, no MISMATCH; lint baselines: regen 7,439 clean, self-test 3,351 clean; the lint over the audit corpus before and after each rule (set diffs).
- between 00:57 and 01:34 lane `il` (il-analyst-1): per snapshot, the self-test (0 problems) and the new cases through `run_tests.py --expect-passed` (il4: 18 passed; il7: 26; il11: 40 passed, 18 s).
- between 00:57 and 01:29 lane `edg` (edg-backend): `rejections.py --base` twice (identical), regen + vprdiff twice (7,439 identical), gate-open single-file probes (outside the budget).
- 06:27–07:08 lane `audit`, j5 (auditor C4): 152 verify runs, the self-test, `run_tests.py` once over the 13 `mrows` cases, lint mutant batteries (2,349 + 815 + 732 + others).
- 05:03–06:05 lane `edg`, snapshot a3 (auditor A3): 385 runs of its probes, 100 of registered files, 926 re-runs of A1's and A2's probes, the self-test, two scratch mutants linked outside the tree.
- 04:47–05:55 lane `audit` (auditor L3): the lint over 34,335 kept files with five lint copies and six ablations, 59,869 + 1,282 in-memory mutants, 73 verify runs of its own probes, Silicon on four mutated files.
- between 05:08 and 05:20 lane `il` (edg-backend-2): the lint over il110's self-test output; a3 + edg4 built: regen + vprdiff (7,439 identical), rejections, the gate split's probes, e2e3's 36 probes × 2 modes.
- 03:00–04:10 lane `audit`, snapshot a2 (auditor A2): 930 single-file verify runs, the self-test, the lint over kept files and 16 + 1 in-memory mutants.
- between 03:00 and 04:05 lane `edg` (edg-backend-2): e2e2's 87 probes × 2 modes with regen, vprdiff, self-test and rejections on the j1 + il47 tree; the lint measured over il47's and il81's self-test output (measurement only).
- between 03:00 and 03:56 lane `il` (il-analyst-3): per snapshot il60–il81, the self-test and the new cases through the harness (il81: 31 passed, 9 s).
- between 02:16 and 03:33 lane `work`, j1 (test-mutator-3): `matrix_depth3_shapes_wrong.c` once (pass, 18 s); the ten audit twins once (all pass, 21–32 s); the lint and its self-test after each rule; 8 single-file probes on the frozen build.
- 02:02–02:55 lane `audit`, snapshot a1 (auditor A1): 384 single-file verify runs, the self-test, the lint over its kept files and a differential over 228 corpus files (its judgement, bounded by rule 8).
- 09:12 box, check lane: THE FULL CHECK on Commit 9 `8bcf06d7` (result below when it ends).
- 09:12 Mac: `run_tests.py` over the session's 110 new test files, once (outside the budget; macOS).
- 08:17–09:05 lane `edg` (edg-backend-3): the final joined proof of j6 and the preflight (above); 08:17–08:44 lane `audit` (auditor H5): the lint old against new over 44,125 kept files, 30,516 + other mutants; 08:46–08:55 lane `il` (test-mutator-7): `test_lint_viper.py` (1,448 OK), the lint over j5's regen and the self-test output, six twins before and after.
- 08:18 Mac: `build_docs.sh` and both `check_doc_examples.py` runs on the final pages (OK).
- 06:53 Mac: `scripts/build_docs.sh` twice (exit 0 both) and `check_doc_examples.py` source (OK) and `--html` (2 problems in my new text, fixed; then OK). The plan's preflight lists the docs on the Mac.
- between 06:30 and 07:00 lane `il`, j5 (test-mutator-6): slice 2's 32 new files once each, both modes, serially (5 failed at the first run for test-side reasons or a neighbouring tag, corrected, re-run: all pass); j5's self-test and the lint over it, over j5's regen and over the new tests' Viper; `--check-headers`; `test_lint_viper.py`.
- between 05:15 and 06:15 lane `work` (test-mutator-5): the four corrected files and one shrunk file once each; the lint's set-diffs for G2, L1, L2, G3; the mutation batteries; `test_run_tests.py` (1,287 OK, 920 s).
- between 04:46 and 05:12 lane `work`, j2 (test-mutator-5): Task F's 34 new files once, both modes, serially (30 as registered, 4 test-side warnings); the lint over their Viper, j2's regen and self-test output; `test_lint_viper.py` (1,405 OK).
- 04:38–04:46 lane `work` (edg-backend-2): j2's build, regen + vprdiff (7,439 identical), self-test, `rejections.py --base`, the lint (0 and 0).
- 02:11–02:12 lane `work`, j1 (test-mutator-2): the lint over j1's regen and self-test output (clean), `test_lint_viper.py` (1,370 OK, 77.6 s), the cube's 30 new tests once, both modes: 102 passed, 2 failed (one twin, a test-side warning).
- 02:07–02:11 lane `work` (edg-backend-2): j1's build, regen + vprdiff (7,439 identical), self-test, `rejections.py --base`.
- 01:42 Mac, the worktree's build (gate closed; agents' uncommitted src compiled in): `run_tests.py -v` over the six question-395 files: 4 passed, 0 failed, 2 skipped (outside the budget; the box cannot show macOS).
- 00:52 Mac, base build: `run_tests.py -v` on the two `matrix_row_truth_const*` files: 0 passed, 2 failed (question 395's measurement; outside the budget).

## Questions

- **396** (advisor, 01:18; fail closed, unsound only if the lowering read such a value without its matrix
  cells): no structure is read or written as a whole when a leaf path through it, counted from its place's
  root object, has three index steps; encoder rejects every whole-value position, `check.cpp` backs the
  struct-valued nodes. Alternative: reject only the copy statements (edg-backend's first reading).
- **397** (advisor; fail closed): a guarded range atom over the depth-3 shapes is rejected by 384's rule;
  NOT MEASURED whether its Viper lints clean; for the owner beside 384. Alternative: accept if slice 2
  shows the guarded form lints clean.
- **398** (advisor; no soundness content beyond the record): nested length facts in `alloc_arr_mat_*`; the
  bound rows' words; one past the end only at the last index. Alternative: the spike's flat length facts.
- **399** (advisor; lint only): the test-mutator's reading of goal (ii) stands; the variant runs are
  combined per tied group; fixtures under `scripts/testdata/lint_step/`; up to ten single-file probes on the
  frozen build (outside the budget, listed).
- **406** (TAKEN 08:45 on the overnight rule; lint only): audit H5 found the one-row matrix admission (made
  an hour before, after the closing read) skips the receiver-and-field tie at a row count of 1; the
  auditor's tested one-line change is made before the commit. Alternative: remove the admission.
- **405** (TAKEN 07:10 on the overnight rule; lint only; listed, nothing changed): in a file with two
  structure types, a trusted group (a global's `program_start` rows; a declared function's range rows)
  restated wholly at the OTHER type's counts lints clean. Proper fix: a type witness in the emitted text.
  Alternative: revert the type-keyed table.
- **404** (TAKEN 06:07 on the overnight rule; invariant 1, for the owner's eye): the staging pin
  `matrix_reject_slice4_staging.c` is retired: its two rows' forms (a local cube; a row parameter whose row is
  a matrix) are built, each with a positive and an error twin. Alternative: keep the file without a row.
- **403** (TAKEN 05:57 on the overnight rule; lint only): audit L3's findings on the lint. The blocking hole
  in Commit 8's type-keyed table is closed fail closed; admission (1) is taken back; the regrouping weakness
  tightened if time allows, else listed. Alternative for the hole: revert the type-keyed table of question
  400 whole. Alternative for admission (1): the auditor's narrower rule (untested, unaudited).
- **402** (TAKEN 05:06 on the overnight rule, with the advisor; fail closed): three dimensions is not
  completed in this session. The lowering stops at slice 2 through "two places in one contract"; a range
  over structures with a matrix member, globals, `static` locals and members are not begun, stay rejected
  with pins, and go to the planning session. Reason: with them the session would pass twelve hours.
  Alternative (what the owner chose last session): run past twelve hours while my context holds.
- **401** (SETTLED 04:37 by measurement, under the overnight rule; lint only): the kept rows of a loop over
  shape (ii) were refused only because the allocation was unknown to the lint; with the ordinary allocation
  rule they are clean and no kept-flag, guard or amount function was edited. Alternative that was held
  ready: `check.cpp` refuses a loop over such an array.
- **400** (OWNER, ANSWERED 01:54: "400: accept as built"; lint only, nothing unsound: verdicts do not pass through the lint): the lint's table
  keyed by type makes units with two structure types lint clean, and with that 3,652 lines at guard, amount
  and kept-flag sites of such units in the audit corpus are no longer refused, by the same unedited rules
  that admit them in a unit with one type. Accept item 1 as built (recommended, with the audit read to
  confirm the equivalence), or revert it and keep "one such structure type per test unit"? Blocks: only the
  commit of lint item 1.
- **395** (owner, answered 00:52: "Follow recommendation for 395"): fail closed; twelve `assert` rows of two
  Part E pins give another rejection tag on macOS; move them to platform-tagged files. Next number: 407.

## Deviations from the plan

1. The session's scope is two steps by the owner's word (above); the lint step is not in the plan (handoff §2
   step 4, question 369).
2. Two commits on local `main` before the branch (the owner's edits; the restored section and pending files).
3. The prior session's reports were lost; `prev/` holds what was read back (plan Step 0: "if that directory
   is gone ... say so in status and go on").
4. Six draft test files moved from the main checkout's tests/ to `internal/pending/m4.5e1e2d/depth3-drafts/`
   by me (tests/ is the test-mutator's; they were untracked drafts, moved unchanged).
7. The record's words for the three bound rows and its one-past rule were written (01:19) after the
   lowering snapshots `il4` and `il7` had been built on them as the il-analyst's stated defaults (invariant
   6's order; both are the stricter reading).
8. test-mutator-1 ran, before its go-ahead, read-only commands on the box host, one python scan there and
   `test_lint_viper.py` plus the lint over corpus copies on the Mac (its report 1, section 0).
9. Question 395: in two functions the `assert` line became a cell read instead of a comment (an unreferenced
   `static` matrix would add two warnings).
10. test-mutator-2 ran `run_tests.py --check-headers` on the Mac (python only); test-mutator-4 did the same
    and compiled 13 new positives with the system `clang` there (no project binary ran).
5. Record 0064 not read in full before acting (items 2, 3, 17 read; 13 next; others when the work touches
   them).

## The close (after the full check)

- 10:26:05 **THE FULL CHECK ENDED GREEN** on Commit 9 `8bcf06d7` (`.exit` 0; `check.sh: all green`; `check.sh: long
  tier: ran (CERASTES_LONG=1)`): tests 18,557 passed, 0 failed, 12 skipped, native-ok clang 3,507, GCC 3,507;
  lint_viper 7,631 files clean; VIR self-test 3,631 lowering cases, 586 rejection cases, 0 problems, 3,631
  passed, its lint 3,631 clean; harness self-tests 1,287 / 79 / 1,448 / 299 / 141 / 45 OK; walker oracle 136
  goldens, 1,924 facts, 0 failed; docs OK (422 code blocks, 0 problems); EDG f0ed5525 and vlibc 6e41fbee
  clean. Log copied: `build/m4.5e1e2e/check-c9-8bcf06d7.log` (22,299 lines); summary `check-c9-summary.txt`.
  The check lane sits at `8bcf06d79`, tree `26b19033` (read from the lane at 10:26).
- 10:29 closing documents: the check's result and the end time filled in status and handoff; handoff
  question 403 (c) completed from audit H5's table (regrouping closed at `program_start`'s one-binder rows
  and `alloc_arr_struct_*`; open at `alloc_struct_*` 1,722 of 4,662 and `copy_arr_*` 780 of 780); record
  0064 item 17 corrected to the same and given the one-row matrix admission (question 406); the status
  heading's "eleven questions" corrected to ten (396 to 399 and 401 to 406); the Mac paragraph of the
  handoff corrected to three runs; `internal/pending/m4.5e1e2e/` refreshed. No agent alive; no background
  task; no test run after the full check.
- 10:30 the docs build ran once more on the Mac by a stray command of mine in the close (`scripts/build_docs.sh`,
  output discarded; `doc/` is unchanged since Commit 9, so it tells nothing new and is not cited anywhere).
- 10:30 the closing commit cut (only `internal/` and `plan.md`; no trailer; not pushed).
- 10:30:11 the closing commit `b7e748a0` (the time is git's; the line above was stamped before the commit ran).
- 10:31 advisor, the last checkpoint: not done until four points are checked. (1) The end time and length
  in the status entry were wrong ("about ten and a quarter hours" for 00:30 to 10:29): corrected from
  `date -u` and git. (2) Deviation 8 said the docs build ran three times; it ran four: corrected. (3)
  `plan.md`'s row tail read in full: no stale start phrase; it agrees with the paragraph. (4) Record item
  17's "1,722 of 4,662 mutants of that regrouping": R1 IS `(X && Y) ==> C` to `X && (Y ==> C)`
  (`tools/audit-L3/regroup.py`, lines 3 and 51), so the wording stands. Commit times 02:56:38 and 09:08:21
  agree with the entry; the handoff still ends inside "Questions for the owner".
- 10:32 the corrections commit (only `internal/`; no trailer; not pushed). The session ends here.
