# tests-c-draft: DRAFTS of the tests of record 0065 items 8, 9 and 10 (Part C, next session). None is run.

Written by test-mutator instance 2 at 2026-12-03 from record 0065 items 8 to 10 (their "Amended before Part C's code" and "S52" paragraphs) and edg-backend report 5 (sections 3 and 6). A draft is a normal test file (headers, rows by `// <- here`), checked only by `build/m4.5e2/check_here.py` (rows equal the marker lines) and `scripts/run_tests.py --check-headers` and, for positives, compiled natively by `build/m4.5e2/native.sh`: NOTHING went through Silicon or `cerastes verify`.
Every `Pre-registered` line says the row was written BEFORE any run; the first run on the joined Part C build decides under question 160 (a count, line or neighbouring category the first run shows is corrected at once, with the advisor if it is not just that).
Rows: `V` = `expect: verified` + native-ok; `E cat` = `expect: error cat @ L<marker line>`; `R tag` = `expect: rejected tag @ L<marker line>` (the tag is the one the gate-open build printed in edg-backend's probes: `cerastes-unsupported_annotation` = ANN, `cerastes-unsupported_expression` = EXP).

| file | row(s) | twin | open question / UNSURE |
|---|---|---|---|
| `memory/ptr_spec_range_offset_get_set.c` | V | - |  |
| `memory/ptr_spec_range_offset_var.c` | V | - |  |
| `memory/ptr_spec_reads_range_offset.c` | V | - |  |
| `memory/ptr_spec_range_offset_zero.c` | V | - |  |
| `memory/ptr_spec_elem_atom_get_set.c` | V | - |  |
| `memory/ptr_spec_elem_atom_deref_add.c` | V | - |  |
| `memory/ptr_spec_elem_atom_struct.c` | V | - |  |
| `memory/ptr_spec_elem_atom_partner_spelled.c` | V | - |  |
| `memory/ptr_spec_forall_offset_args.c` | V | - |  |
| `memory/ptr_spec_forall_offset_check.c` | V | - |  |
| `memory/ptr_spec_apply_offset_check.c` | V | - |  |
| `memory/ptr_spec_apply_offset_nonread.c` | V | - |  |
| `memory/ptr_spec_forall_two_args_one_root.c` | V | - |  |
| `memory/negative/ptr_spec_range_offset_caller_short_wrong.c` | E permission @ L29 | tests/memory/ptr_spec_range_offset_get_set.c | one error or more at the call (the bound row may add one) |
| `memory/negative/ptr_spec_range_offset_read_below_wrong.c` | E permission @ L13 | tests/memory/ptr_spec_range_offset_get_set.c | one error: if the bound row also fails the first run shows an `out-of-bounds` at the same line; question 160 then adds that row |
| `memory/negative/ptr_spec_range_offset_value_wrong.c` | E postcondition @ L13 | tests/memory/ptr_spec_range_offset_get_set.c |  |
| `memory/negative/ptr_spec_range_offset_write_wrong.c` | E postcondition @ L14 | tests/memory/ptr_spec_range_offset_get_set.c |  |
| `memory/negative/ptr_spec_elem_atom_caller_wrong.c` | E permission @ L19 | tests/memory/ptr_spec_elem_atom_get_set.c | one or two errors at the call (a bound row may add `out-of-bounds`) |
| `memory/negative/ptr_spec_elem_atom_value_wrong.c` | E postcondition @ L13 | tests/memory/ptr_spec_elem_atom_get_set.c |  |
| `memory/negative/ptr_spec_elem_atom_other_element_wrong.c` | E permission @ L12 | tests/memory/ptr_spec_elem_atom_get_set.c | one error (bound row holds by `1 <= i` and `offset_of(p) >= 0`) |
| `memory/negative/ptr_spec_forall_offset_index_wrong.c` | E postcondition @ L18 | tests/memory/ptr_spec_forall_offset_args.c |  |
| `memory/negative/ptr_spec_forall_offset_caller_wrong.c` | E precondition @ L24 | tests/memory/ptr_spec_forall_offset_args.c |  |
| `memory/negative/ptr_spec_forall_two_args_wrong.c` | E postcondition @ L18 | tests/memory/ptr_spec_forall_two_args_one_root.c |  |
| `memory/negative/ptr_spec_forall_two_args_caller_wrong.c` | E precondition @ L24 | tests/memory/ptr_spec_forall_two_args_one_root.c |  |
| `memory/negative/ptr_spec_forall_offset_check_wrong.c` | E check @ L16 | tests/memory/ptr_spec_forall_offset_check.c |  |
| `memory/negative/ptr_spec_apply_offset_check_wrong.c` | E check @ L19 | tests/memory/ptr_spec_apply_offset_check.c |  |
| `memory/negative/ptr_spec_reject_range_pair_offsets.c` | R ANN @ L12, ANN @ L20, ANN @ L28 | tests/memory/ptr_spec_range_offset_get_set.c |  |
| `memory/negative/ptr_spec_reject_range_below.c` | R ANN @ L11, ANN @ L18, ANN @ L25 | tests/memory/ptr_spec_range_offset_var.c |  |
| `memory/negative/ptr_spec_reject_range_k_plus_p.c` | R ANN @ L9 | tests/memory/ptr_spec_range_offset_var.c | DEPENDS ON Q1: if the orchestrator says `k + p` is accepted, delete this file and add `k + p` to ptr_spec_range_offset_var.c |
| `memory/negative/ptr_spec_reject_range_row.c` | R EXP @ L10, EXP @ L17 | tests/memory/ptr_spec_range_offset_get_set.c |  |
| `memory/negative/ptr_spec_reject_range_offset_forms.c` | R ANN @ L19, EXP @ L26, ANN @ L33, ANN @ L40, ANN @ L47 | tests/memory/ptr_spec_range_offset_get_set.c |  |
| `memory/negative/ptr_spec_reject_range_global_base.c` | R EXP @ L12, EXP @ L18 | tests/memory/ptr_spec_range_offset_get_set.c |  |
| `memory/negative/ptr_spec_reject_range_pure_own_contract.c` | R ANN @ L10, ANN @ L16 | tests/memory/ptr_spec_range_offset_get_set.c | DEPENDS ON Q2 (confirmed by the record: item 1; a different answer from the orchestrator removes this file) |
| `memory/negative/ptr_spec_reject_elem_atom_live.c` | R ANN @ L11, ANN @ L18, ANN @ L25 | tests/memory/ptr_spec_elem_atom_get_set.c |  |
| `memory/negative/ptr_spec_reject_elem_atom_forms.c` | R ANN @ L20, ANN @ L27, ANN @ L34, ANN @ L42, ANN @ L49, ANN @ L57, ANN @ L64 | tests/memory/ptr_spec_elem_atom_get_set.c |  |
| `memory/negative/ptr_spec_reject_elem_atom_zero_vs_range.c` | R ANN @ L10 | tests/memory/ptr_spec_elem_atom_get_set.c | DEPENDS ON Q5: if the orchestrator says the pair must match, change this file to a `verified` positive (keep the body) and move it to tests/memory/ |
| `memory/negative/ptr_spec_reject_range_negative_offset.c` | R ANN @ L9 | tests/memory/ptr_spec_range_offset_var.c | DEPENDS ON Q7: if the encoder refuses a constant k < 0 at its C line the row is as written (the tag may be unsupported_annotation or unsupported_expression: the first run decides under question 160); if the lowering owns it, the row is a verification error at the call-free clause and this file changes |
| `memory/negative/ptr_spec_reject_forall_base_forms.c` | R EXP @ L21, EXP @ L28, EXP @ L35, EXP @ L43, EXP @ L49, ANN @ L58 | tests/memory/ptr_spec_forall_offset_args.c | `f_sub` (the `p - c` argument) DEPENDS ON Q3: if the orchestrator says `p - c` is accepted for quantifiers and applications, delete `f_sub` and move its form to the positives |
| `memory/negative/ptr_spec_reject_apply_base_forms.c` | R EXP @ L20, EXP @ L28, ANN @ L36, ANN @ L43 | tests/memory/ptr_spec_apply_offset_check.c | `f_sub` DEPENDS ON Q3 as in ptr_spec_reject_forall_base_forms.c |
| `memory/negative/ptr_spec_reject_forall_check_nested.c` | R EXP @ L19, EXP @ L26, ANN @ L33 | tests/memory/ptr_spec_forall_offset_check.c |  |
| `memory/negative/ptr_spec_reject_forall_global_const_offset.c` | R EXP @ L27, EXP @ L34 | tests/memory/ptr_spec_forall_offset_check.c | DEPENDS ON Q4: if the orchestrator says the constant form is accepted, the two functions become positives (a global array with a constant offset in a check) |
| `memory/negative/ptr_spec_reject_forall_addr_deref.cpp` | R ANN @ L14 | tests/memory/ptr_spec_forall_offset_args.c | DEPENDS ON Q6 (a mode difference accepted by record 0065 item 2) |

## Open questions (edg-backend report 5, section 6) and the drafts that depend on each
| Q | question | default built (fail closed) | drafts that change with the answer |
|---|---|---|---|
| Q1 | `owns_range(k + p, n)`, the integer first | refused | `ptr_spec_reject_range_k_plus_p.c` (delete it and add `k + p` to `ptr_spec_range_offset_var.c` if accepted) |
| Q2 | a range or element atom at an offset in a `pure` function's own contract | refused (M4.5f1) | `ptr_spec_reject_range_pure_own_contract.c` (the record, item 1, says refused: the answer would only remove it) |
| Q3 | `p - c` as the pointer argument of a quantifier or application | refused | `f_sub` in `ptr_spec_reject_forall_base_forms.c` and `ptr_spec_reject_apply_base_forms.c` |
| Q4 | a global array plus a CONSTANT (`g + 1`) in a check or invariant | refused (folded constant); `g + n` with a variable offset works | `ptr_spec_reject_forall_global_const_offset.c` |
| Q5 | `owns(p[0])` against `owns_range(p, 1)` as a partner pair (the `long` 1 of the element atom against a written `int` 1) | refused "another count or offset" | `ptr_spec_reject_elem_atom_zero_vs_range.c` |
| Q6 | C++'s `&*(p + 1)` as a quantifier argument (C23's folds to `p + 1` and builds) | refused in C++, built in C23 | `ptr_spec_reject_forall_addr_deref.cpp` (c++20 only) |
| Q7 | a constant negative offset (`&p[-1]`, `p + -1`) | built by the encoder, stopped by the final "no lowering yet" today | `ptr_spec_reject_range_negative_offset.c` (the row is a guess of where the refusal lands) |

