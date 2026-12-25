# test-mutator-2, report 2: drafts of Q1 and Q2 stand (2026-12-24)

**Outcome.** 45 files (Q1 8, Q2 37) and one header under `$S/test-mutator/Q1/` and `Q2/`, each with its `DELETE.txt`, corrected to the filed item 24 and the briefing's "Added after the advisor's read". Nothing was run by a verifier: every `expect:` line is a prediction. Nothing written in `$W`'s tree; no process left.

## Checked today [R: this session]
- Front end (frozen base, `test-mutator/fe.sh`): 86 file-and-mode runs, all accepted; the one output is the intended `incompatible_operands` warning of the signature pin.
- `native-ok` files built with gcc and clang, `-Wall -Wextra -Werror` (`test-mutator/native.sh`): clean.
- `run_tests.py --check-headers` in `$S/tm-d-wt` with both drafts laid over and the flips gone: 13572 of 13572 ok.
- Not run: any verification, the lint, the mutation lane.

## Flips
- `Q1/DELETE.txt`: `N/fnptr_pred_reject_clause_equal_null.c`.
- `Q2/DELETE.txt`: `N/fnptr_pred_reject_clause_equal_designator.c`, `..._clause_designator.c`.

## For you
1. **C, a clause naming a `static` function [R: front end and gcc].** A predicate is `inline`, so in C a non-`static` one that names a `static` function gets the warning "an entity with internal linkage cannot be referenced within an inline function with external linkage", and gcc `-Werror` refuses the file. The user writes `CERASTES_PREDICATE static`, and under clang `-Werror` also `[[maybe_unused]]` (only annotations use it). The natural program, a `static` callback and a predicate, meets this: a sentence for `memory.adoc`, I suggest. Positives here use external functions; the `static` case is `fnptr_pred_clause_fn_static_function.c`.
2. **No test or doc example has a `static` predicate today [R: grep].** Whether `cerastes verify` accepts one is unproven until the first run (that file and the `static_escaped` pair rest on it).
3. **One scenario built my own way.** "`f` with a `static` local, converted only in a clause, called through an unknown K pointer: a `check` of the local fails": `f` cannot take the pointer as a parameter, so `f` itself gets one from a declared-only `get_hook()` before it writes its local, calls it, and checks. The control `..._fn_static.c` differs in the clause (`!= NULL`).
4. **Unread bodies: one report per case.** The driver keeps one rejection per tag and line (`Encoder::reject_args` [R]), so the comma pin expects one line although two names are refused.
5. **Least sure predictions** (tags and lines of refusals that item 4 makes at a clause): `_reject_cast`, `_reject_signature`, `_reject_main` (`unsupported_expression` at the clause's line), `_reject_pure` (`spec_call_in_code`), against the shape pins `_star`, `_twice`, `_two_members`, `_or` (`predicate` at the predicate's line, as today's).
6. **Q3 not drafted** (on your word). Noted for it: the nullable form `cerastes_unfolding(P(p), p == NULL ? NULL : p->cb)` and the addendum's must-fails and pins.
7. A removal in my own checkout (`rm "$T/$f"` over stale copies) was refused by the built-in safety check and did not run. It was not needed (the new drafts keep every old name, so copying over is enough); I did not retry it.

### Q1

| file (under Q1/tests/memory/) | mode | expectation | pins |
|---|---|---|---|
| fnptr_pred_clause_null.c | both | verified; native-ok | a clause `h->cb == NULL` (the `idle` state) beside `!= NULL` (the `armed` state): `fold` of a `calloc`ed block, `unfold` gives the null, set, call, clear |
| fnptr_pred_clause_null_cpp.cpp | c++20 | verified; native-ok | `== nullptr` and `nullptr ==` as the null constant of the clause |
| fnptr_pred_clause_null_forms.c | both | verified; native-ok | the spellings `== 0`, `NULL ==`, `== (fn_t *)0`, `0 ==`, under a nullable predicate's guard, beside `!= NULL` over another member |
| negative/fnptr_pred_clause_null_call.c | both | error null-dereference @ L47 | what `unfold` of the `idle` predicate gives is null, so a call of the member is refused |
| negative/fnptr_pred_clause_null_cpp_check.cpp | c++20 | error check @ L27 | `unfold` of a `== nullptr` clause gives the null, so the contrary `check` fails |
| negative/fnptr_pred_clause_null_fold.c | both | error fold @ L67 | `fold` of the `idle` predicate with the callback still set |
| negative/fnptr_pred_clause_null_forms_fold.c | both | error fold @ L57 | the last of the four null members is set: each clause owes its own `fold` row |
| negative/fnptr_pred_clause_null_uninit.c | both | error fold @ L40; error uninitialized @ L40 | a `malloc`ed block's member was never written: the clause `== NULL` is not read from an unwritten cell |

### Q2

| file (under Q2/tests/memory/) | mode | expectation | pins |
|---|---|---|---|
| fnptr_pred_clause_fn.c | both | verified; native-ok | clauses `== f`: either side, `f` and `&f`, a function only declared, one defined after the predicate; after `unfold` each call needs no null test and the identity is known |
| fnptr_pred_clause_fn_ct.c | both | verified; native-ok | a member of a contract type and a clause naming a function that promises more: the call after `unfold` gives the type's `ensures` |
| fnptr_pred_clause_fn_header.c | both | verified; native-ok | the predicate and its clause `== f` stand in a header of the program |
| fnptr_pred_clause_fn_ne.c | both | verified; native-ok | a clause `!= f`: `fold` with another function and with null; the call after `unfold` has its own null test |
| fnptr_pred_clause_fn_nested.c | both | verified; native-ok | a predicate named only as a nested instance: its clause's conversion is read before the dispatchers are written |
| fnptr_pred_clause_fn_static.c | both | verified; native-ok | the control of `negative/fnptr_pred_clause_fn_static_escaped.c`: no clause names `tick`, so no function of another file can reach its `static` local |
| fnptr_pred_clause_fn_static_function.c | both | verified; native-ok | a clause that names a `static` function, in a `static` predicate |
| fnptr_pred_clause_fn_unread.c | both | verified; native-ok | a predicate that nothing applies compares its member with a function: the scan of unread bodies lets the designator pass |
| fnptr_pred_clause_fn_unread_getter.c | both | verified; native-ok | a comparing getter that nothing applies passes the scan |
| negative/fnptr_pred_clause_fn_ct_own_contract.c | both | error check @ L37 | the clause gives identity only: the named function's own stronger `ensures` is not learned at the call |
| negative/fnptr_pred_clause_fn_ct_strong_requires.c | both | error function-type:precondition @ L28 | a function named in the clause only, which needs more than the type's `requires` gives |
| negative/fnptr_pred_clause_fn_ct_weak_ensures.c | both | error function-type:postcondition @ L28 | a function named in the clause only, whose `ensures` is weaker than the type's: the conversion is at the clause |
| negative/fnptr_pred_clause_fn_fold_null.c | both | error fold @ L51 | `fold` with null in a member whose clause names a function |
| negative/fnptr_pred_clause_fn_fold_other.c | both | error fold @ L51 | `fold` with another function of the type in the member |
| negative/fnptr_pred_clause_fn_fold_unknown.c | both | error fold @ L77 | `fold` of `== f` over a value that this unit does not know |
| negative/fnptr_pred_clause_fn_header_check.c | both | error check @ L22 | the header's clause gives the identity, so the contrary `check` fails |
| negative/fnptr_pred_clause_fn_ne_fold.c | both | error fold @ L65 | `fold` of a `!= f` clause with `f` in the member |
| negative/fnptr_pred_clause_fn_ne_fold_unknown.c | both | error fold @ L49 | `fold` of `!= f` over a value that this unit does not know: it may be `f` |
| negative/fnptr_pred_clause_fn_ne_no_test.c | both | error null-dereference @ L36 | `!= f` does not say that the member is not null |
| negative/fnptr_pred_clause_fn_nested_weak.c | both | error function-type:postcondition @ L34 | the function that only the nested predicate's clause names does not satisfy the type |
| negative/fnptr_pred_clause_fn_recursion.c | both | rejected cerastes-function_pointer_recursion @ L32 | a recursion that closes through the named function: the only conversion on the cycle is the clause |
| negative/fnptr_pred_clause_fn_reject_cast.c | both | rejected cerastes-unsupported_expression @ L22 | a designator under a written cast is at no conversion site (item 4) |
| negative/fnptr_pred_clause_fn_reject_main.c | c23 | rejected cerastes-unsupported_expression @ L23 | a clause that names `main` (item 4, "Not built") |
| negative/fnptr_pred_clause_fn_reject_or.c | both | rejected cerastes-predicate @ L20 | `||` of two clauses |
| negative/fnptr_pred_clause_fn_reject_pure.c | both | rejected cerastes-spec_call_in_code @ L22 | a clause that names a `pure` function (item 4) |
| negative/fnptr_pred_clause_fn_reject_signature.c | c23 | rejected cerastes-unsupported_expression @ L24; frontend-warning incompatible_operands @ L24 | a function of another signature than the member's type (item 4) |
| negative/fnptr_pred_clause_fn_reject_star.c | both | rejected cerastes-predicate @ L20 | `(*h).cb == f` is another node than `h->cb == f` and is refused |
| negative/fnptr_pred_clause_fn_reject_twice.c | both | rejected cerastes-predicate @ L20 | two clauses over one member |
| negative/fnptr_pred_clause_fn_reject_two_members.c | both | rejected cerastes-predicate @ L21 | `==` of two members is no clause |
| negative/fnptr_pred_clause_fn_static_escaped.c | both | error check @ L28 | a function that a clause names is converted and so escaped (item 8 (a)): a call through a pointer that this unit does not know may reach it, and its `static` local is unknown after that call |
| negative/fnptr_pred_clause_fn_static_function_check.c | both | error check @ L31 | the identity of a `static` function after `unfold`: the contrary `check` fails |
| negative/fnptr_pred_clause_fn_unread_assign.c | both | rejected cerastes-call_in_annotation @ L22 | in an unread body the other operand is a store, not a read |
| negative/fnptr_pred_clause_fn_unread_call_beside.c | both | rejected cerastes-call_in_annotation @ L22 | in an unread body the exemption is by the node: a call of the same function beside the comparison is refused |
| negative/fnptr_pred_clause_fn_unread_cast.c | both | rejected cerastes-call_in_annotation @ L22 | in an unread body a designator under a cast is not the operand |
| negative/fnptr_pred_clause_fn_unread_comma.c | both | rejected cerastes-call_in_annotation @ L26 | in an unread body a designator that is not the operand itself (a comma) is refused; the call beside it stands on the same line, so one report |
| negative/fnptr_pred_clause_fn_unread_local.c | both | rejected cerastes-call_in_annotation @ L22 | in an unread body a function stored in a local first is refused |
| negative/fnptr_pred_clause_fn_unread_other_read.c | both | rejected cerastes-call_in_annotation @ L23 | in an unread body the other operand is a member of a local, not of a parameter |

Header: `Q2/tests/memory/headers/fnptr_pred_clause.h`. Generator: `test-mutator/gen_q.py` (regenerate with it after a change; it does not remove files).
