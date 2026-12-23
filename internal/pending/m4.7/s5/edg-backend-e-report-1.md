# edg-backend-e, report 1: Part N1's reader stands (16:35Z, 2026-12-23)

## Outcome
- The encoder reads `P(*n)` in contracts, getters over `*n`, and the arguments `n` and `&v->m` (`$S/n1-wt/src/backend/encode.cpp`, uncommitted, formatted, builds). Notes added to `internal/encoding.md` and `internal/il-inventory.md` in `n1-wt`. [R]
- The `byref.c` port verifies with real Silicon: `pred_place_byref.c --std=c23`, 11 functions, 7 s, exit 0 (my one run). No other Silicon run by me. [R]
- No change against `$S/k1`: Viper and maps of `pred_*`, `own_list_*`, `memory/verifast` 2284 files, 0 differ; all rejections 5623 runs, 0 line/tag differences, 0 text differences. [R]
- Positives (`$S/part-n-tests`, both modes, no-Silicon hook): all reach Viper except the three under "Wrong predictions". Negatives: 63 files, 9 mode results differ (same causes); every `reject_*` pin's expected lines are reported. [R]

## Decision needed (one; nothing else waits on it)
**Is `owns(*n)` in a list with NO instance allowed when the other list holds `P(*n)`?** I refuse it (as `check.cpp` does): record 0076 item 13 ("an `owns(*n)` in a list without the place instance is an atom beside an instance as any other", 0069 item 4 being contract-wide), advisor report 2 (f) "stays refused". Fail-closed.
- **Cost of the refusal:** neither of the natural shapes can be written: create (`requires(owns(*n)) ensures(owns(*n) && P(*n))`) and destroy (`requires(owns(*n) && P(*n)) ensures(owns(*n) && *n == NULL)`). Item 13's form works only when both lists hold the instance.
- **Widening:** also accept it in a list that holds no instance at all (refused beside any other instance, as your settlement words it). Sound [I]: the two lists are two states, and that list has one liveness line. About 5 lines in `atom_beside_instance` (encoder) and as many in `instance_rules`, a record sentence, and a look by il-analyst-e at the call/return rows of such a list. I had this form first: `ensures_only.c` and `requires_only.c` passed the encoder under it; `check.cpp` refused them.
- **Recommendation:** widen. Six pre-registered files assume it.

## Wrong predictions (not edited)
| File(s) | Predicted | Got | Why |
|---|---|---|---|
| `pred_place_ensures_only.c`, `pred_place_requires_only.c` | verified | `unsupported_annotation` L49 / L48 | the rule above |
| `negative/ensures_only_no_store.c`, `negative/requires_only_no_dispose.c` | `permission` L52 / `leak` L52 | `unsupported_annotation` L49 / L48 | the rule above (twins of the two) |
| `negative/reject_call_argument.c` | three `unsupported_expression` | those three, plus `unsupported_annotation` L49 | `through_load`'s `ensures(cerastes_owns(*n))` |
| `negative/reject_predicate_loop.c` | `unsupported_statement` L37 | that, plus `unsupported_annotation` L31 | `walk`'s `ensures(cerastes_owns(*n) && *n == NULL)` |
| `pred_place_passed_on.c` (c++20), `negative/passed_on_after_dispose.c` (c++20) | verified / `permission` L60 | `unsupported_expression` at `nodes(*&*n)` | the C++ front end keeps `indirect(address_of(indirect(n)))`; only C folds it to the node of `*n` [R, `--il_display`]. Left refused: item 13 reads the node. C23 is as predicted. |

