# test-mutator, report 1: the drafts of Parts S and A (nothing installed in `tests/`)

Outcome: Part S and Part A drafts are written with predictions in their headers. Both parts together pass `run_tests.py --check-headers` in a copy of the tree (12952 of 12952 ok) [R: `tools/overlay_check.sh S A`], and every new positive compiles with gcc and clang `-Wall -Wextra -Werror` [R]. Part S's new programs ran on the build of the merged tree (`a263fab538`); no Part A draft has run. `$S` is `build/m4.7/s6`; install with `$S/test-mutator/tools/install.sh S` or `A` (copies, deletes in the tree without staging, and for S moves the `twin:` lines).

## For the orchestrator

1. **23 existing pins change a `twin:` line, which the plan's Flips list does not name** [R]. The harness refuses a `twin:` that names a `rejected` test (`twin_problem`, `scripts/run_tests.py`). Among the 23 are the two files the plan says are unchanged, `fnptr_cell_static_other_type_wrong.c` and `..._unknown_cpp.cpp`. Only `twin:` lines change; no `expect:` line or outcome [I]. Targets (`tools/retarget.py`): the tagless pins to `static_local_ext_tagless_not_handed_out.c`, the hidden-block pin to `..._hidden_block_not_handed_out.c`, the `fnptr_cell_static_*` ones to two new positives `fnptr_cell_static_same_type{.c,_cpp.cpp}`. What I would do: accept it.
2. **`fnptr_cell_static_other_type.c` gets two errors (L21, L39), not one** [I, from `refuse_handed_out_static`: one report per local]: both `s` locals are handed out beside outputs of other types.
3. **Kinds of output (item 5 of my briefing), for Table S0.** An output on a parameter or an out-parameter's pointee is already refused today on a function without a body (`unsupported_annotation`, record 0052 item 2a: a permission may be promised only on the result) [R: two drafts, run today, then dropped]. A range or a string atom needs a `requires` partner, so it is never an output [I, records 0060 and 0075 item 3]. Covered by a test each: result, through a load (the flips `loaded_*`), member of a returned structure, `live`, `reads`, dispatcher, `fnptr_ext_<k>`.
4. **The pre-S behaviour is confirmed**: the q738 program and the six other new refusal programs all verify today [R], so the new rule is all that turns them red. The 13 flips are committed tests that verify today (not re-run by me).
5. **A:** `pred_reject_call_address_taken_argument.c` is deleted (its one form moves to `pred_arg_memory_variable.c`). `pred_reject_call_stand_alone_forms.c` loses `expression_argument`, `global_argument` and `g` (7 expect lines left). **The global one assumes Table A0 says a global read is accepted**; if not, I put it back.
6. **No pin written** for a `volatile` argument (`volatile` is refused at its declaration, `reject_volatile.c`) or for an `owning` link beyond 0073 item 11 (`own_tree_reject_holder_deep.c` pins it already).
7. A scan of the pinned `unsupported_expression` lines in predicate tests found no other pin that item 20 would flip [I: a text scan; the differential decides].

**Offer (not run):** before Part A's code lands I can run each Part A program in its hand-lowered form (the argument written as a local, as record item 20 says the emitted Viper is) on today's build, to check the predictions. About 70 runs (both modes) at four at a time. Say so if you want it.

Predictions I am least sure of: `pred_arg_member_freed` (`lifetime`), `pred_arg_pointer_leak` (line of the closing brace), `pred_arg_push_address` (an expression over `head` beside `&head`), `pred_arg_reject_forms` (the tag of the aggregate and marked-variable lines).

No line has been corrected after a first run (nothing that depends on new code has run). Mutation lane: waits for your word.

## Part S: files, predictions

