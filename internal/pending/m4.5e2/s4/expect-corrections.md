# M4.5e2 session 4: expectation corrections of NEW tests and self-test cases (question 160: once each, after a first run)

No `expect:` line of an existing test was changed. The three D3 pins `old_loop_invariant_reject_{cell,elem,scalar}.c`
and three older pins (`range_reject_range_in_invariant.c`, `global_array_reject_initializer_address.c`,
`reject_owning_field_count.c`) changed their `Pins:` comments only.

## Tests (`expect:` lines)
- `doc/modules/ROOT/examples/tutorial/arrays_walk_offbyone.c`: `@ L19` -> `@ L22` (a miscounted line; test-mutator report 4).
- `tests/memory/negative/old_loop_forall_reject_local_copy.c`: `@ L19` -> `@ L10` (the VIR check reports at the read in
  the pure function, not at the invariant; report 7).
- `tests/memory/negative/old_loop_forall_reject_assigned_param.c`: the code `a = a;` was refused by the front end
  (self-assignment) and became `int *b = a; a = b;` before its second run; `@ L10` (report 7).
- `tests/memory/negative/ptr_spec_mut_range_offset_bound_empty_wrong.c`: `@ L20` -> `@ L19` (report 8).
- `tests/memory/negative/ptr_spec_mut_apply_arm_room_wrong.c`: `@ L20` -> `@ L18` after a line shift (report 8).
- `tests/memory/negative/ptr_spec_mut_apply_arm_guard_wrong.c`: passed at `@ L18`, then both checks put on one line so
  the mutation check reaches the rows: `@ L17` (report 8).
- `tests/memory/negative/ptr_spec_mut_argument_read_holder_wrong.c`: passed, killed no mutant, rewritten twice;
  `precondition` -> `permission` once (report 8).

## VIR self-test cases (expectations of new cases)
- X2 (`selftest_cases44.inc`): the two array-leaf failing cases became `fail_only(..., 2U, 1U, msg)` (two rows, the
  second fails; il-analyst report 4).
- D3 (`selftest_cases45.inc`): `e2d3_inc_all_off_by_one` names the quantifier's line; `e2d3_unchanged_past_range`,
  `e2d3_old_only_past_range`, `e2d3_old_entry_flag` name the single failing check among their rows; two cases gained
  `n < 1000` against an unrelated overflow (il-analyst report 5). After audit A4's fix: `unchanged_below_i_fail`
  1,0 -> 2,1; the entry-row cases use the quantifier's location and count 4; atom ordinals (report 7).
- An existing case's expected substring changed with a deliberate message change: `fql_rej_old_in_invariant`
  (`selftest_cases32.inc`): "`old` outside an `ensures`" -> "`cerastes_old` in a loop invariant reads the entry value
  through" (il-analyst report 6; the accepted shape over a local array now has the M8 text). F1 changed eight
  expected substrings of `selftest_cases43.inc` with its message (il-analyst report 1).
