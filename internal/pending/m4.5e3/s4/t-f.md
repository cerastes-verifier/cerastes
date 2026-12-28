# T-F, session 4 (mutator-tests; base abeeeb3ef8, S/frozen/base)

## Method
- Corpus: raw texts of all 7,114 rejection runs (every run exit 2), `S/mutator-tests/rej-out/`, captured with `S/tools/rejtexts.py` on `S/frozen/base`; classifier `S/mutator-tests/tf.py`, output `tf.out`. A text search (global array in a contract, array member as argument, argument-shape texts, `*a`, quantified callee), then a search of every message naming a quantifier or an application beside an array member, a global or `const`.
- Self-test: by reading of the base's `selftest_cases*.inc` for the messages above, and il-analyst-V's run on its edited `check.cpp` (its state file, CHECKER F3 READY). No self-test was run by me.
- Doc examples and `tests/run_contracts` are not in `rejections.py`: not searched.

## Corpus: nothing outside the lists
| Row | Part | Where it stands |
|---|---|---|
| `global_array_reject_expressions.c` L52, L57 | F3 | F-2, goes |
| `forall_reject_member_array_code.c` L23, L35 | F2 | F-3, goes (file goes) |
| `struct_array_reject_annotations.c` L62, L75 | F2 | F-3, goes |
| `const_array_reject_pure_arg.c` L17 | F3 | text-only list (`const` stays) |
| `ptr_spec_reject_quantifier_bases.c` L102, L124 | F2 | text-only list |
| `ptr_spec_reject_apply_quantified_callee.c` (12 rows) | F3 | text-only list (`g + 1`) |

Seen and unaffected: `ptr_spec_reject_quantifier_bases.c` L43 (`g + 1` in a contract: arithmetic over a non-parameter, stays), `struct_array_reject_expressions.c` L24 (`&s.a`), `const_arr_reject_contract.c` L30 and `const_array_reject_quantifier.c` L17 (`const`, in a `check`), `forall_struct_reject_forms.c` L27.

## Self-test: ONE row outside the lists (il-analyst-V has reported it)
- `T-F OUTSIDE`: `fqm_lower_global_array_argument` (`selftest_cases109.inc`, a Raw lowering backstop: a global array of structures as the pointer argument in a contract, past the checker). F3 admits exactly that program, so `check_program` now accepts it. Not mine to edit; il-analyst-V's report 2 carries the proposal.
- Watch: `e2c4_rej_global_root` (`cases43` 5307, `g + 1` in a `requires`) still matches in il-analyst-V's run (1 problem in all).
- F2's self-test rows: not yet checkable against built code.
