# test-mutator, report 2: the drafts of Parts K/N, C and Commit 2b (S14 session 1)

**Outcome: the drafts stand under `build/s14/s1/test-mutator/{K,C,KEEPS}/tests/memory/`; nothing is in `$W/tests`. Every row of items 5 to 7 has a twin or a reason (table). No draft has run on a build with the feature.** Names below drop `own_walk_` and `.c`.

| Set | Positives | Must-fail | Checked now [R] |
|---|---|---|---|
| K (Commit 1) | 31 | 52: 34 feature twins, 17 `limit_*` pins, the pin `own_list_loop_walk_keeps.c` (header only: its twin is now `own_walk_last.c`) | headers parse (`hdr.py`), positives compile with gcc/g++/clang -Werror, all go through the base front end (`fe.sh`) |
| C (Commit 2) | 5 | 5 | the same; the base refuses all ten with today's dereference refusal |
| KEEPS (Commit 2b) | 0 | 26 `pred_keeps_reject_*` | headers parse; the files without the clause parse; **not run against a reader (none built)** |

Every positive of K and C is the `twin:` of an `error` test (checked by script).

## Items 5 to 7: row -> must-fail twin (positive that exercises it)
**Item 5, the step**
- before `break`: two_before_break (break). Before `return`: two_before_return (return, tree_search).
- return from an inner ordinary loop, in the landing: inner_loop_return_post (return_inner_loop). From an inner kept walk: inner_walk_return_two (return_in_inner_walk).
- nested blocks over `w_p`'s links: child_payload_unset, tree_two_down (tree_left_value, child_payload_set).
- rows of the fold of `P(w_p)`: held: two_per_iteration, in_walk_two_below, nested_twice_two, same_cursor_two; payload: payload_unset.
- fold on demand over `v` at a jump: break_payload_unset (category a guess).
- guard `v != w_p`: no_advance (`termination`); break, return (a jump before the advance).
- the back-edge step itself, `w_c := v`: **no program can skip them**; lint and mutation classes own them.

**Item 6, leak rows**
- K1 row at a function's end: the pin; return_cursor (the exemption; return_head, holder_count positives).
- K1 row at the innermost enclosing back edge: nested_not_carried (nested_alloc). Not at the function's end for a nested walk: nested_no_ensures (one error).
- tail or subtree hidden: append_early, tree_subtree_lost.
- back-edge `forperm` over `L`'s wand, the backstops (`:: false`, `PW_`): **no twin** (no program makes a wand at other arguments; backstops are never the only report): lint and `viper_mutate.py`. The kept-loop exception is held by in_walk_other_subtree (a false `leak` without it).
- K2's row: session 2.

**Item 7, the give-back**
- rows at the statement: freed_before_give_back, two_lists_freed (held/liveness), cycle_after, unset_after (fold on demand; `permission`, not `uninitialized`). Behind a later loop: cycle_then_loop (its closing brace). Behind an `if`: block_freed (the `if`'s line).
- before `return`: return_freed, later_return_cycle. Before `break`: break_freed (loop), switch_freed, do_once_freed. Before `continue`: continue_freed.
- place rule, positives (a wrong place is a false error): write_each, head_read_after (right after `L`), append, append_then_loop, block (outermost block), same_cursor (stops at `p = h;`), two_lists, break_later_loop (a jump in front of the place passes nothing).
- guard `perm(W) > none`: block (a path that did not walk). No twin: with the guard dropped a correct program fails, not a wrong one passes.
- the script lines `fold PW`, `apply`, `unfold`: `internal`, no program. K2's WHEN and liveness rows: session 2.

Item 8's limits: head_read_lent, handover_lent, limit_second_from_cursor.

The plan's list beyond items 5 to 7: wrong `ensures` = wrong_ensures (holder_count; `postcondition`); an outer loop that never advances around a walk = outer_spins (nested; `termination`); the other forms of the list are in the rows above.

## Part C (positive: twin)
cond_next: cond_null_cursor. cond_search: cond_order. for_step: for_step_null. for_append: for_append_null. cond_chain (the sorted insert, a chain that starts at the cursor): cond_chain_null. All four twins `null-dereference`. A chain from a holder stays refused: limit_holder_chain_cond (in the K set).

## "Not built" (plan §1)
New pins, today's outcome **run on the frozen base, exact**: limit_{filter, relink, handover, conditional_cursor, inner_advance (`termination` + `leak`), copy, mutual (2 `leak`), mutual_selflink, goto, cond_assign, found_pointer, cursor_after_enclosing, holder_chain_cond}.
Feature outcomes, not run: limit_{same_list (1410), second_from_cursor, unguarded_count, value_forgotten}.
Existing pins: `do ... while` = own_list_reject_loop_do_while_no_measure; a loop reading `s->head` = own_list_reject_loop_uses_site; dereference in a condition/step of a non-kept loop = own_list_reject_loop_cond_deref, _step_deref, own_via_reject_loop_cond_chain; holder chain in a plain loop's condition = own_via_limit_loop_cond_holder_chain.
No pin yet: K2's dereference and the clause over non-getters (the KEEPS set has the latter); question 574's three termination limits (not searched).

## Table T-P (for il-analyst-l-b)
`K/tests/memory/own_walk_last.c`, `own_walk_tree_search.c`, `own_walk_tree_left_value.c` (verify), `K/tests/memory/negative/own_walk_two_per_iteration.c` (`leak` at the held row).

## Expect lines that rest on a guess (question 160 after the first run)
handover_lent (`permission` or `lifetime`); head_read_lent (`lifetime`); cycle_after and cycle_then_loop (the store copies the lent head `n`: may be `lifetime`); break_payload_unset (`uninitialized`); child_payload_unset (`leak`); nested_no_ensures (the `return` line); limit_second_from_cursor (`permission`); for_step_null.
KEEPS: do_while and address_cursor may meet today's refusal first (the `do` line; the invariant line).

## Decision needed
`pred_keeps_reject_not_built.c` (form R1) is lifted by Part F, so committing it means an `expect:` change in session 2. Recommendation: do not commit it (the self-test holds R1's text), or approve its turn now. R1's variants are not drafted; nor the EDG-error forms (`KEEPS(a)`, the attribute on a non-loop), `owns`/instance in the clause, `cerastes_forall`, a marked cursor.

## Moving them
K: copy `K/tests/memory/**` over `tests/memory/**` as one set (the pin file is overwritten, header only). C with Commit 2, KEEPS with 2b (twins are existing tests). Run then: all of K once, both modes (about 170 runs; my 8 on the old computer).

## Counsel calls: none.
