# edg-backend report 7: the lint over the VIR self-test output of il47, and over e2e2's C-level files (measurement only)

2026-12-01. No file of the tree changed, no lint rule touched. The lint run is the copy of refs/tmp/e1e2e-j1 (`scripts/lint_viper.py`, = tm-b2c's), from a `git archive` scratch tree (build/m4.5e1e2e/e2e2/lintroot/, which finds internal/decisions), the glob form check.sh uses (`python3 -I .../lint_viper.py <dir>/*.vpr`), run on the Mac (python only, no binary).

## Answer in short
1. **Every older case is clean**: the 3,351 cases of the baseline and every one of the 62 `e1e2f_cube_*` cases draw no problem line. All 676 problem lines are in the 85 `e1e2f_wmat_*` cases (shape (ii): `struct W v[N]` with a matrix member), and every one of those 85 draws at least one line.
2. **The self-test's shape (ii) cases and the C-level shape (ii) probes draw the same four kinds and no other kind**, so on kinds the two texts DO predict each other this time. Differences are only counts.
3. **The `old[label]` kind appears only with a shape (ii) loop or invariant**, in 26 self-test cases (67 lines) and 15 C-level probes (15 lines); the cube's 12 invariant, 9 loop and 1 measure self-test cases and the cube C-level invariant and measure probes draw none. In every file that has it, the file also has the allocation-method problem; but 85 of 85 shape (ii) self-test files (and 52 of 52 shape (ii) C-level files) have the allocation-method problem, so the files cannot separate the two. What separates them is the LINE: **every `old[label]` line is the same Viper line as a `forall outside the shapes` line** (67 of 67 self-test lines; 5 of 5 and 10 of 10 at C level), and the lint's code (read, not changed) emits the `old[label]` line whenever the row on that line is not accepted (`if not (ok and ...)` at the `has_old` test). That `forall` line is, in 100 percent of the cases, "which is no local matrix of this method" (the row's receiver `v_v__N` has no allocation the lint recognises). So by reading, the kept-row refusal is a consequence of the unrecognised allocation; not shown by an experiment (that needs a changed rule).

## 1. The self-test output of the e2e2 build (il47, 3,498 cases, in lane `edg` build/e1e2e-e2e2/proof/vir, copied to build/m4.5e1e2e/lintmeas/il47vir/vir)
`lint_viper: 676 problems in 3498 files` (the tool's "in N files" is the files linted), rc 1. Problem lines verbatim (paths `il47vir/vir/<case>.vpr:<line>:`): build/m4.5e1e2e/lintmeas/il47-vir.txt. The tables are made by build/m4.5e1e2e/lintmeas/an.py and classify.py (output of the latter: il47-classify.txt).

### (a) By kind (4 kinds; no other kind). Each quoted once, verbatim, with one example
| Kind | Lines | Files | Example |
|---|---|---|---|
| allocation method not trusted | 85 | 85 | `e1e2f_wmat_address_one_past_the_row.vpr:31` |
| zero fill method not trusted | 69 | 69 | same file `:57` |
| `forall` outside the shapes | 455 | 85 | `e1e2f_wmat_first_loop_nested_reads.vpr:118` |
| `old[label]` kept-row | 67 | 26 | `e1e2f_wmat_first_invariant_keeps_a_cell.vpr:107` |

Verbatim:
- ALLOC: `il47vir/vir/e1e2f_wmat_address_one_past_the_row.vpr:31: `method alloc_arr_struct_0_W` is not the trusted array allocation of decision 0059 item 3: (an element that is a structure, decision 0064 items 3 and 6) `ensures forallk:Int,j:Int,l:Int::{loc(member(loc(member(loc(block_of(r),k),1),j),0),l)}0<=k&&k<n&&0<=j&&j<2&&0<=l&&l<3==>acc(loc(member(loc(member(loc(block_of(r),k),1),j),0),l).v_int)` is not one of the clauses of decision 0064 items 3 and 6`
- ZERO: `il47vir/vir/e1e2f_wmat_address_one_past_the_row.vpr:57: `method zero_arr_struct_0_W` is not the trusted zero fill of decision 0059 item 3: (an element that is a structure, decision 0064 items 3 and 6) `requires forallk:Int,j:Int,l:Int::{loc(member(loc(member(loc(block_of(r),k),1),j),0),l)}0<=k&&k<n&&0<=j&&j<2&&0<=l&&l<3==>acc(loc(member(loc(member(loc(block_of(r),k),1),j),0),l).v_int)` is not one of the clauses of decision 0064 items 3 and 6`
- FORALL: `il47vir/vir/e1e2f_wmat_first_loop_nested_reads.vpr:118: `forall` outside the shapes of decision 0059: the `alloc_arr_<t>` and `zero_arr_<t>` contracts, a marked range row (`assert`), the range `exhale` and item 8's loop conjuncts (and `domain Block`'s axioms) and decision 0060 item 16's range-atom rows (the quantifiers of a method's `requires` and `ensures` and their pure `assert` rows): a `kept_value` row of a `invariant` over `0 <= k && k < 2` of `v_v__0`, which is no local matrix of this method: a literal first range is the allocation's, or a marked `assert` permission row's (decision 0064 item 17)`
- OLD: `il47vir/vir/e1e2f_wmat_first_invariant_keeps_a_cell.vpr:107: `old[label]` outside item 8's loop conjuncts of decision 0059 (the flags kept, the values kept)`

The 455 FORALL lines all end in the same clause, "which is no local matrix of this method" (decision 0064 item 17), by row kind: 262 `acc` rows of an `exhale` (scope exit), 84 `acc` rows of an `invariant`, 42 `kept_flag` rows of an `invariant`, 42 `range` rows of an `invariant`, 25 `kept_value` rows of an `invariant`. ZERO is absent from 16 cases that have no initializer or zero fill.

### (b) By case family
| Family | Cases | With problems | Problem lines by kind |
|---|---|---|---|
| older cases (everything not `e1e2f_`, 43 prefixes, e.g. e1e2a_guard, e1e2b_*, e1e2d_*, e1e2e_*: sarr, tsarr, gmat, mmember, matrix, rowparam ...) | 3,351 | **0** | none |
| `e1e2f_cube_*` (shape (i), the local cube): all 62, of which 12 `*_invariant_*`, 9 `loop`, 1 `measure_reads_a_cell`, 9 cell-type (`bool`/`enum`/`pointer`), 8 bounds/address, 5 sequencing, 18 other | 62 | **0** | none |
| `e1e2f_wmat_*` (shape (ii)), all | 85 | 85 | ALLOC 85, ZERO 69, FORALL 455, OLD 67 |
| ... `*_invariant_*` | 12 | 12 | ALLOC 12, ZERO 11, FORALL 96, OLD 12 |
| ... loop (`*_loop_*`) | 13 | 13 | ALLOC 13, ZERO 12, FORALL 193, OLD 54 |
| ... measure (`measure_reads_a_cell`) | 1 | 1 | ALLOC 1, ZERO 1, FORALL 8, OLD 1 |
| ... cell-type (`bool_`/`enum_`/`pointer_` zero fills, pointer to an element) | 16 | 16 | ALLOC 16, ZERO 16, FORALL 32, OLD 0 |
| ... bounds and address | 9 | 9 | ALLOC 9, ZERO 5, FORALL 36, OLD 0 |
| ... sequencing | 6 | 6 | ALLOC 6, ZERO 6, FORALL 12, OLD 0 |
| ... other (rw, init, calls, copies, pairs) | 28 | 28 | ALLOC 28, ZERO 18, FORALL 78, OLD 0 |

No older case has a problem (so no finding to report first).

### (c) The `old[label]` kind: 26 cases, 67 lines, every case also has the ALLOC line, and every one of the 67 lines is also a FORALL line (the same Viper line)
The 26: e1e2f_wmat_first_invariant_keeps_a_cell, first_invariant_wrong_value_at_entry_fail, first_loop_nested_reads, first_loop_nested_vacuity, first_loop_nested_wrong_fail, first_loop_write_keeps_flags, invariant_cell_index_high_fail, invariant_element_index_high_fail, invariant_keeps_a_cell, invariant_not_preserved_fail, invariant_pointer_cell_written_fail, invariant_pointer_wrong_value_at_entry_fail, invariant_reads_through_a_pointer, invariant_row_index_high_fail, invariant_uninitialized_read_fail, invariant_wrong_value_at_entry_fail, loop_cell_index_high_fail, loop_entry_row_kept_fail (2 lines), loop_nested_body_vacuity, loop_nested_reads, loop_nested_vacuity, loop_nested_wrong_fail (these four, with first_loop_nested_reads/_vacuity/_wrong_fail and loop_cell_index_high_fail, are the eight cases with 6 lines each; loop_entry_row_kept_fail has 2; the other 17 have 1), loop_uninitialized_read_fail, loop_write_keeps_flags, loop_write_loses_values_fail, measure_reads_a_cell. All 26 have ALLOC 1 in the same file. Per case lines: build/m4.5e1e2e/lintmeas/il47-classify.txt and the table printed by the script. The shape (ii) cases without a loop or invariant (59 of 85) have no `old[label]` line but have ALLOC and FORALL.

## 2. The same three tables for e2e2's C-level files (lint of the j1 scripts, c23; c++20 identical)
Verifying probes (30 linted; lint-c23.txt, lint-cxx20.txt): 140 problems in 22 files. Failing probes (41 linted; lint-fail-c23.txt, lint-fail-cxx20.txt): 206 problems in 30 files.
(a) kinds: verifying: ALLOC 22, ZERO 1, FORALL 112, OLD 5; failing: ALLOC 30, ZERO 2, FORALL 164, OLD 10. Same four texts as the self-test, no other kind. (b) families: cube-only probes (i1c*, r1c*, t1, t2, t3: verifying and failing alike) and the depth-2 `x7d`: 0 problems (8 verifying files, 11 failing files clean); shape (ii) probes (`struct W`, `WF`, `WM`, `WA`, `WP` arrays): every one has ALLOC (52 of 52). ZERO only where there is an initializer (s04, s04w, s04x). (c) `old[label]`: verifying i1v_kept, i1vm_measure_cell, r1vk_kept_returned, r1vmw_measure_range_only, s12_loop_write; failing i1vmw_measure_unbounded, i1vw_wrong_value, i1vx_written_cell, i1vy_not_kept, i1vz_no_invariant_other_write, r12a_loop_oob_third_sym, r1vmw_measure_no_inv, r1vy_written_not_kept, r1vz_other_write_no_inv, s12b_loop_unwritten: 15 files, one line each, each with ALLOC 1 in the same file and each line also a FORALL line (5 of 5 and 10 of 10). Shape (ii) probes without a loop (37) have no `old[label]` line.
Self-test versus C level: same kinds, ALLOC once per file in both, `old[label]` once per invariant or loop in the single-loop cases (6 in the self-test's three-nested-loop cases).

## 3. The standing task: ready
build/m4.5e1e2e/lintmeas/lintmeas.sh <name> <vir-ref> <scripts-ref> composes refs/tmp/e1e2e-lm-<name> = j1's tree with src/vir and src/viper of <vir-ref> and scripts/ of <scripts-ref> (src/backend stays j1's = edg3 with the gate open), ships it to lane `edg` (status checked), builds, writes the self-test into the lane's build/e1e2e-lm-<name>/vir, copies it to lintmeas/<name>/vir, lints it with the composed ref's own lint (glob form), and prints classify.py's tables (count, kinds with NEW marked, families, the `old[label]` cases with their ALLOC and same-line FORALL counts, any non-wmat/cube case with problems). Tested once on il47 with j1's scripts (name t47): its 676 lines are identical to il47-vir.txt after path stripping and the tables equal section 1. It leaves lane `edg` on the composed build; I re-ship edg3 after each run unless told to stay. Send a snapshot name and the scripts ref and I run it.

## What did not run
No experiment that changes a lint rule (so the causal link between the unrecognised allocation and the kept-row refusal is read from the lint's code and the same-line fact, not tested); no `check.sh`; no Silicon run; the lint of il47's own `scripts/` (il47 has no scripts change; the j1 copy was used as asked); the c++20 self-test output (there is one self-test output, for both modes' source forms); a lint of the failing probes' `.vpr` under the check.sh path beyond the glob form.

## Lane `edg` at the end
Re-shipped refs/tmp/e1e2e-edg3d (= edg3): HEAD 8676519865, `git status --short` empty, built rc 0, `kOpenDepth3 {false}`. The throwaway composed ref refs/tmp/e1e2e-lm-t47 exists locally (not shipped now); lanes `work`, `il`, `audit`, `base` untouched.