| file (under `$S/test-mutator/S/`) | prediction | today's build | pins |
|---|---|---|---|
| `tests/memory/fnptr_cell_static_other_type.c` | rejected unsupported_declaration @ L21; rejected unsupported_declaration @ L39 | not run | item 19 : (question 738, the owner's 804): beside the handed-out locals `s` of `where` (a function pointer) and `s` ... |
| `tests/memory/fnptr_cell_static_other_type_cpp.cpp` | rejected unsupported_declaration @ L17 | not run | item 19 : (question 738, the owner's 804): beside the handed-out function pointer local `s` the declared-only ... |
| `tests/memory/fnptr_cell_static_same_type.c` | verified | verified | items 8 and 19: a `static` function pointer handed out beside a declared-only function with an output of exactly its ... |
| `tests/memory/fnptr_cell_static_same_type_cpp.cpp` | verified | verified | items 8 and 19: the same in C++ with an `extern "C"` declaration: an output of exactly the type of the handed-out ... |
| `tests/memory/negative/static_local_ext_counter_other_type_wrong.c` | error check @ L27 | check L27 | items 8 and 19: a wrong value of the `long` the declared-only function hands over is reported, so the accepted ... |
| `tests/memory/negative/static_local_ext_dispatcher_other_type.c` | rejected unsupported_declaration @ L15 | verified | item 19: a contract type with an implementer: the dispatcher and `fnptr_ext_<k>` have the output `int*` and carry ... |
| `tests/memory/negative/static_local_ext_fnptr_ext_other_type.c` | rejected unsupported_declaration @ L15 | verified | item 19: a call through a pointer of a contract type with no implementer: the method `fnptr_ext_<k>` for the type ... |
| `tests/memory/negative/static_local_ext_other_type_live.c` | rejected unsupported_declaration @ L15 | verified | item 19: a `live` output of another type refuses the handed-out local (a `live` result is an output like an `owns` one) |
| `tests/memory/negative/static_local_ext_other_type_member_result.c` | rejected unsupported_declaration @ L21 | verified | item 19: an output on a member of a returned structure, of another type than the handed-out local, refuses it |
| `tests/memory/negative/static_local_ext_other_type_no_part.c` | rejected unsupported_declaration @ L21 | verified | item 19: an output of a type the handed-out local holds no part of (`short` beside `int` and `long`) refuses the ... |
| `tests/memory/negative/static_local_ext_other_type_reads.c` | rejected unsupported_declaration @ L15 | verified | item 19: a `reads` output of another type refuses the handed-out local |
| `tests/memory/negative/static_local_ext_other_type_void.c` | rejected unsupported_declaration @ L18 | verified | item 19: question 738: the wrong program. The other file holds `C2* get(void) { void* p = where(); return p; }` with ... |
| `tests/memory/negative/static_local_ext_returned_atom_other_type_stale.c` | error check @ L27 | check L27 | item 8: `touch` carries the handed-out `n`'s atom, so the value of `n` is not known after its call |
| `tests/memory/negative/static_local_ext_same_type_leaf_value.c` | error check @ L31 | check L31 | items 8 and 19: the result of `get` may be `&where()->b`, so the value written through `q` is not known after the ... |
| `tests/memory/negative/static_local_ext_same_type_struct_value.c` | error check @ L31 | check L31 | items 8 and 19: the result of `get` may be `s`, so the value written through `q` is not known after the write ... |
| `tests/memory/static_local_ext_counter_other_type.c` | verified | verified | item 19 : refuses a HANDED-OUT local only: a counter that nobody hands out beside a declared-only function with an ... |
| `tests/memory/static_local_ext_enum_other_width.c` | rejected unsupported_declaration @ L20 | not run | item 19 : (question 738, the owner's 804): beside the handed-out `short` enumeration `c` the declared-only `get` ... |
| `tests/memory/static_local_ext_hidden_block_other_type.c` | rejected unsupported_declaration @ L15 | not run | item 19 : (question 738, the owner's 804): beside the handed-out `long*` local `last` the declared-only `get` ... |
| `tests/memory/static_local_ext_hidden_block_struct_output.c` | rejected unsupported_declaration @ L21 | not run | item 19 : (question 738, the owner's 804): beside the handed-out `int*` local `last` the declared-only `get` returns ... |
| `tests/memory/static_local_ext_loaded_other_type.c` | rejected unsupported_declaration @ L25 | not run | item 19 : (question 738, the owner's 804): beside the handed-out `struct obj` local `s` the declared-only `get` ... |
| `tests/memory/static_local_ext_loaded_other_type_handed_out.c` | rejected unsupported_declaration @ L17 | not run | item 19 : (question 738, the owner's 804): beside the handed-out `int` local `n` the declared-only `get` hands over ... |
| `tests/memory/static_local_ext_returned_atom_other_type.c` | verified | verified | item 19: an atom that a function without a body takes and gives back (`touch`'s `owns(*p)` of a `long`) is no ... |
| `tests/memory/static_local_ext_same_type_leaf.c` | verified | verified | item 19: an output of exactly the type of a scalar leaf of the handed-out structure, which the cover lists (no array ... |
| `tests/memory/static_local_ext_same_type_struct.c` | verified | verified | item 19: an output of exactly the type of the handed-out structure is listed by the cover (`Cover::Same`), so the ... |
| `tests/memory/static_local_ext_sign_other_width.c` | rejected unsupported_declaration @ L14 | not run | item 19 : (question 738, the owner's 804): beside the handed-out `int` local `n` the declared-only `get` returns an ... |
| `tests/memory/static_local_ext_tagless_one_tag.c` | rejected unsupported_declaration @ L22 | not run | item 19 : (question 738, the owner's 804): beside the handed-out local `s` of a structure without a tag the ... |
| `tests/memory/static_local_ext_tagless_other_count.c` | rejected unsupported_declaration @ L17 | not run | item 19 : (question 738, the owner's 804): beside the handed-out `A` local `s` the declared-only `get` returns a ... |
| `tests/memory/static_local_ext_tagless_other_name.c` | rejected unsupported_declaration @ L17 | not run | item 19 : (question 738, the owner's 804): beside the handed-out `A` local `s` the declared-only `get` returns a ... |
| `tests/memory/static_local_ext_tagless_other_width.c` | rejected unsupported_declaration @ L17 | not run | item 19 : (question 738, the owner's 804): beside the handed-out `A` local `s` the declared-only `get` returns a ... |
| `tests/memory/static_local_ext_tagless_two_tags.c` | rejected unsupported_declaration @ L24 | not run | item 19 : (question 738, the owner's 804): beside the handed-out `struct P` local `s` the declared-only `get` ... |

## Part A: files, predictions

| file (under `$S/test-mutator/A/`) | prediction | today's build | pins |
|---|---|---|---|
| `tests/memory/negative/pred_arg_arithmetic_division.c` | error division-by-zero @ L57 | not run | item 20: every rule of the declaration the argument is read by applies: a division by a possible zero is reported at ... |
| `tests/memory/negative/pred_arg_arithmetic_overflow.c` | error overflow @ L58 | not run | item 20: an overflow in the argument is reported at the argument (its own line, not the call's): `i - 1` at `INT_MIN` |
| `tests/memory/negative/pred_arg_arithmetic_precondition.c` | error precondition @ L64 | not run | item 20: an argument under an operator that gives the callee's `requires` a wrong value (`-i * 2000`) is the call's ... |
| `tests/memory/negative/pred_arg_arithmetic_value.c` | error check @ L63 | not run | item 20: the value the callee gets is that of the expression (`i - 1`), not of its operand |
| `tests/memory/negative/pred_arg_assigned_source_wrong.c` | error check @ L77 | not run | item 20: the value of `p->v` the callee got is the one before the statement |
| `tests/memory/negative/pred_arg_element_out_of_bounds.c` | error out-of-bounds @ L58 | not run | item 20: an index out of range in the argument is reported at the argument |
| `tests/memory/negative/pred_arg_element_uninitialized.c` | error uninitialized @ L59 | not run | item 20: an element that was never written, read as an argument, is reported at the argument |
| `tests/memory/negative/pred_arg_member_freed.c` | error lifetime @ L84 | not run | item 20: a read of a member of a freed block is reported at the argument |
| `tests/memory/negative/pred_arg_member_permission.c` | error permission @ L57 | not run | item 20: `c->x` of a folded `cell(c)` is a read without permission, reported at the argument |
| `tests/memory/negative/pred_arg_member_wrong.c` | error check @ L82 | not run | item 20: the value the callee got is the one `p->v` held at the call, not a later one |
| `tests/memory/negative/pred_arg_memory_variable_stale.c` | error check @ L66 | not run | item 20: the argument is the value the variable holds at the call (7, after the write through `pk`), not its initializer |
| `tests/memory/negative/pred_arg_memory_variable_uninitialized.c` | error uninitialized @ L64 | not run | item 20: an uninitialized variable read as an argument is reported at the argument |
| `tests/memory/negative/pred_arg_operators_arm.c` | error overflow @ L57 | not run | item 20: an arm of `?:` in an argument is read under its condition and no other: `k + 1` in the arm where `k` is ... |
| `tests/memory/negative/pred_arg_operators_conversion.c` | error conversion @ L57 | not run | item 20: an integer cast in the argument has its conversion check, at the argument: `(signed char)k` of a `k` up to 200 |
| `tests/memory/negative/pred_arg_operators_guard.c` | error null-dereference @ L99 | not run | item 20: the guard of `&&` stands in the read of the argument: without `p != NULL` the read of `p->v` is reported at ... |
| `tests/memory/negative/pred_arg_pointer_leak.c` | error leak @ L113 | not run | item 20: `nodes_dispose(*pp)` takes the list that `*pp` holds and no other: without it that list is lost |
| `tests/memory/negative/pred_arg_pointer_twice.c` | error permission @ L99 | not run | item 20: the value read is the instance's argument: the same element disposed twice is a call without the instance |
| `tests/memory/negative/pred_arg_positions_loop_wrong.c` | error check @ L81 | not run | item 20: in a loop body the argument is read anew in each iteration |
| `tests/memory/negative/pred_arg_positions_return_precondition.c` | error precondition @ L65 | not run | item 20: an argument in a returned call that breaks the callee's `requires` |
| `tests/memory/negative/pred_arg_push_address_after.c` | error check @ L69 | not run | item 20: an argument that reads `head` is read before the call: the value it would have after the call (6) is not ... |
| `tests/memory/negative/pred_arg_push_address_permission.c` | error permission @ L70 | not run | item 20: `head->value` of a folded list is a read without permission, reported at the argument |
| `tests/memory/negative/pred_arg_push_address_precondition.c` | error precondition @ L74 | not run | item 20: an argument under an operator beside item 17's local that breaks the callee's `requires` |
| `tests/memory/negative/pred_arg_reject_forms.c` | rejected unsupported_expression @ L90, L98, L106, L114, L122, L129, L136, L144, L154, L163 | not run | item 20: "Refused as before" (M8): an assignment, `++`, `--`, `+=`, a comma, a call, a getter application, an ... |
| `tests/memory/negative/pred_reject_call_stand_alone_forms.c` | rejected unsupported_expression @ L71, L79, L89, L97, L105, L112, L121 | not run | 0069 item 4 (home M8; audit A should-fix 2, `instance_call_stands_alone`: `+=`, a store target, a comma, `?:` [both ... |
| `tests/memory/pred_arg_arithmetic.c` | verified | not run | item 20: a constant under an operator (`-1` is an operation in C) and arithmetic over variables as arguments of a ... |
| `tests/memory/pred_arg_assigned_source.c` | verified | not run | item 20: `x = f(c, x, x->v)`: the argument reads through the variable the result is assigned to, before the call |
| `tests/memory/pred_arg_element.c` | verified | not run | item 20: `a[i]` (with an index under an operator) and `*p` as arguments beside an instance |
| `tests/memory/pred_arg_member.c` | verified | not run | item 20: `s.m`, `s.m.n`, `p->m` and `(*p).m` as arguments beside an instance |
| `tests/memory/pred_arg_memory_variable.c` | verified | not run | item 20: a read of a variable that lives in memory (a global, a local whose address is taken, a global pointer as ... |
| `tests/memory/pred_arg_operators.c` | verified | not run | item 20: comparisons, logical and conditional operators (with their guards) and integer casts as arguments beside an ... |
| `tests/memory/pred_arg_pointer.c` | verified | not run | item 20 : (question 806): a pointer read as the instance's argument: `a[i]`, `s.m`, `*p` and `n->next` |
| `tests/memory/pred_arg_positions.c` | verified | not run | item 20: in an initializer, an assignment, a returned value and a loop body the argument's local is declared before ... |
| `tests/memory/pred_arg_push_address.c` | verified | not run | items 17 and 20: `push(&head, E)` with `E` a pure read; `head == NULL ? 5 : 6` reads the cell the call writes, and ... |
