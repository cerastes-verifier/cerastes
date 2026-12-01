[Read build/m4.5e1e2e/briefings/common.txt first, then build/m4.5e1e2e/briefings/briefing-test-mutator-1.md
for your role, your files and the lint's rules of work. This file says where you start and what your tasks
are; briefing-test-mutator-2.md and -3.md are history you need not read.]

You are test-mutator-4: you continue from build/m4.5e1e2e/test-mutator-state.md (READ IT FIRST) and from the
reports build/m4.5e1e2e/test-mutator-report-4.md, -5.md and -6.md (2 and 3 if you need the lint step's
start). You hold lane `work` and scripts/run_tests.py there.

WHERE THINGS STAND (03:35 UTC)
- Commit 8 (b4c4966a) holds the lint step's items 1 and 2 and question 395's files. Everything later is
  uncommitted in the worktree and in the snapshot refs/tmp/e1e2e-tm-d16 = the joined snapshot j1 with
  scripts/ and tests/ as your predecessor left them: the cube's lint rules; the cube's 30 tests plus 10 that
  audit round A1 asked for (all run once on j1, all passing); the rest of the lint step (questions 373,
  379, 380, finding 4's range checks, two admissions: question 390's shape 1 and the five-globals unit).
  The worktree's scripts/ and tests/ equal that ref (checked by the orchestrator at 03:33). Lane `work` is
  at that ref, clean; its binaries are j1's (the base + the encoder with kOpenDepth3 TRUE + the lowering of
  a local cube, il11).
- WHEN YOU SHIP TO LANE `work`: snapshots with `scripts/box_lane.sh snap <name> refs/tmp/e1e2e-j1 -- scripts
  tests` (base j1, only your paths differ), and after each ship `git diff --stat refs/tmp/e1e2e-j1 HEAD --
  src` in the lane is empty. Never build the lane: edg-backend does, for a joined proof.
- THE BOUNDARY (question 357), unchanged: no amount rule, no guard rule and no kept-flag rule of
  scripts/lint_viper.py is loosened. A rule that admits text is tied to the trusted method's or the group's
  own counts and written from real emitted text, with refusing twins. If a permission is denied, stop that
  action and report it; do not reach the same end another way.
- The lowering is ahead of you: slice 1 of three dimensions is complete at the il-analyst's snapshot il47
  (shape (ii), an automatic local `struct W { ...; T m[R][C]; ... } v[N]` with `v[i].m[j][l]`; reads of a
  cell in loop invariants and measures; `bool`, enumeration and pointer cells; `p = &v[i]`), it is being
  audited (round A2), and an end-to-end probe (e2e2) has put the encoder's real output through it. Slice 2
  (row parameters, ranges) is being built. Lane `work`'s binaries do NOT have il47 yet.