## Table (form, function, accepts, refuses)
All refusals are `unsupported_annotation` unless said. Line references are by function name.
| Form | Function | Accepts | Refuses (text names) |
|---|---|---|---|
| the place | `place_param` | `eok_indirect` over `enk_param_ref` itself under `peel_place` | `n[0]`, `*(n+0)`, `n[1]`, `**pp`, `*g`, `*q` of a variable, `*r`, `cerastes_old(*n)`, `r`-reference `*r`, C++ `*&*n` |
| order | `encode_contract` walk + `owned_place_param` | unguarded top-level `owns(*n)` conjunct earlier in the same list (across its attributes) | guarded, later, `reads(*n)`, `owns(n[0])`, other parameter's: "without an unguarded `cerastes_owns(*n)` earlier in the same clause list: write ..." |
| instance | `predicate_use` | `P(*n)`, `*n` of exactly `P`'s parameter type (`predicate_takes`), ordinary function with a body, unmarked, not `restrict` | lemma / `pure` ("contract of a lemma or a `pure` function"), other pointee type incl. `const` ("does not point to exactly the type"), no body (existing text), under `!`/`?:` (existing) |
| one instance | `predicate_use`, `convert_list_sites` | one instance in the list | any second (plain, place, result's, node list): "a list with an instance over a place holds no other instance" |
| atom beside | `atom_beside_instance` | top-level `owns(*n)`, once, in the list whose instance is over `*n` | every other atom, the second copy, `owns(*n)` in the other list; contract-wide, existing text plus what may stand |
| getter | `application` | `g(*n)` with `P(*n)` earlier in the list; `cerastes_old_value(g(*n))` and `decreases(..g(*n))` when the `requires` holds it | before its instance, without it ("stands earlier in the same clause list"); old value / measure without it in `requires`; in `check` / loop clause (existing 0074 item 17 / 0070 texts). `*n` with no `owns(*n)` at all keeps the old text |
| old value | `old_value_form` | bare parameter or an accepted `*n` | unchanged |
| direct form | `direct_form` | (nothing new) | `cerastes_unfolding(P(*n), E)`: existing text ("not a pointer parameter (a loaded pointer ...)") |
| argument (`unsupported_expression`) | `instance_call_stands_alone`, `place_argument_ok` | unmarked pointer variable, address not taken; `&v->m`, `v` such a variable, `m` neither `owning` nor `ref_to_uninit`; cell exactly `P`'s type | `&(*n)->next`, `&w->inner.head`, constant / `NULL`, global, address-taken `v` or `n` ("read the pointer into a local first"); `&x` (item 17, its own text); other pointee type |
| fold / unfold / invariant | `fold_statement`, `loop_instance` | (nothing new) | `*n`: existing text plus "read the cell into a local first" |
| check | existing | - | instance: `call_in_annotation`; getter: existing 0074 item 17 text |
| predicate loop beside `owns(*n)`, list predicates over `*n`, `reference_to` | existing rules | - | `unsupported_statement` / 0071 item 4 text / `unsupported_type` |

## `contract_instances_of` and its callers (entries now carry `place`)
| Caller | With a place entry |
|---|---|
| `encode_contract`: getter `decreases`, getter `ensures` (two `empty()` tests) | counted; a `pure` function's place instance is refused at the instance |
| `getter_instance_params` | skipped (a place is no getter's pointer) |
| `requires_hold_instance` | matched only for an argument `application` accepted as a place; plain entries only for a `Formal` |
| the direct form's `held` | skipped |
| `measure_application_ok` | asks of the getter; counted, a getter cannot hold one |
| `negated_forall_context` | counted (stays refused) |
| new `place_instance_params` (callers' arguments) | only place entries, `requires` and `ensures` |

## Extra pins I probed (`$S/edg-backend-e/pins*`), for test-mutator
- `nodes(*q)` / `g(*q)` / `filter(q)` / `filter(&v->other)` with `struct other`: the **front end** refuses first (discretionary error 167, not a warning, in cerastes's configuration; `#pragma diag_suppress` is itself refused). With the pragma, cerastes's own checks fire too. A pin should expect `frontend-error`, not `unsupported_*`.
- `void **q` with `nodes(*q)`: `unsupported_type` (the parameter). `const struct node **`: error 167.
- `owns(n[0]) && nodes(*n)`, getter before its instance, `cerastes_old(*n)`, `*gpp`, `*r` of the result, `owns(*n) && nodes(*n) && owns(*n)`, plain instance beside `owns(*n)` in the other list, lemma: all `unsupported_annotation` as above.
- A conversion of a place-instance function to a pointer: the encoder says nothing (reaches Viper); the `function-type` `permission` report is Silicon's, not run by me.

## Left
- The decision above (and, if widened, both layers and the record).
- Not run by me: Silicon on the other place programs (il-analyst-e's), `scripts/check.sh`, the lint (lint owner), `viper_mutate.py`.
- For the audit: the order walk and `atom_beside_instance` together carry the "one liveness cell" hazard on the encoder's side; `check.cpp` repeats both.

## Commands
`flock $S/n1.lock nice -n 5 cmake --build $S/n1-wt/build/cmake -j 10 --target cerastes cerastes-fe cerastes-vir-selftest`; `$S/edg-backend-e/probe.sh <out> <files>` (the hook); `compare.py`; `regen_vpr.py --only ...`; `rejections.py -j 8` and `rejtexts.py`, both under `memrun`; one `memrun timeout 300 ... verify`. Binaries I ran are copies in `$S/edg-backend-e/bin/`. No process of mine is left. (A shell with a `sleep 20` loop and 5 java processes at 16:34Z are not mine.)
