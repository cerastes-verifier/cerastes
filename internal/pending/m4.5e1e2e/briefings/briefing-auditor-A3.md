You audit one snapshot of cerastes, a C/C++ -> Viper verifier (EDG front end -> VIR -> Viper/Silicon -> Z3),
for unsoundness, in the fourth session of the continuation of milestone M4.5e1e2. You are read-only in the
repository: never edit, write or commit there. Your report is returned as text; the orchestrator saves it.

THE SNAPSHOT is the commit c260a8b0 (refs/tmp/e1e2e-a3), checked out, source only, in
/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2e-audit3, and BUILT in the x86-64
box's lane `edg` (NOT `audit`, where another auditor is reading the lint: matt@clang4.cpp.al,
~/cerastes-e1e2/edg, container cerastes-e1e2-edg; checked: HEAD c260a8b0, `git status --short` empty,
kOpenDepth3 true). Run probes there only: from the session worktree
/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2e, every shell call that uses
scripts/box_lane.sh starts with `. build/m4.5e1e2e/box.env &&`, and `scripts/box_lane.sh run edg bash -c
'<cmds>'` is the form that works (inside: build/cerastes verify <file> --keep-vpr [--std=c23|c++20]). Keep
your probe programs in ONE directory of that lane, build/audit-A3/ (create it; the lane holds other build/
subdirectories of the encoder's owner: change nothing in them), name it in your report, and put the
load-bearing probe texts INLINE. Stop any probe that runs past ten minutes and report it as a timeout. Do
NOT run `cerastes-vir-selftest --help` (it takes `--help` as an output directory); run it as
`build/cerastes-vir-selftest <dir>`. The box is shared and loaded: times are upper bounds. Its `tail` is
uutils (`tail -n 3`). Run nothing on the Mac but reads. Delete nothing. If a permission is denied, stop that
action and say so.

WHAT IS UNDER AUDIT. Rounds A1 and A2 (build/m4.5e1e2e/auditor-report-A1.md and -A2.md in the session
worktree: read both first; do not repeat their findings; do check their should-fix items where this snapshot
claims to have met them) read the encoder's half of three dimensions and SLICE 1 of its lowering (automatic
locals of both depth-3 shapes, invariant reads, cell types), through the lowering's snapshot il47. THIS
ROUND'S DIFF is `git diff 93761421 c260a8b0 -- src/` (93761421 is round A2's snapshot): src/vir/lower.cpp
(573 lines changed), src/vir/check.cpp (+66), src/viper/selftest_cases38.inc (+2,053: 120 more lowering
cases, proved through Silicon by their owners; 3,618 lowering and 581 rejection cases in all, every base
output byte-identical by their reports). The encoder (src/backend) is unchanged since round A1. It is
SLICE 2 of three dimensions, built by two instances of the lowering's owner (their accounts:
build/m4.5e1e2e/il-analyst-report-4.md and -5.md, with the state file il-analyst-state.md: read them for
what changed per site, the mutations, and "Facts"):
 - 2a: A ROW PARAMETER WHOSE ROW IS A MATRIX (`T a[][R][C]`, `T a[N][R][C]`, `T (*a)[R][C]`) in code: new
   `matrix_param_type` / `any_row_param_type` in check.cpp beside `row_param_type`.
 - 2b: THE CONTRACT READ `a[e][e2][e3]`: `contract_row` takes a Param chain whose length equals the
   pointee's depth; `same_elem_base` now compares EVERY index step (it compared only the outermost before:
   read that hunk for what it means for depth 2); `param_row_cell`.
 - 2c: `owns_range(a, n)` / `reads_range(a, n)` OVER MATRICES: `range_atom_value`, `range_returns`, the call
   rows, the framing of reads, `site_fields`, `memory_fields`, `range_covers_cell`, the effect records and
   the sequencing of two calls; a distinct `RLeaf` type; `range_leaves` and the old `leaves_of` now stop
   loudly on a matrix, where they WRAPPED IT SILENTLY AS A SCALAR LEAF before.
 - 2f: THE TIE of a cell's entry and exit state under `reads_range` only (question 367), three indexes in
   the key.
 - 2g: LOOPS in a function that holds a range over matrices: `RangePlace::cells2`, `range_places`,
   `rp_slot`/`rp_quant`/`rp_what`, `range_place_hit`, `range_marked_rows`, `range_row_amount` (its
   `same_leaf` now compares `cells2`); a new Param branch of `inv_row_elem` for two indexes, WHICH HAS NO
   BOUND ROWS AND IS FRAMED ONLY THROUGH `inv_read_at` (its owner says so: check what stands behind a read
   whose index is outside its row or its matrix); the liveness place type in `loop_places` now descends to
   the cell.
 - 2h: TWO PLACES IN ONE CONTRACT with a matrix range among them: `leaf_ranges_disjoint` with `ca2`/`cb2`;
   the same-type slot row now compares FIRST CELLS, not the first row slot ("Silicon could not prove it from
   the row slot, because a row slot carries no permission chunk and a cell does"); `atoms_disjoint`, the call
   rows, `elem_holds_field`. Its owner states what stands behind each pairing row: the call's own
   precondition (the callee's marked rows exhale each atom at full permission); for two `reads` atoms no
   pairing row is written and the amount sums stand behind it.
 - An exit 3 found and fixed by its owner (two calls of a callee that owns a matrix range in one
   expression: now the `unsequenced` row).
 - Round A2's items: three more element shapes in the self-test (two matrix members; a matrix beside an
   array member of scalars; a nested by-value structure beside a matrix), two check.cpp backstops
   (`place_through_index` through `ReportAt`; a compound literal's hidden object), a refusal text.
 NOT built in this snapshot, and required to stop with a diagnostic at a C line, never an internal error and
 never a proof: a RANGE OVER STRUCTURES WITH A MATRIX MEMBER (`struct W *p`, `owns_range(p, n)`,
 `p[e].m[j][l]`); a global, `static` or member array of matrices; the second shape as a global, `static`
 local or member; markers on a matrix-row parameter; `pure` with one; array-valued `a[i]`, `a[i][j]` in a
 contract; the address of a row or of a matrix (`&a[i]`, `&c[1]`).
 The snapshot's tests/memory/matrix_depth3_member*.c (34 files) are slice 1's tests for the second shape,
 written and registered, being run for the first time elsewhere tonight; they are not this round's. There
 are NO C-level tests for slice 2 yet: your probes are what they will be written from. The lint
 (scripts/lint_viper.py) has no rule for slice 2's text yet and is not this round's either.

READ FIRST, besides the reports named above: record 0064 (internal/decisions/0064-*.md in the audit
worktree): items 3, 7, 8, 10, 11 and 13 (the paragraphs on array-of-rows parameters, "`Ptr(Array)` in the
VIR", "A row parameter is read only so", "The two states of a row parameter's element", and the bullet
"Three dimensions"); the plan's audit lists "Round C1" and "Round E" in
.claude/plans/m4-5e1e2b-arrays-of-structures.md section 7 (the alias traps; the pairings; the amounts;
"`Ptr(Array)` reaching any position but a parameter"; "a range over rows whose count the inner bound does not
match"); build/m4.5e1e2e/edg-backend-report-2.md (the encoder's VIR for `a[e][e2][e3]` and the row parameter's
spellings).

WHAT COUNTS MOST, in this order: a program that is wrong and verifies; a pair of sites that can overlap and
escapes the pairing rows, the framing or `f__wf`'s facts (two ranges over matrices; a matrix range beside a
cell, a row, a range of scalars, a structure atom; the same through a forwarding function; in one call
expression); a length fact of a range that is assumed on some path and never discharged (a caller that
passes fewer matrices than `n`; a matrix of another inner shape: the front end refuses a mismatch of inner
bounds at a call, check that no cast or typedef gets one through); a contract read that is framed although
its indexes are outside the range, the matrix or the row; an invariant read under a range with an index
outside (the new `inv_row_elem` branch has no bound rows); the tie of question 367 written under
`owns_range`, or with a key that drops an index (two cells of one matrix sharing a ghost); a callee's writes
through a range over matrices not recorded, so that a loop or a later read keeps a value the callee wrote;
a matrix read as a row or a row as a cell by any walker (`RLeaf` is a distinct type: look for a path that
reaches an older walker anyway, and for a depth-2 path that the `cells2` parameters changed); a `Ptr(Array)`
node of depth 3 in any position but the three the record names; a construct accepted that the record
rejects; a rule with no must-fail case. A wrong program that verifies and is not of this diff is reported
too, first.

YOUR CHECKLIST FOR THIS ROUND
 1. The row parameter in its three spellings and through a typedef (`typedef int mat[2][3];` with `mat *a`,
    `mat a[]`, `mat a[2]`): the three bound rows of `a[i][j][l]` (the first against the range, the second
    and third against the matrix and the row); a call with a local cube, with too few matrices, with a
    count past the cube; a forwarded parameter; a declaration without a body; two declarations whose inner
    bounds differ.
 2. Contract reads `a[e][e2][e3]` in `requires`, `ensures`, `decreases` and under `cerastes_old`: framed only
    inside the range and the blocks; `f__wf`'s ghosts one per leaf path and slot (a contract that reads two
    cells differing in one index only: each of the three); the tie under `reads_range` and its absence under
    `owns_range` (an `ensures` that relies on an entry value under `owns_range` must fail).
 3. The alias traps, each as a failing program with its verifying neighbour: a cell beside its matrix; a
    row beside its matrix; one matrix twice; two overlapping ranges of matrices; a range of scalars that is
    a row of the cube; a structure atom or a range over structures beside the cube; each also through a
    forwarding function, at symbolic indexes, and in one call expression with a second call. Its owner pins
    six; look for a seventh.
 4. Amounts: `reads_range` twice on one cube in one call; a caller that holds the cube by a fraction (it is
    itself a `reads_range` function) and passes it on, once and twice; the minimum over every leaf.
 5. Loops: a fill and a sum over a parameter's matrices with `a[e][e2][e3]` in the invariant; an invariant
    read with each index outside in turn, at entry and at the back edge (what reports it: say the category;
    a read that is outside and verifies is the finding this point exists for); a callee in the loop that
    owns the range, that reads it; a value the callee wrote that the loop must not keep; a cell of another
    range the loop must keep.
 6. Sequencing: two calls in one expression (own/own, own/read, read/read), a call beside a cell access.
 7. What is NOT built (the list above): each rejected at a C line, never exit 3, never verified; in
    particular every spelling of a range over `struct W` with a matrix member and of `p[e].m[j][l]`.
 8. No existing program's verdict changes: read the hunks of shared functions (`same_elem_base`,
    `range_row_amount`'s `same_leaf`, `leaf_ranges_disjoint`, the slot row of two ranges, `range_leaves`,
    `loop_places`' liveness place, `contract_row`) for a depth-1 or depth-2 path whose emitted text or
    verdict could differ; the owners report every base output byte-identical and one il81 output changed by
    design (`e1e2f_mprange_two_owns_calls_in_one_expression_fail`).
 9. Round A2's items as this snapshot meets them: the three element shapes' cases exist and its two
    mutations fail them (by reading the owner's account; reproduce one if you can without editing the tree:
    a scratch copy of the source in your probe directory is not the tree); the two backstops.

REPORT: a numbered list of findings with file:line and severity (blocking / should fix / note), then the
claims you reproduced and those you could not, then what you did not read or check. End with a table of the
probe programs (by file name in build/audit-A3/) fit to become C-level tests: a positive and its failing
twins per rule, each with the verdict and the time it gave.
