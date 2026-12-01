# il-analyst-4, report 5: slice 2 through 2h (loops, audit A2's items, two places in one contract) PROVED at il110; 2i (ranges over structures with a matrix member) NOT started

Worktree `.claude/worktrees/m4.5e1e2e`, nothing committed. State file `build/m4.5e1e2e/il-analyst-state.md` (table lines il94, il97, il110 and the "Instance 4 summary" with the exact next step). Files I changed: `src/vir/lower.cpp`, `src/vir/check.cpp`, `src/viper/selftest.cpp` (two calls added), `src/viper/selftest_cases38.inc` (untracked, new). Not touched: vir.h, vir.cpp, lowered.*, src/backend, tests/, scripts/. `src/viper/selftest_cases28.inc` and `_37.inc` carry my predecessors' changes only.

Start check: worktree `src/vir` + `src/viper` equal `refs/tmp/e1e2e-il81` (diff empty; `selftest_cases38.inc` identical to `git show il81:...`), lane `il` at il81 (d4781521), `git status` empty.

## Snapshot to join
**`refs/tmp/e1e2e-il110` (lane `il` is AT it, `git status --short` empty). `VIR_CASES_MIN` must become 3618** (il81: 3529; +89 lowering cases; rejection cases 581 -> 581: three removed, three added).
Intermediate proved snapshots: il94 (2g: loops), il97 (A2 items 1 to 3), il110 (2h). il94 and il97 are also provable on their own.

Conditions at il110:
- (a) Mac compile through the lock (`-Wall -Wextra -Werror`) by `il-run.sh` before every ship; `scripts/format.sh --check`: "94 files conform".
- (b) lane il: `cerastes-vir-selftest` **3618 lowering / 581 rejection / 0 problems**, 0 FAIL lines.
- (c) every new or changed case through Silicon by `run_tests.py` over a directory of those cases: il94 28 passed (mploop), il97 27 passed (A2 shapes; 3 new rc in the selftest), il110 33 passed (mpair, 23 s harness wall); and ALL 267 `e1e2f_` cases pass together (0 failed) at il110. No case was timed alone; the whole 267-case directory ran in about 3 minutes at a box load under 3; none is near 60 s (the largest group, 33 mpair, took 23 s).
- (d) all 7,168+ base outputs byte-identical (`il-cmp.sh`: "differing or missing vs base: 0"). Against il81: every output identical. Against il97 (A2): the one file below. **Output changed by name:** `e1e2f_mprange_two_owns_calls_in_one_expression_fail.vpr` (its pairing row now names first CELLS, see 2h); it still fails `unsequenced` as expected.
- (e) mutations below.

