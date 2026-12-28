# Carriers of Commit 5's (F3) five lint limits (record 0082 item 11), mutator-carriers

Method: Viper of the test emitted by `S/frozen/f3` (sha256 of `cerastes` 155d7c1cffdc...), the fault planted by `S/mutator-carriers/plant_f3.py` (files `mutator-carriers/plant/<name>.vpr` with map), linted with
`W/scripts/lint_viper.py` (sha256 379160c6bc4e...), run on the pinned Silicon (`S/tools/verdict.py` through `memrun`; `*.verdict` beside each plant). Rows are C lines of the test. All texts c23; drafts also
lint clean in c++20 unplanted and give their one row in both modes through the driver.

Tests: N = `tests/memory/negative/`; D = landed in `tests/memory/negative/` after this table was written (one header line more than the drafts the plants ran on, so the rows are one line lower than the drafts').

| limit | the fault planted (plant name) | lint | the test and the row that turns red |
|---|---|---|---|
| 1 same wrong global in every place of a clause | requires clause over `g` read as over `h` (trigger, slot reads, ghost, framing antecedent, and the tie `ghost_h(0) == hv_e0` of the source's `h[0]`) (`l1a_other_global`) | clean | N `forall_global_contract_facts_wrong.c`: `division-by-zero @ L47` lost |
| 1 | ensures clause over `h` read as over `g` (`l1b_other_global_ensures`) | clean | the same file: `postcondition @ L63` lost |
| 1 | callee's clause over `h` as over `g`, in `needs_h` and at its call (`l1c_other_global_call`) | REFUSED (`needs_h` holds no `g` atom) | no limit in this form |
| 2 framing row over a global block dropped, scalar | the wf row of `past` dropped (`l2_past`) | REFUSED (lint 12acfe9ad4: no framing row for the ghost) | no limit; N `forall_global_contract_wrong.c`: `permission @ L69` stays a must-fail |
| 2 | the same for `no_atom`, the method's only row (`l2_no_atom`, `l2_struct_no_atom`) | REFUSED (ghost domain used by no `__wf`) | no limit in this form |
| 2 framing row dropped, leaf of a global array of structures | the requires' wf row, the ensures' row keeping the ghost in use (`l2_struct_past`) | REFUSED (lint 12acfe9ad4: no framing row for the ghost) | no limit; `forall_global_contract_struct_past_wrong.c`: `permission @ L22` stays a must-fail |
| 3 return row without the array's own test | both chains (current and `old`) of every call and return row become the dummy 0 (`l3_wrong_dummy`) | clean | N `forall_global_contract_wrong.c` (`write_two`): `postcondition @ L61` lost; `internal @ L57` in its place (Viper's own `ensures` check) |
| 3 call row | the call row's chain -> 0 (`l3_call_dummy`) | clean | **D `forall_global_contract_chain_wrong.c`**: `precondition @ L31` (draft L30) lost; `internal` in its place (Silicon's own precondition). No older test loses it: every call row there has a clause false of the dummy |
| 3 function-pointer conversion row | the conversion's chain -> 0 (`l3_conv_dummy`) | clean | **D `forall_global_contract_conv_wrong.c`**: `function-type:precondition @ L31` (draft L30) lost; `internal` in its place. No older test loses it |
| 3 the bare read instead of the chain | `l3_wrong_bare`, `l3_call_bare`, `l3_conv_bare` | clean | no row changes: the value is the same where the array is held (where it is not held the read itself fails, fail closed). No verdict depends on it (not run on an unheld caller) |
| 4 wider disjunct over a global block, framing row of a FORMAL's quantifier: bounds dropped (block test alone) | `l4_block_only` (the wf row only) | clean | **D `forall_global_contract_formal_wrong.c`**: `permission @ L19` (draft L18) lost (file verifies). No older test loses it |
| 4 | bound widened to `< 5` (`l4_wider_bound`) | REFUSED (a test against a global block is the whole array) | no limit in this form |
| 4 | the whole disjunct `true` (`l4_true`) | REFUSED | no limit in this form |
| 4 | block test dropped, bounds alone (`l4_bounds_only`) | clean | loses no row in the draft (`offset_of(p)` is 0 there, so it equals the right row); not a wider test over a global block |
| 5 binder-free leaf read `v[r].x`, place tests dropped to the dummy | every line of `falling`'s reads (`l5_free_dummy`) | clean | N `forall_global_contract_struct_wrong.c` (`falling`): `postcondition @ L77` lost |
| 5 | place tests dropped to the bare read (`l5_free_bare`) | REFUSED (receiver not admitted) | no limit in this form |

## What stands behind limit 3
Each call, return and conversion row has a check of Silicon's own behind it (the Viper method call's precondition, the method's `ensures`), over the callee's or method's own clause, which the lint does read.
So a fault in the row alone does not verify a wrong program; it turns the source category into `internal`, which the tests above see.

## Re-linted (mutator-final, 18:45Z)
Every plant of `mutator-carriers/plant/` and every unplanted text of `mutator-carriers/vpr/` with `X/scripts/lint_viper.py` blob 12acfe9ad4: the unplanted ones clean; `l1c`, `l2_no_atom`, `l2_past`, `l2_struct_no_atom`, `l2_struct_past`, `l4_true`, `l4_wider_bound`, `l5_free_bare` refused; all others clean, as the table says. The framing-row limit stays only where another row names the same ghost (lint-owner3's L10; carriers in `S/carriers-f2.md`).

## Not run
The self-test's `fqg_two_globals*` (limit 1) were not planted; the two C rows carry it.
