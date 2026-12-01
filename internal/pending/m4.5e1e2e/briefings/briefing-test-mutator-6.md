[Read build/m4.5e1e2e/briefings/common.txt first, then build/m4.5e1e2e/briefings/briefing-test-mutator-1.md
for your role, your files and how the lint is worked on. This file says where you start and what your tasks
are; the briefings 2 to 5 are history.]

You are test-mutator-6: you continue from build/m4.5e1e2e/test-mutator-state.md (READ IT FIRST) and from the
reports build/m4.5e1e2e/test-mutator-report-8.md, -9.md and -10.md.

WHERE THINGS STAND (06:20 UTC; the session closes this morning: do the tasks in order and report what is
done rather than run on)
- Commit 8 (b4c4966a): the lint step's items 1 and 2 and question 395's files. Everything later is
  uncommitted, in the worktree and in snapshots. The latest scripts/ and tests/ are your predecessor's
  refs/tmp/e1e2e-tm-l3a (check first that the worktree's scripts/ and tests/ equal it). It holds: the whole
  lint step; the lint's rules for both depth-3 shapes as locals, for two matrix members, and for slice 2's
  ranges over matrices; the fixes of the lint audit L3 (L1: a `program_start` group is cleared only by a
  run that read it; L2: the admission of question 390's shape 1 taken back); 78 new test files (the cube's
  40, the second shape's 34 with their four program-only corrections and one shrunk file, question 395's
  four), all run and passing on the joined build j2.
- THE JOINED SNAPSHOT j3 (refs/tmp/e1e2e-j3, 6b9de2d9) is being proved by edg-backend IN LANE `edg`: the
  encoder with its depth-3 gate SPLIT BY POSITION (automatic locals and row parameters open; a range over
  structures with a matrix member, static storage, members and compound literals closed and rejected by
  the encoder at the C line), the lowering of slices 1 and 2 (il121), and tm-l3a's scripts and tests.
  The orchestrator tells you when it is built and proved. FOR TASK G4 YOUR TEST LANE IS `edg`, not `work`:
  ship with `scripts/box_lane.sh snap <name> refs/tmp/e1e2e-j3 -- scripts tests` and `ship edg`, check
  that `git diff --stat refs/tmp/e1e2e-j3 HEAD -- src` in the lane is empty, never build the lane, and
  leave its build/audit-A3/ and the encoder owner's directories alone. Lane `work` stays yours for lint
  proofs only (the corpora are there: build/e1e2e-lint0/, build/e1e2e-lintcorpus/, build/e1e2e-j2/); a
  two-table lint battery of your predecessor may still be running there (build/e1e2e-g2/tt-x0.out): look
  with `ps` in the container; if it is running let it finish; do not ship to `work` while it runs.
- THE BOUNDARY (question 357), unchanged: no amount rule, no guard rule and no kept-flag rule of
  scripts/lint_viper.py is loosened. If a permission is denied, stop that action and report it.
- Never edit an `expect:` line of an existing test. A NEW test's first-run outcome that differs from its
  registered line is reported with the output before any line changes, classified: (a) the designed error
  at another line or a neighbouring category; (b) a twin that verifies or a positive that errors: STOP on
  that file and report it first; (c) a test-side defect (for example the front end's #550 "set but never
  used": read every array you declare).

TASK G4, WRITE NOW, RUN WHEN TOLD: slice 2's C-level tests (a parameter that takes matrices: `int
a[][R][C]` and its spellings, ranges over matrices, contract reads, calls, loops, two places in one
contract), the pins of what stays rejected at three dimensions, and the staging pin's retirement.
 Sources, all MEASURED on the tree you will run on (but for the gate's split):
 - audit round A3's report, build/m4.5e1e2e/auditor-report-A3.md: its last table, "Probes fit to become
   C-level tests" (per rule a file, the verifying functions, the failing twins with categories, times), with
   the probe sources and `.out` files in build/m4.5e1e2e/audit-A3/audit-A3/; its section "Probes of mine
   that are not evidence" lists expectations of its own that were wrong: do not take those;
 - the end-to-end probe e2e3, build/m4.5e1e2e/edg-backend-report-10.md Part C, sources in
   build/m4.5e1e2e/e2e3/;
 - the row-parameter draft pair in internal/pending/m4.5e1e2d/depth3-drafts/ (array_rows_param_depth3.c.txt
   and negative/array_rows_param_depth3_wrong.c.txt): it moves into tests/memory/ under its names (e2e3
   measured it as drafted: verifies; `postcondition` at L14).
 What to write, in this order of priority (cap 30 files beside the pins; say in your report which rows of
 A3's table you did NOT turn into tests):
  1. the draft pair;
  2. A3's FINDING 2, owed before the commit: a range over matrices against a range over ROWS, which has no
     test at any level: the sequencing of two calls (`wm(c, 2) + wr(c[1], 2)` and its siblings:
     `unsequenced`; the disjoint and the read/read neighbours verify: the probes s1/s1a_calls.c and
     s1/s1b_calls2.c) and the pairing at a call (`g_mr(c, 2, c[1], 2)` and its siblings: `permission`;
     `g_mr(c, 1, c[1], 2)` verifies: p1/p1b_rows_matrices.c, to be SPLIT: it took 62 s as one file, and
     z1/z03_trio.c). Nothing stands behind a sequencing row, so these twins matter most;
  3. the six spellings, called and forwarded; the bound rows in code; calls, counts and forwarding; the
     framing of contract reads; the tie under `reads_range` and its absence under `owns_range`; the fill
     loop and the invariant and measure reads; the alias traps with a cell and with a range of scalars;
     then what the cap leaves room for.
 Rules for every file: the expectation registered in the header from the record (item 13, "Three
 dimensions", and the paragraph "As built in the continuation's fourth session") AND from the measured
 `.out`; one failing row per function in a twin; small shapes (`int a[][2][3]`, cubes `[2][2][3]` or
 `[2][2][2]`); one call per function where a whole initialized cube is passed (cost); every positive has
 `native-ok` and compiles clean with -Wall -Wextra (check in the lane, not on the Mac); no `assert(`.
 A KNOWN MESSAGE DEFECT: an access in code through a matrix-row parameter whose second or third index is
 the literal 0 prints its place with one `[0]` missing; categories and lines are right; do not quote such
 a message in a Pins line.
 THE PINS, on top of the cap: one file (or two) with ONE ROW PER FORM that stays rejected at three
 dimensions, from the il-analyst's table build/m4.5e1e2e/il-analyst-report-6.md (19 forms) and
 edg-backend's report 10 Part B: a range over structures with a matrix member (`owns_range(p, n)`,
 `p[e].m[j][l]`); a global and a `static` local of each shape; a cube member and a member array of
 structures with a matrix member; a three-dimensional array compound literal; a guarded range atom over
 matrices (question 397); markers on a matrix-row parameter; `pure` with one; the address of a row or of
 a matrix. Register each row's TAG from edg-backend's measured table where it has one
 (`unsupported_annotation` for the range atom, `unsupported_type` for a global, a `static` local and a
 literal, `unsupported_declaration` for a member) and say in the header which rows are registered from the
 record alone; at the run, a row whose tag differs is a class (a) candidate: report it, the measured tag
 decides, and it is listed as a correction. The Pins line says the form is not built yet (record 0064 item
 13, "Three dimensions") and names no session.
 THE STAGING PIN tests/memory/negative/matrix_reject_slice4_staging.c is RETIRED (question 404): both its
 rows' forms are built now (it verifies on j3). Delete it in the working tree (never `git rm`: the deletion
 is staged only in the commit), and say so. tests/README.md if it names the file.
 THE RUN, when the orchestrator says lane `edg` is yours: all new files once, both modes, serially, with a
 time per file; then the lint of your tree over j3's regeneration WITH the new tests' Viper and over j3's
 self-test output; `run_tests.py --check-headers`; scripts/test_lint_viper.py. Over 60 s: listed; over
 120 s at a load under 60: shrink it and run the shrunk file once.
 Report 11 (Write tool, build/m4.5e1e2e/test-mutator-report-11.md): the files with each expectation and its
 source; the run's table; every failure classified; what was not written; then hand back.

TASK H, AFTER G4 AND ONLY IF YOUR CONTEXT ALLOWS (otherwise list it as not done): in lane `work`:
 (1) your predecessor's two-table battery (build/m4.5e1e2e/g2/twotable_battery.py: each `requires` /
     `ensures` / `assert` / `invariant` line OUTSIDE `program_start` replaced by `false` in the two-table
     files of the audit corpora): read its output if it finished, re-run it with the lint of tm-l3a, and
     report how many such mutants lint clean and where: it measures whether the hole audit L3 found in
     `program_start` has a sibling in bodies and contracts;
 (2) audit L3's finding 4 (build/m4.5e1e2e/briefings/task-test-mutator-L3.md, its last paragraph): the
     regrouping weakness in `program_start`'s one-binder rows and `alloc_arr_struct_*`'s non-nested length
     facts, then `alloc_struct_*` and `copy_arr_*`, as raw-text tightenings shown by set-diff with the
     auditor's mutants as twins.

Your context is the limit: at about 450k tokens bring the state file up to date, snapshot your work (base
j3), say so, and stop.