## 2g (il91 to il94): LOOPS in a function that holds a range over matrices
lower.cpp, per site:
| Site | Now |
|---|---|
| `RangePlace` | new `cells2` (rows of `cells2` cells: three bound variables) |
| `range_places` | new `is_matrix(site_pointee)` branch, via `range_rleaves` (one place, leaf {0}, `cells`/`cells2`), before the row branch |
| `rp_slot` (+`l`), `rp_quant`, `rp_what`, `range_place_hit`, `range_marked_rows` | taught the third index; `rp_slot` with a matrix place and a null `j`/`l` stops with an internal error (a matrix is never read as a row) |
| `range_row_amount` | `same_leaf` also compares `cells2` (a row against a matrix of equal `cells` count would have been read as one leaf); `inside` uses `rp_slot(.., k, j, l)` and `cells2` |
| cross-place case split (first cell of the range against arrays, ~23537) | passes `0` for row AND column, i.e. the first CELL (never the row slot) |
| automatic invariant conjuncts (`range_perm` with `cells2`, `cell_range_inv(rp_slot(k,j,l))`) | taught |
| `inv_row_elem` | new branch before the `size() != 1U` stop: `rb.kind == Param`, exactly two row indexes, root pointee a matrix, scalar `e.type`; cell = `loc(member(loc(member(loc(block_of(b), offset_of(b)+e1), 0), e2), 0), e3)`; no bound rows (a held cell is inside its object); framing only through `inv_read_at` (`range_place_hit` with the row and cell bounds) |
| liveness place type in `loop_places` | descends through every array level to the cell (was one level: a matrix parameter's `live` place stopped with "an array has no cell fields") |
check.cpp: the loop refusal (`holds_matrix_range` in the `While` case) is REMOVED in the same snapshot as the `inv_row_elem` branch. **Removed rc by name: `e1e2f_rej_mprange_loop`** (its form is a positive now). `holds_matrix_range` is unused and kept for 2i.

Cases (28, `e1e2f_mploop_*`): three nested loops reading over `reads_range` and `owns_range` (nested reads, wrong value, vacuity, body vacuity, a measure that reads a cell); invariant twins that read a cell differing from the pinned `a[0][0][0]` in exactly one index (first, second, third: each fails `invariant-entry`) and ones with the index high (first, second, third: `permission` at the read in the clause); no atom (unframed); the fill with three loops (+ vacuity, + body vacuity) and its three index-high twins (`fill_{first,second,third}_index_high`, real Silicon rows); callee calls inside a loop for a local cube and for a forwarded parameter (reading callee verifies, owning callee fails `invariant-preserved`); a callee that keeps a fraction of one cell before the loop (entry row) and in the body (liveness row + back-edge row); an address-taken local beside the range (positive + vacuity).
Mutation (e): the middle index replaced by 0 in the new `inv_row_elem` branch: `invariant_other_second_index_fail` and `invariant_second_index_high_fail` VERIFY (fail their expectations); source restored from `lower.keep.il93`, `cmp` clean.

## A2 (il94 -> il97): the auditor's four items
1. Finding 3: 27 cases for the three shapes (`e1e2f_w{d,m,n}_*`): `WD {m1[2][3]; k; m2[3][2]}`, `WM {n; a[6]; m[2][3]}`, `WN {struct N {p;q} s; m[2][3]}`. Read/write with each leaf's own bounds (index valid in the other matrix or in the array member only fails `out-of-bounds` against the right block: `wd_m1_row_index_valid_in_m2_only_fail`, `wd_m2_cell_index_valid_in_m1_only_fail`, `wm_m_row_index_valid_in_a_only_fail`, `wm_a_index_high_fail`, ...), zero fill (+ wrong twin), a loop with the invariant reading both leaves (+ wrong claim, + a body that writes the claimed cell). Zero-filled arrays only (finding 4's cost). **Mutations re-run:** il22m (the matrix leaf's permission with path {0}, `elem_mat_perm`): **21 of the 27 new cases fail**; il39m2 (`array_place_hit`'s `cells2` branch with path {0}): **8 of the 27 new cases fail** (all the WD/WM/WN loop cases); the scalar is not member 0 in any of the three structures.
2. Finding 8 (a) `place_through_index` looks through `ReportAt`; (b) a compound literal's hidden object of an array of structures with a matrix member is refused (`!local_array_type(t, true) && local_matrix_member_array_type(t)` on a compound-literal variable). rc: `e1e2f_rej_wmat_value_store_to_a_reported_element_from_an_aggregate`, `e1e2f_rej_wmat_compound_literal`. Mutation (both reverted): both rc fail ("got 0: (none)").
3. Finding 9: `local_array_reason` now says "an array member that is neither an array of scalars nor a matrix of scalars standing directly in the element, for example an array member of structures, or a nested structure that holds an array (decision 0064 item 2: the planning that follows this session decides it)"; rc `e1e2f_rej_wmat_reason_names_the_refused_member` pins it. No older test pinned the old text (grepped src/, tests/, scripts/, doc/).
4. Finding 4 (cost): kept to zero-filled arrays, one object per function. Nothing over 60 s.

## 2h (il100 to il110): TWO PLACES IN ONE CONTRACT with a matrix range among them
check.cpp: the `atoms()` refusal ("holds a range atom over matrices beside an atom on another place") is REMOVED. **Removed rc by name: `e1e2f_rej_mprange_two_pointers`, `e1e2f_rej_mprange_beside_a_cell_atom`** (positives now); `e1e2f_rej_mprange_marker` stays.
lower.cpp:
| Site | Now |
|---|---|
| `leaf_ranges_disjoint` | takes `ca2`/`cb2`; the loud stop on a matrix against another element is gone: the general case compares each range's first CELL (`deep_slot(p, offset_of(p), path, 0, 0)`) with the other's leaf by `leaf_meets(.., cells, cells2)`; why that is complete: a range that meets another has its first cell, or the other's, among the shared ones (a row block is one interval; any matrix cell has the cell (0,0) at its slot) |
| `leaf_ranges_disjoint`, same-type case (two ranges over matrices of one type) | **now compares the first CELL (0,0), not the first row slot.** Found by case `forward_two_ranges`: Silicon could not prove the slot row from f's two full permissions because a row slot `loc(member(slot,0),0)` carries no permission chunk; the cell does. Equality of the (0,0) cells is equivalent to equality of the matrix slots by injectivity of `loc` and `member`. Changes the text of `e1e2f_mprange_two_owns_calls_in_one_expression_fail` only |
| `atoms_disjoint` (the sequencing pairs), call rows 2b | pass `leaf_cells2` / `count2` |
| `elem_holds_field` | knows a matrix (it was loud: `range_returns` of two `reads_range` atoms, one a matrix, stopped with "an array has no cell fields") |
| entry rows, `range_returns`, `range_covers_cell` users | no change needed: they already carried the matrix (2c); the definition cases exercise them |

**What stands behind each pairing row** (each is a pure `assert` before the call, category `permission`, text "passes X and Y to `g`, which may be one object, once to own it"): the call's own precondition. A pairing row that Silicon cannot decide gives a false `permission` alarm (as `forward_two_ranges` did before the first-cell fix); a row that wrongly holds for overlapping objects would still be backed by the callee's `requires`, whose marked rows exhale each atom at full permission: the second exhale of a shared cell fails (`permission`, "calls `g`, which needs to own ..."). In every alias trap below both families of rows fail; the case pins the PAIRING row specifically (`fail_only("permission", call, 1U, 0U, "which may be one object")`), so a pairing row that passed would fail the case. For two `reads` atoms no pairing row is written (no owner among the two); the amount sums stand behind it.

