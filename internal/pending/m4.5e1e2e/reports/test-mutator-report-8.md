# test-mutator report 8 (instance 4): Task F WRITTEN, not run

No test was run on any lane or build (the coordinator's instruction: lane `work` is j2's). Nothing committed; no `expect:` line of an existing test touched. The snapshot is `refs/tmp/e1e2e-tm-f1` (base `refs/tmp/e1e2e-j2`, only scripts/ and tests/ differ). `run_tests.py --check-headers` on the Mac: 6,787 of 6,787 ok (headers, twins, native-ok policy). All 13 positives were compiled natively on the Mac with `clang -Wall -Wextra -Werror -U__CERASTES__` in C23 and C++20: clean (three program-only defects were found and fixed that way before any run, see below).

## The 34 files (cap 40), each expectation registered in its header before any run
Default element `struct W { int n; int m[2][2]; } v[2]`; ZERO-FILLED or uninitialized arrays; no initialized structure local of the element type beside an initialized array (A2's cost rule); one failing row per function, except where a line has two categories.

Positives (tests/memory/, all `native-ok`) | their failing twins (tests/memory/negative/), `category @ line` as registered:
- `matrix_depth3_member.c` (the draft, verbatim) | `_member_wrong.c`: out-of-bounds @ L17 (the draft's twin, verbatim).
- `_member_rw.c` (symbolic read/write, two elements apart, member apart) | `_rw_wrong.c`: postcondition @ L20, L29; `_index_high.c` (the three index steps, one function each): out-of-bounds @ L19, L27, L35; `_unwritten.c`: uninitialized @ L17.
- `_member_init.c` (initializer + zero fill) | `_init_wrong.c`: check @ L17 (a listed cell), check @ L24 (an unlisted cell).
- `_member_members.c` (matrix first / between cells / beside `a[3]`) | `_members_wrong.c`: postcondition @ L33, L44, L54.
- `_member_address.c` (`&v[i].m[j][l]`) | `_address_wrong.c`: postcondition @ L21; `_lifetime.c` (cell pointer and row pointer kept past the block): permission @ L21, lifetime @ L31.
- `_member_pointer.c` (`p = &v[i]`, `p->m[j][l]`, a callee under `owns(*p)`) | `_pointer_wrong.c`: postcondition @ L28, L37.
- `_member_row_pass.c` (`set(v[i].m[j])`, `owns_range(q, 2)`) | `_row_pass_wrong.c`: postcondition @ L26.
- `_member_matrix_pass.c` (`set(v[i].m, 2)` to `int a[][2]`) | `_matrix_pass_wrong.c`: postcondition @ L26.
- `_member_loop.c` (fill loop, a kept cell in an invariant, a cell in a measure) | `_loop_invariant_entry.c`: invariant-entry @ L20; `_loop_invariant_preserved.c`: invariant-preserved @ L20; `_loop_unwritten.c`: uninitialized @ L23; `_loop_index_high.c`: out-of-bounds @ L20.
- `_member_sequencing.c` | `_sequencing_unsequenced.c`: unsequenced @ L17.
- `_member_cells.c` (bool / enumeration / pointer members) | `_cells_wrong.c`: check @ L16, postcondition @ L27.
- `_member_pointer_cell.c` (question 392: an atom beside the array; a pick between a cell and another object) | `_unatomed.c`: null-dereference + permission @ L20, null-dereference + permission @ L27 (two errors at each line, as measured by A2), check @ L36.
- `_member_through_pointer.c` (`t = *p` read through a pointer; the cell-by-cell copy) | `_through_pointer_wrong.c`: postcondition @ L25. `_whole_values_reject.c` (a pin, twin = the positive above): `rejected cerastes-unsupported_type` @ L28, L37, L45, L53, L60, L67 (copy out, copy in, element to element, by-value argument, by-value result, initializer from an element).
- `negative/matrix_depth3_loop_reach_false_alarm.c` (twin `matrix_depth3_loop_reach.c`): check @ L27, a PIN OF A FALSE ALARM; its Pins line says it is record 0064 item 10's reach by field (the claim about another cube after `wmat2(c[i])` in a loop is true in C and the check fails, measured on j1; the day the rule is refined the file is flipped, not weakened).

Sources: the e2e2 probes' measured sources (s01 to s13, i1v*, t*, w1 to w6, w7r; edg-backend report 6's table) and A2's table (`pe_s/e_392_1.c`, `pa2/a_addr.c`, `pf_s/f_wmat_types_1.c`). Where a function's expectation comes from the record only (not measured on il47), the header says so: the cell-by-cell copy, the wrong twin of the through-pointer read, the loop-invariant entry/preserved lines on a shape (ii) loop (measured on e2e2 for the cube and shape (ii) with the same rows), the bool/enumeration members' first-enumerator zero fill.

## Program-only defects found and fixed before any run (native compile on the Mac)
(1) `_cells.c`: `i, j, l` used only inside `CERASTES_CHECK` (a no-op natively): unused-parameter; the returns now read the cell times zero. (2) `_init.c` and `_init_wrong.c`: `{6}` is `-Wmissing-field-initializers`; now `{6, {}}` (the unlisted cells are still C's zero fill). (3) `_matrix_pass*.c`: parameter `n` used only in contracts; the callee writes `a[n - 1][0]` (n == 2 by its contract).

## Not done / open
- NOT written (A2's table rows I left out for the cap and the cost rule): the six-leaf element and the array beside a matrix with `a[6]` (cost), copies `*p = t` / `*p = *q` (90 s to 283 s: long-tier candidates), the nested structure beside a matrix, the `pj_s` pick-in-loop and `pn` markers/rejections beyond the whole-values pin, the "forms not built" pins (`pg/g_*`), and the element index OUTSIDE the array in a loop invariant (TWO rows: out-of-bounds and permission: il-analyst report 3 question 2; not measured by me, so not registered).
- THE TWO-MATRIX-MEMBER LINT RULE (the coordinator's item 1) is NOT written. The lint still refuses an element with two matrix members ("more than one matrix member"); none of my 34 files has one, so no file of mine hits it. The real text exists host-side in the audit lane (`~/cerastes-e1e2/audit/build/audit-A2/pa/a_init.c.c23.vpr`: `{n, a[6], m[2][3]}`, `{m[2][3], n}`, `{n, m1[2][3], m2[2][3]}`) and the rule is one place in `aggregate_array_problem` (the `len(matrix_leaves) > 1` refusal) plus its twin `test_an_element_with_two_matrix_members_is_refused_until_there_is_text_of_it`. It is owed before check.sh lints a two-matrix self-test case.
- The still-open half of finding 5 (`alloc_struct_<n>_<tag>`, `copy_arr_<t>` compare normalized text) is unchanged (report 7).
- The lint over j2's regeneration and self-test output, and every run of these files: when the lane is mine (ship with `scripts/box_lane.sh snap <name> refs/tmp/e1e2e-j2 -- scripts tests`, run `run_tests.py` once on `tests/memory/matrix_depth3_member*.c tests/memory/negative/matrix_depth3_member*.c tests/memory/negative/matrix_depth3_loop_reach_false_alarm.c`, time each file).
- The generators `build/m4.5e1e2e/taskF/gen_f.py` and `gen_f2.py` wrote the files and are never run again (the files were then edited by hand for the three defects above).
