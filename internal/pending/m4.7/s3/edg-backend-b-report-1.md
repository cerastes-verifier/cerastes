# edg-backend-b report 1 (M4.7 s3, Part B): the reader stands

## Outcome
The contract-type reader is built in `.claude/worktrees/m4.7-edg` (nothing in `$W/src`). Silicon verifies a contract type over owned structs with a `cerastes_forall` in its contract. All 378 Viper files of the existing `fnptr_*` tests are byte-identical between `$W/build/cerastes` and the new binary. [R]

## Design (in `src/backend/encode.cpp` unless said)
- One `vir::FnType` (`contracted`) per `tk_routine` entry holding `requires`/`ensures`, named by the typedef whose declarator wrote the list (`collect_contract_types`, `wrote_contract`: every clause stands at or after the typedef's name; a copy's clauses stand before the copy's name). An entry with a list and no such typedef is refused, never read as plain. `plain_fn_type` skips contract entries.
- `encode_contract(r, f, of_type)`: `r` null for a type; read into `fnptr_ext_<k>`, then into `fnptr_call_<k>` before `fp != NULL`. The second reading takes the first's quantifier ids (`same_bound_ids`); without that, `check.cpp` refused any `cerastes_forall` in a K contract.
- K is made and its contract read at its first use; an unused one by the declared-only rule.
- `register_attributes.cpp`: `requires`/`ensures` have their own flag set with `RAF_TYPEDEF_FUNCTION_TYPE`. `annotation_il.h`: `contracts_in`, `type_contracts_of`. `annotation_checks.cpp`: `check_attribute` now runs on type contracts (nothing ran the side-effect, `old`-outside-`ensures` and unmapped-reference checks on them).

## The places that ask "has this function a body?" about a contract, and K's answer [R]
| Place | K's answer |
|---|---|
| `predicate_use` (instance in a clause) | refused first, with a text that names the function type |
| getter application (`refuse_getter`) | no routine: "no body" refusal |
| `cerastes_unfolding`, `cerastes_old_value` | `cx_.routine` null: refused |
| `function_measure_instance`, `measure_application_ok`, `list_loop_site_problem` | not reachable (no `decreases`, no loop) |
| `requires_hold_instance` | false |
| `finish_atoms` (`bodiless`) | bodiless: output atoms on the result only, result-equality rules |
| `apply_owning_closure` / `close_source` (`env.bodiless`) | bodiless: no list instance, no closure block without a `requires` partner |
| `convert_list_sites` | refused |
| `contract_names_no_read_only` | refused, with a text that names the function type |
| `apply_owning`, `check_marker_atoms`, `check_not_invalidating`, `check_lib_restrict` | skipped (no marker, `owning` or `restrict` on a type: refused by the signature) |
| `sizeof` of an array parameter's reference | reads K's parameter list |
| `check.cpp`/`lower.cpp` rules keyed on `body == nullptr` | apply to `fnptr_ext_<k>`; the dispatcher has a body and gets a body's rules (the clauses are compared node for node) |

## One finding outside my files (not changed)
`lower.cpp` `may_cover` returns true for the dispatcher (it has a body), so its output atom is covered by the implicit atom of a `static` local **nobody hands out**, and a caller through K cannot conclude `r != &s`. Sound (fail closed), but less than for a declared-only function. The test-mutator's `memory/fnptr_ct_static_compare.c` predicts `verified` and gets `check @ L17`. [R] Record item 8 says the dispatcher "keeps its cover as Part A has it", which was written before any type had output atoms. Fix if wanted (il-analyst's): in `may_cover`, treat `fn_dispatch` as a method without a body. It needs the auditor.

## Not built, sized [I]
- **`cerastes_string` in K's contract, and implementers that have one.** K's two methods would get the string parameters; `write_dispatcher` must pass the ghost string arguments (`StrArg`) to every branch and to `fnptr_ext_<k>`; `fn_designator` must accept an implementer whose `string_params` are exactly K's (today it refuses any); `check.cpp`'s dispatcher-shape check must pin the passed `str_args`; lint and self-test cases. About half a session. Audit: that the ghost length given to a branch is the caller's (a wrong pairing would let `cerastes_strlen` differ between the two).
- **A C++ `auto` function-pointer local** (refused today, plain types too). `fn_local_type` would read `v->type` where `declared_type` is the placeholder; the deduced chain keeps the typedef (P94 (d)), and the initializer is still compared by K, so a composite type can only refuse. About 20 lines and tests; flips the new pin `fnptr_reject_auto_cpp.cpp`. No audit beyond the usual.

## Left (report 2)
Silicon over the test-mutator's files (c23 batch running), c++20 for the `.cpp` ones, the state of the fences (built; table in report 2).