Cases (33, `e1e2f_mpair_*`):
- definition: a cell, a range of scalars, a second range over matrices, each beside the range, writes through both and a check (+ wrong twin each);
- calls from a function that holds the objects: cell (reads callee keeps both values; owns callee loses `x`; vacuity), range of scalars (owns vacuity, reads), structure atom (`owns(*s)`, vacuity, plus the definition with a body), a range over structures (vacuity), two cubes as two ranges (owns vacuity, reads);
- **alias traps as failing cases:** a cell beside its matrix `g(c, 2, &c[1][1][2])`, a row as the scalar range `g(c, 2, &c[1][1][0], 3)`, one matrix twice `g(c, 2, c, 2)`, overlapping ranges `g(c, 2, c, 1)`; and through a forwarding function: `f(a, n)` giving both ranges to `g` as `(a, n, a, n)`, and `f(a, n)` giving a cell of its range as the callee's cell; the positive forwards `f(a, n, q)` -> `g(a, n, q)` and `f(a, n, b, m)` -> `g(a, n, b, m)` (+ vacuity);
- a matrix range beside a scalar range in ONE call expression: `wm(c, 2) + ws(p, 4)` verifies, `wm(c, 2) + ws(&c[1][1][0], 3)` fails `unsequenced`;
- loops beside a cell (`*q == 5` kept; claim 6 fails on entry; body writes `*q` fails `invariant-preserved`) and beside a range of scalars (reads: the amount sums; owns: kept / written twin).
Mutation (e): the three pairing sites (`leaf_ranges_disjoint` general and same-type, the range-against-cell `leaf_meets` row) made always-disjoint: `matrices_overlap`, `matrices_same`, `scalars_in_a_row` (and the cell-inside trap) fail; il106 (before the first-cell fix) is the other mutation: `forward_two_ranges` failed in Silicon.

## Guards: kept and lifted (slice 2 so far)
Lifted: the loop refusal and the two-places refusal for a matrix range. Kept (all fail closed, each with an rc): a marker on a matrix-row parameter, `pure` with a matrix-row parameter, the array-valued reads `a[i]`/`a[i][j]` in a contract (`mp_contract_row_read`, `mp_contract_matrix_read`), a row address as a value. `inv_row_elem` still stops loudly for any other depth-3 read in an invariant (a Named cube cell has its own branch; a Member/Global matrix is slice 3/4's).
Array-valued `a[i]` in a loop invariant: not separately probed beyond the contract rc; the invariant Deref of an array type cannot reach `inv_row_elem` (its branch requires a scalar `e.type`).

## Limits left (all fail closed)
1. **2i is not started**: ranges over structures with a matrix member (`struct W *p`, `owns_range(p, n)`, `p[e].m[e2][e3]` in code and contracts, calls, returns, the tie, loops with `p[e].x`). check.cpp's `element_arrays_direct_scalars` (~626, used at the range atom ~2047 and the `p[e]` position ~4844) still refuses such an element. Design notes for it are in the state file.
2. A matrix range beside a range over structures is built and has one call case (vacuity); a matrix range against a struct range with a matrix member waits for 2i.
3. `&c[1]` of a cube and `p + i` are M4.5e2: two matrices of one cube cannot be two ranges of a call (only `c` and overlaps that start at matrix 0 are expressible); the overlap trap is `(c, 2, c, 1)`.
4. Lint: no rule for the three-binder range quantifiers and the nested length facts of a range (the test-mutator's); real texts in `build/m4.5e1e2e/il-real-text/`: `e1e2f_mploop_{reads_nested,fill,keep_entry,cube_calls_a_reading_callee,forward_calls_an_owning_callee_fail,beside_a_local_cell,invariant_other_second_index_fail}.vpr`, `e1e2f_mpair_{cell_beside_the_range,call_cell_inside_the_matrices_fail,call_matrices_same_fail,forward_two_ranges,loop_cell_kept,loop_scalars_reads}.vpr`.

## Questions for the orchestrator
1. (fail-closed) Should slice 2 be closed here (without 2i) for the interim joined proof and audit round? The proved part is coherent (a matrix-row parameter with loops, pairing, forwarding, sequencing); 2i is the structure-element half and is a large, separate surface: a fresh instance should start it from the state file.
2. (listed, not fixed) A2's two message notes (a `?:` index worded "the row[0]"; a store with the element index outside worded "reads `v[i]`") are untouched, as told.

## What did not run
`scripts/lint_viper.py` (the test-mutator's), `check.sh`, `run_tests.py` over `tests/`, the encoder-side vprdiff (edg-backend's), per-case timings (whole-directory wall only), any lane but `il`. Nothing was committed. Snapshots: il90 to il110 (refs/tmp/e1e2e-il<N> and the `m` mutants); the keep copies `lower.keep.il93/il95/il97/il110`, `check.keep.il96/il97/il110`, `cases38.keep.il97/il103/il110` are in `build/m4.5e1e2e/`.
