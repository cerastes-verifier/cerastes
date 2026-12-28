# T-F for Parts F1b and A2 (mutator-f1b, session 3)

**Result: nothing outside the approved list. No question for the owner.** Base: today's source (4bec32d516).

**Evidence.** The raw texts of all 6,720 rejection runs of session 2's snapshot f2 (`build/m4.5e3/s2/f2/rej-out/`, the source of
4bec32d516; 169 distinct diagnostics that name a quantifier, a loop invariant, a `check`, `cerastes_old` or an element's member), every
rejection file of `tests/` and `doc/` that holds a quantifier in a loop invariant or a `check` and the word `struct` (two files), and the
self-test's case sources. The two flip rows were seen once on `S/frozen/base0` (below).

## Flips (all approved, question 1980)
| What | Where | Today's text (start) |
|---|---|---|
| F1b | `tests/memory/negative/forall_struct_reject_code.c` L22 (`check`), L30 (invariant) | "a member read in the function of a quantifier in a loop invariant or a `check` ... 0082 item 2" (`cerastes-unsupported_expression`) |
| F1b | self-test `fqm_rej_loop_invariant`, `fqm_rej_check` (`selftest_cases109.inc`, `at_site`) | "members and globals under a binder" |
(The two assertions of the lint's test are lint-owner's.) No other row of the corpus prints the F1b text.

## Stays: same tag and line, the text may be re-worded (A2)
- `old_loop_forall_reject_{cell,offset,pointer_element,scalar,trailing_index}.c`: "`cerastes_old` in the function of a quantifier in a loop
  invariant reads only the entry value of one element `a[k]` ... (... a member, a structure element ...)" (`encode.cpp` 28171). None
  reads a member; each stays refused.

## Stays untouched
- `old_loop_forall_reject_{assigned_param,cell_only,no_range_atom,offset_arg,local_copy}.c` ("reads the entry value through ..."): scalar arrays.
- Self-test: `e2d3_old_*` (eight cases, scalar `int *`), `fql_rej_old_in_invariant` (a local array of scalars), the other `fqm_rej_*`
  with "members and globals under a binder" (`second_index`, `load_in_chain`, `owning_member_structure`, `pure_own_requires`: all
  contracts), `e2c4b_rej_forall_struct_pointee` (contract, `p[i].a[0]`).
- `array_struct_reject_loop_pointer.c` L18 and `array_rows_reject_inv_range.c` L18: element reads with no quantifier (F1b edits the same
  encoder functions, so V-0 has to hold their text).
- `forall_reject_member_array_code.c` L23, L35: a member ARRAY as the argument (F2, session 4); F1b must not change them.
- The `check`-only and pointer-element rows (`forall_reject_check_*`, `forall_reject_invariant_*`): scalar arrays; record item 2 keeps a
  pointer leaf refused in a `check`.
- s15 (a992af8200) against 4bec32d516: no new row with a structure's member under a binder in a loop or a `check` (by grep of the added
  lines).

## Seen on `S/frozen/base0`
- `forall_struct_reject_code.c` in c23 and c++20: exit 2, L22 and L30, `cerastes-unsupported_expression`, the text above.
