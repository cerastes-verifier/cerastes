# test-mutator-d, M4.5e1f s1: report 3 (Part D's proof binary S/frozen/d2: items 1 and 2), 2026-12-27

No file of tests/, doc/ or the sources changed in this step. S/d2-wt/build/cerastes is `cmp`-equal to S/frozen/d2/cerastes.

## Item 1: the 14 changed and new tests of d2-wt, plus F7 (log test-mutator-d/d2-tests.log)
- `run_tests.py -v -j 3` through memrun, 02:38Z to 02:39Z: 42 passed, 0 failed (15 files x c23, c++20; 8 native-ok; 4
  canaries). Every test at its `expect:` lines; F7 keeps two `permission @ L16`; range_struct_later_error_hidden
  prints one error.

## Item 2: which text prints
Set: the 513 tests with an `error` line that use an owned range (`owns_range`, `owning`, `owns(..[`), doc examples and
tests/long included, emitted by both binaries with Silicon off (emit.py, regen_vpr.py's hook; first mode of each):
54 differ, by moved lines only (same multiset of lines; no `lm__` change). All 54 verified on both, c23, memrun, 3 at a
time (outputs test-mutator-d/pr/{a1,d2}/, compare cmp.py). 43 print the same; 11 differ. All 54 on d2: exit 1 at exactly
their `expect:` lines. Times (load up to 32, other sessions): sum a1 455 s, d2 447 s; max 36.4 / 33.5 s
(array_rows_param_depth3_pairing_matrices_wrong); none past 2 x a1 + 10 s.

Plain text only on a1, plain + suffix on d2 (one line each; six files):
- array_rows_param_depth3_calls_wrong:56, array_rows_param_depth3_distinct_bounds_wrong:88 ("`c[0..3)`" + " (every
  cell of every row of every matrix)"); existing tests, unchanged files
- array_rows_param_short:19 (`m[0..3)` + " (every cell of every row)"), matrix_depth3_matrix_pass_past:19
  (`c[i][0..3)` + " (every cell of every row)")
- range_struct_owning_short:25, range_struct_owns_call_past:36 (+ " (the member `x` of every element)")
a1 printed two lines at one place (plain, then suffix), d2 the suffix line only (four files):
- array_rows_forward_past:21, range_struct_forward_one_more:44, range_struct_offset_forward_past:26,
  ptr_spec_offset_struct_range_short_wrong:33 and :42
A later error hidden (one file):
- range_struct_later_error_hidden: a1 prints :26 plain permission and :27 division-by-zero; d2 prints :26 with the
  member suffix only.

### The lines
a1:
    array_rows_param_depth3_calls_wrong.c:56: error: permission: calls `wm`, which needs to own `c[0..3)`, without owning it
    array_rows_param_depth3_calls_wrong.c:62: error: permission: calls `third`, which needs to read `c[0..3)`, without the permission to read it
    array_rows_param_depth3_calls_wrong.c:68: error: precondition: the precondition of `wm` may not hold
    array_rows_param_depth3_calls_wrong.c:21: note: this is the requirement of `wm`
    array_rows_param_depth3_calls_wrong.c:75: error: permission: calls `rm`, which needs to read `c[0..n)`, without the permission to read it
    array_rows_param_depth3_calls_wrong.c:81: error: uninitialized: passes `c` to `rm`, whose parameter `a` needs every cell of every row of every matrix of `a[0..n)` to have a value; it may not have one here
    array_rows_param_depth3_calls_wrong.c:88: error: uninitialized: passes `c` to `rm`, whose parameter `a` needs every cell of every row of every matrix of `a[0..n)` to have a value; it may not have one here
    array_rows_param_depth3_calls_wrong.c:95: error: permission: calls `wm`, which needs to own `a[0..n)`, without owning it (every cell of every row of every matrix)
    array_rows_param_depth3_calls_wrong.c:103: error: postcondition: the postcondition of `bad_forward_value_lost` may not hold
    array_rows_param_depth3_calls_wrong.c:100: note: this is the postcondition
    array_rows_param_depth3_calls_wrong.c:111: error: postcondition: the postcondition of `bad_ext_value` may not hold
    array_rows_param_depth3_calls_wrong.c:107: note: this is the postcondition
    array_rows_param_depth3_calls_wrong.c:117: error: permission: calls `ext`, which needs to read `c[0..3)`, without the permission to read it
    array_rows_param_depth3_calls_wrong.c:125: error: postcondition: the postcondition of `bad_extw_lost` may not hold
    array_rows_param_depth3_calls_wrong.c:121: note: this is the postcondition
    array_rows_param_depth3_calls_wrong.c:135: error: check: this `check` may not hold
    array_rows_param_depth3_calls_wrong.c:145: error: postcondition: the postcondition of `bad_return_more` may not hold
    array_rows_param_depth3_calls_wrong.c:141: note: this is the postcondition
d2:
    array_rows_param_depth3_calls_wrong.c:56: error: permission: calls `wm`, which needs to own `c[0..3)`, without owning it (every cell of every row of every matrix)
    array_rows_param_depth3_calls_wrong.c:62: error: permission: calls `third`, which needs to read `c[0..3)`, without the permission to read it
    array_rows_param_depth3_calls_wrong.c:68: error: precondition: the precondition of `wm` may not hold
    array_rows_param_depth3_calls_wrong.c:21: note: this is the requirement of `wm`
    array_rows_param_depth3_calls_wrong.c:75: error: permission: calls `rm`, which needs to read `c[0..n)`, without the permission to read it
    array_rows_param_depth3_calls_wrong.c:81: error: uninitialized: passes `c` to `rm`, whose parameter `a` needs every cell of every row of every matrix of `a[0..n)` to have a value; it may not have one here
    array_rows_param_depth3_calls_wrong.c:88: error: uninitialized: passes `c` to `rm`, whose parameter `a` needs every cell of every row of every matrix of `a[0..n)` to have a value; it may not have one here
    array_rows_param_depth3_calls_wrong.c:95: error: permission: calls `wm`, which needs to own `a[0..n)`, without owning it (every cell of every row of every matrix)
    array_rows_param_depth3_calls_wrong.c:103: error: postcondition: the postcondition of `bad_forward_value_lost` may not hold
    array_rows_param_depth3_calls_wrong.c:100: note: this is the postcondition
    array_rows_param_depth3_calls_wrong.c:111: error: postcondition: the postcondition of `bad_ext_value` may not hold
    array_rows_param_depth3_calls_wrong.c:107: note: this is the postcondition
    array_rows_param_depth3_calls_wrong.c:117: error: permission: calls `ext`, which needs to read `c[0..3)`, without the permission to read it
    array_rows_param_depth3_calls_wrong.c:125: error: postcondition: the postcondition of `bad_extw_lost` may not hold
    array_rows_param_depth3_calls_wrong.c:121: note: this is the postcondition
    array_rows_param_depth3_calls_wrong.c:135: error: check: this `check` may not hold
    array_rows_param_depth3_calls_wrong.c:145: error: postcondition: the postcondition of `bad_return_more` may not hold
    array_rows_param_depth3_calls_wrong.c:141: note: this is the postcondition

a1:
    array_rows_param_depth3_distinct_bounds_wrong.c:36: error: check: this `check` may not hold
    array_rows_param_depth3_distinct_bounds_wrong.c:44: error: check: this `check` may not hold
    array_rows_param_depth3_distinct_bounds_wrong.c:52: error: check: this `check` may not hold
    array_rows_param_depth3_distinct_bounds_wrong.c:61: error: postcondition: the postcondition of `bad_get_swapped` may not hold
    array_rows_param_depth3_distinct_bounds_wrong.c:57: note: this is the postcondition
    array_rows_param_depth3_distinct_bounds_wrong.c:68: error: precondition: the precondition of `set` may not hold
    array_rows_param_depth3_distinct_bounds_wrong.c:16: note: this is the requirement of `set`
    array_rows_param_depth3_distinct_bounds_wrong.c:75: error: precondition: the precondition of `set` may not hold
    array_rows_param_depth3_distinct_bounds_wrong.c:16: note: this is the requirement of `set`
    array_rows_param_depth3_distinct_bounds_wrong.c:82: error: precondition: the precondition of `set` may not hold
    array_rows_param_depth3_distinct_bounds_wrong.c:16: note: this is the requirement of `set`
    array_rows_param_depth3_distinct_bounds_wrong.c:88: error: permission: calls `set`, which needs to own `c[0..3)`, without owning it
d2:
    array_rows_param_depth3_distinct_bounds_wrong.c:36: error: check: this `check` may not hold
    array_rows_param_depth3_distinct_bounds_wrong.c:44: error: check: this `check` may not hold
    array_rows_param_depth3_distinct_bounds_wrong.c:52: error: check: this `check` may not hold
    array_rows_param_depth3_distinct_bounds_wrong.c:61: error: postcondition: the postcondition of `bad_get_swapped` may not hold
    array_rows_param_depth3_distinct_bounds_wrong.c:57: note: this is the postcondition
    array_rows_param_depth3_distinct_bounds_wrong.c:68: error: precondition: the precondition of `set` may not hold
    array_rows_param_depth3_distinct_bounds_wrong.c:16: note: this is the requirement of `set`
    array_rows_param_depth3_distinct_bounds_wrong.c:75: error: precondition: the precondition of `set` may not hold
    array_rows_param_depth3_distinct_bounds_wrong.c:16: note: this is the requirement of `set`
    array_rows_param_depth3_distinct_bounds_wrong.c:82: error: precondition: the precondition of `set` may not hold
    array_rows_param_depth3_distinct_bounds_wrong.c:16: note: this is the requirement of `set`
    array_rows_param_depth3_distinct_bounds_wrong.c:88: error: permission: calls `set`, which needs to own `c[0..3)`, without owning it (every cell of every row of every matrix)

a1:
    array_rows_param_short.c:19: error: permission: calls `put`, which needs to own `m[0..3)`, without owning it
d2:
    array_rows_param_short.c:19: error: permission: calls `put`, which needs to own `m[0..3)`, without owning it (every cell of every row)

a1:
    matrix_depth3_matrix_pass_past.c:19: error: permission: calls `fill`, which needs to own `c[i][0..3)`, without owning it
d2:
    matrix_depth3_matrix_pass_past.c:19: error: permission: calls `fill`, which needs to own `c[i][0..3)`, without owning it (every cell of every row)

a1:
    range_struct_owning_short.c:25: error: permission: calls `zero_first`, which needs to own `v[0..4)`, without owning it
d2:
    range_struct_owning_short.c:25: error: permission: calls `zero_first`, which needs to own `v[0..4)`, without owning it (the member `x` of every element)

a1:
    range_struct_owns_call_past.c:36: error: permission: calls `set`, which needs to own `v[0..4)`, without owning it
d2:
    range_struct_owns_call_past.c:36: error: permission: calls `set`, which needs to own `v[0..4)`, without owning it (the member `x` of every element)

a1:
    array_rows_forward_past.c:21: error: permission: calls `g`, which needs to own `a[0..n + 1)`, without owning it
    array_rows_forward_past.c:21: error: permission: calls `g`, which needs to own `a[0..n + 1)`, without owning it (every cell of every row)
d2:
    array_rows_forward_past.c:21: error: permission: calls `g`, which needs to own `a[0..n + 1)`, without owning it (every cell of every row)

a1:
    range_struct_forward_one_more.c:44: error: permission: calls `touch`, which needs to own `p[0..n + 1)`, without owning it
    range_struct_forward_one_more.c:44: error: permission: calls `touch`, which needs to own `p[0..n + 1)`, without owning it (the member `x` of every element)
d2:
    range_struct_forward_one_more.c:44: error: permission: calls `touch`, which needs to own `p[0..n + 1)`, without owning it (the member `x` of every element)

a1:
    range_struct_offset_forward_past.c:26: error: permission: calls `touch`, which needs to own `(&p[k])[0..n - k + 1)`, without owning it
    range_struct_offset_forward_past.c:26: error: permission: calls `touch`, which needs to own `(&p[k])[0..n - k + 1)`, without owning it (the member `x` of every element)
d2:
    range_struct_offset_forward_past.c:26: error: permission: calls `touch`, which needs to own `(&p[k])[0..n - k + 1)`, without owning it (the member `x` of every element)

a1:
    ptr_spec_offset_struct_range_short_wrong.c:33: error: permission: calls `set_y`, which needs to own `q[n]`, without owning it
    ptr_spec_offset_struct_range_short_wrong.c:33: error: permission: calls `set_y`, which needs to own `q[n]`, without owning it (the member `x` of the element)
    ptr_spec_offset_struct_range_short_wrong.c:42: error: permission: calls `set_first_y`, which needs to own `q[1..4)`, without owning it
    ptr_spec_offset_struct_range_short_wrong.c:42: error: permission: calls `set_first_y`, which needs to own `q[1..4)`, without owning it (the member `x` of every element)
d2:
    ptr_spec_offset_struct_range_short_wrong.c:33: error: permission: calls `set_y`, which needs to own `q[n]`, without owning it (the member `x` of the element)
    ptr_spec_offset_struct_range_short_wrong.c:42: error: permission: calls `set_first_y`, which needs to own `q[1..4)`, without owning it (the member `x` of every element)

a1:
    range_struct_later_error_hidden.c:26: error: permission: calls `touch`, which needs to own `v[0..n)`, without owning it
    range_struct_later_error_hidden.c:27: error: division-by-zero: the divisor may be zero
d2:
    range_struct_later_error_hidden.c:26: error: permission: calls `touch`, which needs to own `v[0..n)`, without owning it (the member `x` of every element)

## Grep of doc/ and goldens for the plain text (nothing changed)
- Goldens: 136 *.golden under tests/ and doc/, none holds "without owning it". (tests/viper-smoke has three .vpr
  programs with the words; they are self-contained Viper smoke programs, not driver output.)
- doc/modules/ROOT/pages/memory.adoc 1204-1208 ("Ranges of structures"): NOW WRONG for d2. "An array one element too
  short is reported at the call ("calls `fill`, which needs to own `v[0..3)`, without owning it"), and so is a member
  that a called function kept, where the message names the member": the too-short array names the member too.
- doc/modules/ROOT/pages/error-messages.adoc 670-675 (a call that holds a range `(p, n)`): "needs to own `a[0..5)`,
  without owning it" and "... the range the pointer points to ..." for a null pointer: still right for ranges of cells;
  for ranges of structures, rows and matrices the printed line now ends in the suffix (a null pointer too, by 0081
  item 4; not run here).
- Cells, not affected: memory.adoc 1041 and 1135; tutorial/strings.adoc 146; tutorial/heap.adoc 79 (`owns_block`).
  The other hits are reads and writes, not calls with an owned range.
- Doc examples that differ in emitted text (array_of_structs_alias_error, aggregates_points_alias) print the same.
- No further test header names the shape row for a case whose failing row moved (grep of the 54).

## Item 3
Waits for S/d2/v-d.txt and v-d-negatives.txt. The 54 above are already run on d2 and a1 in c23 and can be reused if the
binaries are unchanged.
