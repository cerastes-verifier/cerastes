# test-mutator-2, report 3: Q3's drafts and Part Q's page examples stand (2026-12-24)

**Outcome.** `$S/test-mutator/Q3/`: 42 tests (7 positives, 35 must-fail and pins) and `DELETE.txt`; page examples `Q1/doc/.../memory/predicate_callback_idle.c` and `Q3/doc/.../memory/predicate_callback_getter{,_error}.c`. Nothing verified: every `expect:` line is a prediction. Nothing written in `$W`'s tree; no process of mine left (a Silicon run under `il-analyst-2/slow/` is not mine).

## Checked today [R: this session]
- Front end (frozen base): 90 file-and-mode runs (Q3 and Q1's doc). Three files are not accepted by `--cerastes_walk`: `_reject_call` (the front end itself says "specification function cannot be called from ordinary code", which is the predicted `spec_call_in_code`), `_reject_ghost` and `_reject_lemma` (the walker reads no ghost code; only `verify` does, so their syntax is **unchecked**).
- `native-ok` files with gcc and clang `-Werror`: clean.
- `check_doc_examples.py` in `$S/tm-d-wt`, with the page examples in and `pages_q1.py`, `q2`, `q3` applied: 0 problems (the tags match the pages).
- `run_tests.py --check-headers` there, all drafts laid over: 13617 of 13617 ok.

## Page examples
- `idle`: the `tag=source` block is 65 lines; the file is 87, since `positive_part` and `main` stand after the tag.
- `getter`: tags `getter`, `arm` (arm and press), `main`; the getter carries `ensures(r, r != NULL)`, which the page's text speaks of. `widget_disarm` and `widget_destroy` stand before `tag=arm`, so the error file is one edit (a helper `one_if_positive` and the press body).
- `getter_error`: `postcondition` at press's `return`, tag `press`. `@@CONSOLE@@` in `pages_q3.py` is yours, from the run.

## Flip
`Q3/DELETE.txt`: `N/fnptr_pred_reject_getter_reads_callback.c`.

## For you
1. **Not pinned: "everything over a node predicate that cerastes writes".** A program has no name for such a predicate, so no file can write the form.
2. **"A specification function's argument" is refused one step earlier**: the function that would take the callback is refused for its parameter (`pure_function`, as today's `fnptr_reject_pure_parameter`).
3. **Least sure predictions:** the tag of each refusal in a getter body (`unsupported_expression`; it could be `pure_function`) and in a contract position (`unsupported_annotation`); `_self_contract` (`function-type:precondition`: the named function's contract needs the instance, which the member's type cannot give, so item 24's "read once and right" case cannot be written as a verified program, as far as I see [I]); `_two.c`, which puts two instances of one predicate in a clause list (item 22) and reads a getter over each.

### Q3

| file (under Q3/tests/memory/) | mode | expectation | pins |
|---|---|---|---|
| fnptr_pred_getter_cb.c | both | verified; native-ok | a getter that returns the callback: a setter's `ensures`, `cerastes_old_value` across a call, a `requires`, `check`s, the result never null |
| fnptr_pred_getter_cb_compare.c | both | verified; native-ok | a `bool` getter `h->cb == f` and an `int` getter `h->cb != NULL ? 1 : 0` |
| fnptr_pred_getter_cb_compare_ct.c | both | verified; native-ok | a comparing getter names a function that only it converts, to a contract type |
| fnptr_pred_getter_cb_loop.c | both | verified; native-ok | a loop whose invariant keeps the callback over calls through it |
| fnptr_pred_getter_cb_nonnull.c | both | verified; native-ok | the getter's `ensures(r, r != NULL)` over a predicate with the clause: a caller that holds the folded instance knows the callback is there |
| fnptr_pred_getter_cb_nullable.c | both | verified; native-ok | a getter over a nullable predicate, `p == NULL ? NULL : p->cb`: null for no object and for a `calloc`ed one, the function after a set |
| fnptr_pred_getter_cb_two.c | both | verified; native-ok | one getter over two instances: `holder_cb(to) == holder_cb(from)` |
| negative/fnptr_pred_getter_cb_check.c | both | error check @ L92 | `holder_cb(h) == inc` where the member holds `dec` |
| negative/fnptr_pred_getter_cb_compare_ct_weak.c | both | error function-type:postcondition @ L34 | the function that only the getter names does not satisfy the type |
| negative/fnptr_pred_getter_cb_compare_other.c | both | error postcondition @ L51 | another function is stored than the one the comparing getter names |
| negative/fnptr_pred_getter_cb_loop_changes.c | both | error invariant-preserved @ L45 | an iteration sets another callback, so the invariant does not keep it |
| negative/fnptr_pred_getter_cb_nonnull_no_clause.c | both | error postcondition @ L26 | the predicate does not say that the member is not null, so the getter cannot |
| negative/fnptr_pred_getter_cb_nonnull_no_ensures.c | both | error check @ L62 | without the getter's `ensures` the caller does not know that the callback is there |
| negative/fnptr_pred_getter_cb_nullable_check.c | both | error check @ L46 | the getter's value for the null holder is null |
| negative/fnptr_pred_getter_cb_old.c | both | error postcondition @ L76 | the callback is set between the entry and the return, so it is not the one of before |
| negative/fnptr_pred_getter_cb_reject_bare_member.c | both | rejected cerastes-unsupported_expression @ L26 | in a getter the bare member as a condition |
| negative/fnptr_pred_getter_cb_reject_call.c | both | rejected cerastes-spec_call_in_code @ L33 | a call in code through the getter's value |
| negative/fnptr_pred_getter_cb_reject_call_contract.c | both | rejected cerastes-call_in_annotation @ L33 | a call in a contract through the getter's value |
| negative/fnptr_pred_getter_cb_reject_condition.c | both | rejected cerastes-unsupported_annotation @ L33 | a getter of a callback as a bare condition |
| negative/fnptr_pred_getter_cb_reject_condition_not.c | both | rejected cerastes-unsupported_annotation @ L33 | a getter of a callback under `!` |
| negative/fnptr_pred_getter_cb_reject_designator_result.c | both | rejected cerastes-unsupported_expression @ L31 | a designator as the getter's result |
| negative/fnptr_pred_getter_cb_reject_direct_form.c | both | rejected cerastes-unsupported_expression @ L31 | the direct form `cerastes_unfolding` over the callback in a contract |
| negative/fnptr_pred_getter_cb_reject_ensures_designator.c | both | rejected cerastes-unsupported_annotation @ L29 | `r == f` in the `ensures` of a getter of a callback |
| negative/fnptr_pred_getter_cb_reject_ghost.c | both | rejected cerastes-ghost @ L33 | a ghost variable of a callback's type |
| negative/fnptr_pred_getter_cb_reject_lemma.c | both | rejected cerastes-unsupported_annotation @ L31 | a getter of a callback in a lemma's contract |
| negative/fnptr_pred_getter_cb_reject_measure.c | both | rejected cerastes-unsupported_annotation @ L35 | a getter of a callback in a measure |
| negative/fnptr_pred_getter_cb_reject_nested_member.c | both | rejected cerastes-unsupported_expression @ L41 | a member of the nested instance's structure |
| negative/fnptr_pred_getter_cb_reject_not_member.c | both | rejected cerastes-unsupported_expression @ L26 | in a getter `!` over the member |
| negative/fnptr_pred_getter_cb_reject_other_getter.c | both | rejected cerastes-unsupported_expression @ L41 | the application of another getter of the type as a getter's value |
| negative/fnptr_pred_getter_cb_reject_other_type.c | both | rejected cerastes-unsupported_expression @ L28 | a getter of another function type than the member's, of the same signature |
| negative/fnptr_pred_getter_cb_reject_other_type_compare.c | both | rejected cerastes-unsupported_expression @ L36 | a getter's value compared with a value of another function type |
| negative/fnptr_pred_getter_cb_reject_pure_contract.c | both | rejected cerastes-unsupported_annotation @ L30 | a getter of a callback in a `pure` function's contract |
| negative/fnptr_pred_getter_cb_reject_redeclared_type.c | both | rejected cerastes-annotation_mismatch @ L35 | two declarations of one getter that give different function types |
| negative/fnptr_pred_getter_cb_reject_self_application.c | both | rejected cerastes-unsupported_expression @ L43 | a getter of a callback that applies itself |
| negative/fnptr_pred_getter_cb_reject_spec_argument.c | both | rejected cerastes-pure_function @ L38 | a getter of a callback as a specification function's argument: the function that would take it is refused for its parameter |
| negative/fnptr_pred_getter_cb_reject_two_members.c | both | rejected cerastes-unsupported_expression @ L26 | in a getter two members compared |
| negative/fnptr_pred_getter_cb_reject_value_clause.c | both | rejected cerastes-predicate @ L33 | a getter of a callback in a value clause of another predicate |
| negative/fnptr_pred_getter_cb_requires.c | both | error precondition @ L90 | a `requires` over the getter at a call whose holder has another callback |
| negative/fnptr_pred_getter_cb_self_contract.c | both | error function-type:precondition @ L25 | a getter compares with a function whose own contract applies that getter (pinned as it turns out) |
| negative/fnptr_pred_getter_cb_set_other.c | both | error postcondition @ L66 | the setter stores another function than the one its `ensures` names |
| negative/fnptr_pred_getter_cb_two_other.c | both | error postcondition @ L68 | the copy stores another function than the source's |
| negative/fnptr_pred_getter_cb_unfolded.c | both | error permission @ L73 | the getter where the instance is not held: it was unfolded |

Generators: `test-mutator/gen_q3.py` (it uses `gen_q.py`'s helpers).
