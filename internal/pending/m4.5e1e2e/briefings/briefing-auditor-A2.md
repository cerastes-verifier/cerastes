You audit one snapshot of cerastes, a C/C++ -> Viper verifier (EDG front end -> VIR -> Viper/Silicon -> Z3),
for unsoundness, in the fourth session of the continuation of milestone M4.5e1e2. You are read-only in the
repository: never edit, write or commit there. Your report is returned as text; the orchestrator saves it.

THE SNAPSHOT is the commit 93761421 (refs/tmp/e1e2e-a2), checked out, source only, in
/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2e-audit (the orchestrator moves
that worktree to this commit before you start; check `git -C <that path> log -1 --format=%h`), and BUILT in
the x86-64 box's lane `audit` (matt@clang4.cpp.al, ~/cerastes-e1e2/audit, container cerastes-e1e2-audit;
checked: HEAD 9376142, `git status --short` empty, kOpenDepth3 true). Run probes there only: from the
session worktree /Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2e, every shell
call that uses scripts/box_lane.sh starts with `. build/m4.5e1e2e/box.env &&`, and `scripts/box_lane.sh run
audit bash -c '<cmds>'` is the form that works (inside: build/cerastes verify <file> --keep-vpr
[--std=c23|c++20]). Keep your probe programs in ONE directory of that lane, build/audit-A2/ (create it;
build/audit-A1/ is the last round's: read it, change nothing in it), name it in your report, and put the
load-bearing probe texts INLINE in the report: the orchestrator copies the directory when your report
arrives. Stop any probe that runs past ten minutes and report it as a timeout. The box is shared and loaded
(load 60 to 90): times are upper bounds. Its `tail` is uutils (`tail -n 3`). Run nothing on the Mac but
reads. Delete nothing. If a permission is denied, stop that action and say so.

WHAT IS UNDER AUDIT. Round A1 (build/m4.5e1e2e/auditor-report-A1.md in the session worktree: read it first;
do not repeat its findings; do check its should-fix items where this snapshot claims to have met them) read
the snapshot a5995ae1: the lint step, the encoder's half of three dimensions, and the lowering of an
automatic local `T c[N][R][C]` (shape (i)). THIS ROUND'S DIFF is
`git diff a5995ae1 93761421 -- src/ scripts/lint_viper.py scripts/test_lint_viper.py tests/`:
 (T2) THE REST OF SLICE 1 of three dimensions, by a second instance of the lowering's owner:
     src/vir/check.cpp +62, src/vir/lower.cpp +194, src/viper/selftest_cases38.inc +1,933 (107 more lowering
     cases and 16 more rejection cases, proved through Silicon by their owner: 147 `e1e2f_*` cases, 3,498 /
     571 in all, every base output byte-identical by its report). Built:
     - shape (ii): an automatic local `struct W { ...; T m[R][C]; ... } v[N]`, `v[i].m[j][l]` (a distinct
       ordered leaf list `elem_leaves_deep` with `ElemMat`; `agg_array_alloc_method`'s matrix-leaf clauses;
       the scope exit; loop places per leaf; `ap_perm` now passing the leaf path, which its owner calls a
       SILENT site it found and fixed: it would have quantified member 0's cells);
     - a new check.cpp rule by type and path: a whole-structure `Store` (from an Aggregate or a call) of a
       structure with a matrix member into a place reached through an index step is refused;
     - reads of a cell in a loop invariant or a measure, `c[e][e2][e3]` (a NEW branch of `inv_row_elem`) and
       `v[e].m[e2][e3]` (which was ALREADY accepted before anyone designed it: its owner says so, proved it
       with cases and a mutation, and asks you to read `inv_row_elem`'s Member branch, `inv_read_at` and
       `array_place_hit`'s `cells2` branch with that in mind);
     - `bool`, enumeration and pointer cells for both shapes;
     - `struct W *p = &v[i]` with `p->m[j][l]`, a cell-by-cell `t = *p`, and an Aggregate store through `p`.
     NOT built in this snapshot, and required to stop with a diagnostic at a C line, never an internal error
     and never a proof: a row parameter whose row is a matrix; a range over structures with a matrix member;
     a global, `static` or member cube; shape (ii) as a global, `static` local or member; `p[i].m[j][l]`
     through a pointer parameter under any atom.
 (L2) THE LINT'S RULES FOR THE CUBE (scripts/lint_viper.py +49 -10 over round A1's snapshot, and
     scripts/test_lint_viper.py's class PartECubeTests with fixtures scripts/testdata/part_e/real_cube_*):
     `alloc_arr_mat_<t>_<R>_<C>` and `zero_arr_mat_<t>_<R>_<C>` pinned by name with generated clause sets
     (the nested length facts only; the flat form refused), `canonical_inner_binder`, and the prefix tuples
     at the four places that tell a row allocation from other allocations. The lint is a tool over emitted
     text: no verdict passes through it; what can go wrong is that it now passes Viper it must refuse. It
     has NO rule yet for shape (ii)'s allocation text (`alloc_arr_struct_<n>_<tag>` with a matrix leaf): say
     what the unchanged rules do with that text, as a note.
 (B1) tests/memory/matrix_depth3*.c and tests/memory/negative/matrix_depth3*.c (30 files; they ran once on
     the same src as round A1's: 29 as registered; the thirtieth, matrix_depth3_shapes_wrong.c, has an
     unlisted warning that is being fixed) are shape (i)'s tests. There are NO C-level tests for shape (ii),
     the invariant reads or the cell types yet: they are written after this round, and your probes are what
     they will be written from.
The encoder (src/backend) is unchanged since round A1.

READ FIRST: build/m4.5e1e2e/auditor-report-A1.md; build/m4.5e1e2e/il-analyst-report-3.md (the owner's
account of this diff: per site, its mutations, its questions, "Facts for the audit") and the state file
build/m4.5e1e2e/il-analyst-state.md (the silent-site sweep); record 0064 (internal/decisions/0064-*.md in
the audit worktree): items 3, 5, 6, 10, 11 and 13's bullet "Three dimensions"; build/m4.5e1e2e/
edg-backend-report-3.md (the table of whole-value positions: which reach the VIR cell by cell, which as an
Aggregate); test-mutator-report-4.md, "PART 2", for (L2).

WHAT COUNTS MOST, in this order: a program that is wrong and verifies; a trusted contract (the matrix-leaf
clauses of `alloc_arr_struct_<n>_<tag>` and its zero fill) that can be unsatisfiable, gives a (receiver,
field) pair twice, or tells a caller something that is not true of C; a matrix leaf read with another
member's path (the `ap_perm` family: look for a SECOND site of the same kind: any place that builds a
receiver for a matrix leaf of an element and takes the default path {0}); a length fact assumed on some path
and never discharged; an invariant read that is framed by the wrong place, or not framed at all; a bound row
missing or against the wrong block's length; a sequencing or loop-reach key that drops an index or a member
step; a construct accepted that the record rejects; a rule with no must-fail case. A wrong program that
verifies and is not of this diff is reported too, first.

YOUR CHECKLIST FOR THIS ROUND
 1. Shape (ii)'s trusted allocation text against C and the record: per matrix leaf the three quantifiers
    over (k, j, l) with the cell at the member's OWN index; scalar leaves and several matrix members beside
    each other; the matrix as the first, a middle and the last member; two structure types with matrix
    members of different shapes in one function; the nested length facts from `struct_lens`.
 2. `v[i].m[j][l]`: the three bound rows each against its own block; a matrix member and a scalar array
    member in one element (`v[i].a[j]` beside `v[i].m[j][l]`: one must never be read with the other's path
    or count); one past the end only at the last index; `&v[i].m[j]` and `&v[i].m` rejected.
 3. Whole values (question 396): every whole-value use of an element with a matrix member rejected at its C
    line (round A1 found no miss on shape (i)'s build; shape (ii) is now live behind it: try again with the
    object real); the new check.cpp Store rule; and THROUGH A POINTER (`struct W *p = &v[i]`): `p->m[j][l]`
    read and written, `t = *p` and `*p = t` and `*p = *q` cell by cell (two pointers into ONE array, the
    same element and different elements: is a copy `*p = *q` with p == q right, and with p != q does it
    read every source cell before it stores?), an Aggregate store through `p`, `p` passed to a callee with
    `owns(*p)` or `reads(*p)` while the caller holds the array: values kept and lost exactly where they
    must be; two pointers to two elements passed to one callee, and to the same element (the pairing row).
 4. Loop-invariant and measure reads: a cell the loop does not write keeps its value; a cell it writes does
    not (by name, through a pointer, through a callee, in an inner loop); an invariant that reads another
    cube's or another member's cell; an index of the read outside its block at entry and at the back edge;
    an unwritten cell; the read under `&&`, `||`, `?:` and in a measure; `*q` and `q == &c[..]` forms; for
    shape (ii), is the read framed by the matrix leaf's own place and by nothing else (a scalar member's
    place; another matrix member's place; a row's)?
 5. Loops over shape (ii): writes of `v[i].n` and of `v[i].m[j][l]` in one loop (reach by field: `int`
    cells share a field: values lost where they must be, false alarms listed, never a kept value that was
    written); flags; nested loops.
 6. Sequencing and question 392's family for shape (ii) (the matrix as the FIRST member; a pointer member;
    an unatomed pointer to the cell's type; a call with two `reads` atoms; two `owns` atoms on one element).
 7. Cell types: a cube and a matrix member of `bool`, of an enumeration (the value range rows) and of
    pointers (null, liveness, a pointer cell that points into the same cube).
 8. With the gate open, every depth-3 form NOT built yet (the list above): rejected at a C line, never exit
    3, never verified. Round A1 measured 58 forms on its build; re-run a sample on this one, and all of the
    shape (ii) forms that changed status.
 9. That no existing program's verdict can change: read the hunks of shared functions (`mat_perm`'s new
    parameter and its default, `ap_perm`, `inv_row_elem`, `agg_array_alloc_method`, `array_scope_exit`,
    `automatic_array_type`) for a depth-1 or depth-2 path whose text could differ.
 10. (L2): can the cube's lint rules be made to pass a wrong allocation (a name whose bounds are not the
    clauses' bounds; a clause set with a (receiver, field) twice; the inner length fact with the wrong
    binder or missing; a `zero_arr_mat` that returns less than it takes)? Its owner reports 25 + 140 + 1,224
    mutants refused; look for a class of mutant it did not try.

REPORT: a numbered list of findings with file:line and severity (blocking / should fix / note), then the
claims you reproduced and those you could not, then what you did not read or check. Say for each probe
family which programs you ran. End with a list of the probe programs (by file name in build/audit-A2/) that
you judge fit to become C-level tests: a positive and its failing twin per rule, each with the verdict it
gave.