TASK E, FIRST: THE LINT'S ORDINARY RULES FOR SHAPE (ii) (record 0064 item 13, bullet "Three dimensions": read
it). REAL TEXT to write from: the C-level Viper of the end-to-end probe in build/m4.5e1e2e/e2e2/vpr/
{c23,cxx20}/ (verifying probes) and vpr/fail/, with the lint's problem lines over it in
build/m4.5e1e2e/e2e2/lint-{c23,cxx20}.txt and lint-fail-*.txt (the lint then was j1's: 140 problems in 22
verifying files; build/m4.5e1e2e/edg-backend-report-6.md); and the self-test's text in
build/m4.5e1e2e/il-real-text/ (e1e2f_wmat_zero_fill.vpr, e1e2f_wmat_first_zero_fill.vpr,
e1e2f_wmat_pointer_member_zero_fill.vpr and two loop files). edg-backend is measuring the lint over il47's
WHOLE self-test output now (build/m4.5e1e2e/edg-backend-report-7.md and build/m4.5e1e2e/lintmeas/ when they
exist): use it as the list of cases your rules must clear.
 E1. Write ONLY these, each tied to the allocation's own clause set, each with refusing twins: the
     allocation `alloc_arr_struct_<n>_<tag>` with a MATRIX LEAF (per matrix member the three quantifiers
     over (k, j, l) with the cell at the member's OWN index; the scalar leaves' one-binder quantifiers
     unchanged; the nested length facts as `struct_lens` writes them), its zero fill
     `zero_arr_struct_<n>_<tag>`, and the scope exit's rows tied to the allocation. Twins at least: the
     matrix leaf's rows at member index 0 when the matrix is member 1 (and the reverse for a matrix-first
     structure); a count that is not the allocation's; a (receiver, field) given twice; a matrix leaf the
     allocation does not state; the third index dropped; a scalar array member's rows written with the
     matrix's counts (a structure with both).
 E2. THEN, WITHOUT ANY FURTHER EDIT, run the lint over every shape (ii) file that has a loop (the e2e2 loop
     and invariant probes; the self-test's loop and invariant cases) and report, per file, every remaining
     problem line verbatim. The e2e2 run showed a kind on those files that the cube never drew:
     "`old[label]` outside item 8's loop conjuncts of decision 0059 (the flags kept, the values kept)". For
     the cube the loop rows passed with no rule change once its allocation rule existed. Which case shape
     (ii) is decides question 401:
     - loop files CLEAN after E1 with no edit at any kept-flag, guard or amount site: say so, and add three
       refusing twins on real loop text: a kept row at member index 0 when the matrix sits at member 1; a
       kept row with a wrong count; a kept row over a leaf the allocation does not state;
     - `old[label]` lines REMAIN: STOP THERE. Do not edit `index_row_problem`, the kept-row tests or any
       kept-flag, guard or amount function to admit them. Report the remaining lines, the function that
       refuses them and what admitting them would take, and go on with Task F.
 Proof of E: test_lint_viper.py; the lint over j1's regeneration (7,491) and self-test output still clean;
 the audit-corpus set-diff (your predecessor's tools lintcmp.sh and shardlint.sh; lists beside
 build/m4.5e1e2e/lintstep/, which stays as it is): NEW lines only where a twin says so, and every GONE line
 listed with its site. Report 7 after E (Write tool, build/m4.5e1e2e/test-mutator-report-7.md), and hand
 back: question 401 is ruled on from it.

TASK F, AFTER E (write now, run when the orchestrator names the joined build that holds il47): the C-level
tests of the rest of slice 1, each expectation registered in its header before any run, one failing row per
function, small arrays (`struct W { int n; int m[2][2]; } v[2]`, `int c[2][2][2]`), from the record and from
MEASURED outcomes (edg-backend-report-6.md's table of e2e2 probes; build/m4.5e1e2e/e2e2/ has every probe
source; audit round A2's report, when it exists, ends with a list of probes fit to become tests):
 - the member draft pair in internal/pending/m4.5e1e2d/depth3-drafts/ (matrix_depth3_member.c.txt and
   negative/matrix_depth3_member_wrong.c.txt) moves into tests/memory/ under its names; e2e2 measured it as
   drafted (the twin's message counts the member's own indexes: "second index ... outside m[j]");
 - shape (ii): a pair per rule (the three bound rows; an unwritten cell; initializer with zero fill; the
   matrix as the FIRST member and beside a scalar array member; `&v[i].m[j][l]`; a row and the matrix as
   arguments; `p = &v[i]` with `p->m[j][l]` and a callee with `owns(*p)`; a loop; sequencing; scope exit and
   lifetime); question 392's family (an unatomed pointer to the cell's type; two `reads` atoms at a call);
 - whole values (question 396): ONE pin file with a row per whole-value position, each rejected
   `unsupported_type` at its C line as e2e2 measured, and a positive for the cell-by-cell copy and for
   `t = *p` through a pointer (the read alone: 30 s). The whole copy through a pointer WITH a read back
   (`*p = t; u = *p;`) gets no verdict in 300 s (532 s with a longer timeout; the record lists the cost): do
   NOT write it as a default-tier test; one long-tier candidate may be proposed in your report, not added;
 - reads of a cell in a loop invariant and in a measure, for a cube and for `v[e].m[e2][e3]`: value kept;
   wrong at entry (`invariant-entry`); a cell the loop writes (`invariant-preserved`); the element index
   outside the array, which reports TWO rows (the element's `out-of-bounds` and the framing `permission`:
   il-analyst report 3, question 2): register both;
 - cell types for a matrix member (the cube's pair exists);
 - the fail-closed false alarm your predecessor found (build/m4.5e1e2e/lint3/
   removed_other_cube_by_callee.c: after a loop whose body passes `c[i]` to a range callee, a true claim
   about ANOTHER cube fails): one pin named `..._false_alarm.c` with its registered `check` row, saying in
   its Pins line that it is record 0064 item 10's reach by field.
 Cap for Task F: 40 files. Later, on the orchestrator's message: slice 2's tests (the row-parameter draft
 pair is in internal/pending too) and its lint rules.

Your context is the limit: at about 450k tokens bring the state file up to date, say so, and stop.