## What the drafts are sensitive to (the mutations the plan's trap list names; each negative below fails only for its reason)
- `ptr_spec_reject_range_pair_offsets.c`: the partner rule (UNSOUND if missed: Silicon is no backstop). A mutant that compares only the counts verifies all three functions and the file loses its three rows.
- `ptr_spec_range_offset_caller_short_wrong.c`, `ptr_spec_range_offset_read_below_wrong.c`, `ptr_spec_range_offset_value_wrong.c`, `ptr_spec_range_offset_write_wrong.c`: the bounds `offset_of(p) + k` and `+ n` of the atom (an offset dropped from the call row, the read row or the framing interval).
- `ptr_spec_forall_offset_index_wrong.c` and the caller `{-1, 2, 3}` in `ptr_spec_forall_offset_args.c`: the offset joins the index (dropped, the first fails to fail and the second fails to verify).
- `ptr_spec_forall_two_args_caller_wrong.c`, `ptr_spec_forall_two_args_wrong.c` with `ptr_spec_forall_two_args_one_root.c`: the tie between two read classes over one root reads each argument's offset (S52 (e)'s two mutants).

## Not drafted (named for the next session)
- Item 7's other forms (a measure or `decreases` with `p ± i`: Part D5; the 16 `ptr_spec_*` files are item 7's tests).
- An element atom or a written range atom in a loop invariant (Part D; edg-backend probes e17, r14: the invariant's own texts).
- `old` of an element atom (`old(p[1])` in an `ensures`: e18 reaches the final refusal in the open tree): a structure element under `old` stays refused (item 7's amendment); a scalar element under `old` has no draft yet.
- The quantified row's failing path of Part X (the auditor's x18, x27): Part D changes its rows.
- Flips C (section 11's list) and the four staging pins that Part C lifts (`reject_contract_pointer_add.c`, `reject_range_at_offset.c`, `reject_range_at_element_address.c`, `ptr_arith_reject_pure_arg.c`): the orchestrator's decision (the advisor's word is pending). These drafts are NOT those pins' replacements: the staging pins stay until Flips C is applied.
- C++ spellings (`cerastes::owns_range(p + 1, n)`, `cerastes::owns(p[1])`): the probes c01 to c08 reached the same outcomes as C; the draft files use the C macros and run in both modes (CERASTES_REQUIRES works in c++20). One C++-only form is drafted (Q6).
