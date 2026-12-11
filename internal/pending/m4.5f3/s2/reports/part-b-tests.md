# Part B's tests (test-mutator, M4.5f3 session 2), 2026-12-11

Files: positives `tests/memory/pred_seq_*.c`, twins and pins `tests/memory/negative/pred_seq_*.c` (both modes, `// mode: c23, c++20`; positives `native-ok`).
Status: W = written (native check clean in gcc/clang C23 and g++/clang++ C++20 with -Wall -Wextra -Wpedantic -Werror; `run_tests.py --check-headers` 8793 ok), L = listed, to be written after the orchestrator's go for the
rest (the three whole functions go first; nothing is run). Every file carries a `Pre-registered from record 0074 (Part B), before any run:` line. Predicate fixtures: the `nodes`/`stack`
of the ports (`nodes` plain, or with the value clause `cerastes_seq_len(node_values(n->next)) < INT_MAX`).
"U" = unsure expectation (a question-160 candidate: corrected only with the reason in the header).

## A. The three whole functions (W) and their twins

| File | Shows (record item) | Expectation |
|---|---|---|
| W pred_seq_stack_reverse.c | `stack_reverse` whole: seq getters, entry value in `ensures` and in a loop invariant, two instances of one nullable predicate (item 10), measure `cerastes_seq_len(node_values(n))` (item 9), no lemma | verified (U: reader takes the entry value in an invariant without `stack(s)` held; S60 (e) says yes) |
| W negative/pred_seq_stack_reverse_swapped.c | invariant's `_concat` operands swapped | error invariant-preserved @ L58 (the invariant line) |
| W negative/pred_seq_stack_reverse_not_reversed.c | `ensures` says the list is unchanged | error postcondition @ L71 (closing brace of the void function) |
| W pred_seq_nodes_get_sum.c | `nodes_get_sum` whole: value clause `len < INT_MAX` (fold row), recursive getter, `seq_sum` total with guard inside, entry value `==`, `seq_sum(getter)` in `ensures` (fact (i)), function measure `cerastes_seq_len(node_values(n))`, length in arithmetic (item 6 row, guarded) | verified (U: `(long long)len` cast gets its own row that the guard discharges) |
| W negative/pred_seq_nodes_get_sum_no_add.c | `result += n->value` left out | error postcondition @ L53 (`return result;`) |
| W negative/pred_seq_seq_sum_no_guard.c | `seq_sum`'s `ensures` without `INT_MAX < len ||` | error conversion @ L34 (the `ensures` line); U: category (conversion vs overflow), and whether two uses print as one |
| W pred_seq_stack_pop.c | `stack_pop` whole: `_drop`/`_at` of an entry value with rows proved from `requires 0 < len` | verified (U: the unfolded getter after `fold stack(s)` gives `drop(old,1)`) |
| W negative/pred_seq_stack_pop_drop_zero.c | `drop(old, 0)` where the pop is `drop(old, 1)` | error postcondition @ L55 (`return result;`) |
| W negative/pred_seq_stack_pop_at_one.c | `r == _at(old, 1)`: row `1 < len` not implied, and body returns old[0] | error out-of-bounds @ L47 (`ensures` line) and error postcondition @ L56 (one cause, two errors) |

Dropped after drafting: a `stack_pop_no_requires` twin (the null head gives three more errors in C: `head->value`, `head->next`, the free; S60's Viper twin had one).

## B. About 47 more (L unless marked)

**Getters, with and without recursion, value clauses**
1. pred_seq_getter_box.c: a getter without recursion over a non-recursive predicate (`cerastes_unfolding(box(b), cerastes_seq_of(int, b->x, b->y))`), `_at` and `==` checks in `main`; verified.
2. negative/pred_seq_getter_box_wrong.c: a `check` of the wrong element; error check @ the check.
3. pred_seq_getter_list.c: recursive `node_values` over `nodes`, nil/cons/main with `== cerastes_seq_of(...)` checks; verified.
4. negative/pred_seq_getter_list_cons_swapped.c: `cons`'s ensures with `_concat` operands swapped; error postcondition @ return.
5. pred_seq_getter_char.c: a getter of `cerastes_seq(unsigned char)` (item 4: the element range proved from cell facts, used by an `_at` check); verified.
6. negative/pred_seq_getter_char_narrowing.c: `_of(unsigned char, n->value)` with an `int` field: the `_of` element row; error conversion @ the getter's return (also the implied `ensures` row at the same line: U, one or two errors).
7. pred_seq_clause_len.c: value clause `cerastes_seq_len(node_values(n->next)) < INT_MAX`; cons under a bound; verified.
8. negative/pred_seq_clause_len_cons_no_bound.c: cons without the bound; error fold @ the `fold` (S60 `push_no_bound`).
9. negative/pred_seq_clause_len_boundary.c: cons `requires len <= INT_MAX` (one past); error fold @ the `fold`.
10. pred_seq_clause_equal.c: clause `node_values(n->next) == cerastes_seq_empty(int)` (a list of at most one node); verified.
11. negative/pred_seq_clause_equal_two_nodes.c: fold over a node whose tail is not empty; error fold @ the `fold`.
12. pred_seq_clause_unequal.c: clause `node_values(n->next) != cerastes_seq_of(int, 0)`; verified.
13. negative/pred_seq_clause_unequal_violated.c: fold onto a list that is `[0]`; error fold @ the `fold`.
14. pred_seq_neq.c: `!=` and `==` of getter and entry value in contracts (push makes the stack non-empty: `stack_values(s) != cerastes_seq_empty(int)`); verified. 15. negative/pred_seq_neq_wrong.c: `!=` claimed after a pop that empties it; error postcondition.

**Entry values (push, pop, peek)**
16. pred_seq_push.c: `stack_values(s) == cerastes_seq_concat(cerastes_seq_of(int, v), cerastes_old_value(stack_values(s)))` under `len < INT_MAX`; verified.
17. negative/pred_seq_push_swapped.c: operands swapped; error postcondition @ closing brace (S60 `push_swapped`).
18. negative/pred_seq_push_no_bound.c: no length bound; error fold @ `fold(nodes(n))` (S60 `push_no_bound`).
19. pred_seq_peek.c: `r == _at(old, 0)` and the list unchanged; verified.
20. negative/pred_seq_peek_drops.c: peek claims `== drop(old, 1)`; error postcondition @ return.
21. pred_seq_entry_ops.c: an identity function whose `ensures` uses the entry value under `_at`, `_take`, `_drop`, `_concat`, `_len`, as an argument of `seq_sum`, with rows proved from the `requires`; verified.
22. negative/pred_seq_entry_take_unguarded.c: `_take(old, 1)` with no length known; error out-of-bounds @ the `ensures` line (the claim itself is true: one error).
23. negative/pred_seq_entry_at_unguarded.c: `_at(old, 0)`; error out-of-bounds @ `ensures`.
24. negative/pred_seq_entry_drop_unguarded.c: `_drop(old, 1)`; error out-of-bounds @ `ensures`.
25. negative/pred_seq_entry_sum_wrong.c: `seq_sum(now) == seq_sum(old) + 1`; error postcondition @ closing brace.
26. pred_seq_popn.c: `stack_popn` analog, invariant `stack_values(s) == _drop(old, i)` (U: Silicon needs `drop(drop(s,i),1) == drop(s,i+1)`; a miss is a tool finding, home M8, not a test mistake). 27. negative/pred_seq_popn_off_by_one.c: invariant `_drop(old, i + 1)`; error invariant-entry @ invariant.

**Loops that consume a list; the length measure**
28. pred_seq_loop_dispose.c: free a list in a loop, invariant `nodes(n) && len(node_values(n)) <= len(old)`, measure `cerastes_seq_len(node_values(n))`; verified.
29. negative/pred_seq_loop_dispose_strict.c: invariant with `<`; error invariant-entry @ invariant.
30. pred_seq_loop_sum_dispose.c: sum and dispose, `acc + seq_sum(node_values(n)) == seq_sum(old)` (S60 spike: verified; U: the `long long` bound of `acc`); verified.
31. negative/pred_seq_loop_sum_dispose_acc.c: `acc` never updated; error invariant-preserved @ invariant.
32. pred_seq_measure_function.c: a recursive function (free by recursion) with measure `cerastes_seq_len(node_values(n))`; verified.
33. negative/pred_seq_measure_function_same.c: calls itself on the same list; error termination @ the call.
34. negative/pred_seq_measure_loop_no_descent.c: a loop that unfolds and refolds without advancing; error termination @ the loop's `decreases`.

**Item 10 (replaces F3's retired `pred_loop_pair_two_nulls.c`, which I `rm` once these exist)**
35. pred_seq_pair_two_nulls.c: the retired test's program (two empty lists, `nodes(a) && nodes(b)` in one invariant); verified (the pair row `a != b || a == null`, the counted row).
36. negative/pred_seq_pair_equal_not_null.c: `m = n`, `n` not null, both named; error permission @ the invariant (S60 (c) `equal_not_null`: the pair row).
37. negative/pred_seq_pair_one_instance.c: `n == m == NULL`, one `nodes(NULL)` held, two named; error permission @ the invariant (the counted row; S60 `one_instance`). Both rows have one C line; the text tells them apart, the harness does not.
38. negative/pred_seq_pair_check_in_loop.c: `CERASTES_CHECK(0)` first in the body; error check @ the check (the entry rows are not vacuous).
39. negative/pred_seq_pair_check_after_loop.c: `CERASTES_CHECK(0)` after the loop; error check @ the check.
40. negative/pred_seq_pair_call_two_nulls.c: PIN (strict row stays at a call, home M8): two null lists passed to a function whose contract holds both, sequence getters in its `ensures`; error permission @ the call.
41. negative/pred_seq_pair_three_instances.c: PIN: three nullable instances in one invariant keep the strict rows (home M8); error permission @ invariant (U: one or three errors, one per pair).

**Pins (rejections; tags and lines to be filled from the edg-backend's relay; each is the twin of a positive above)**
42. negative/pred_seq_reject_clause_at.c: `_at` in a value clause. 43. ..._clause_take.c. 44. ..._clause_drop.c (all M8).
45. negative/pred_seq_reject_clause_arith.c: `cerastes_seq_len(g) + 1 < INT_MAX` in a clause.
46. negative/pred_seq_reject_getter_seq_param.c: a getter with a sequence parameter.
47. negative/pred_seq_reject_getter_other_pred.c: a getter or a sequence over a predicate cerastes writes (record 0073; shape to be read from 0073 items 5, 10).
48. negative/pred_seq_reject_measure_other_instance.c: `cerastes_seq_len(node_values(m))` as a measure over an instance the invariant does not hold.
49. negative/pred_seq_reject_measure_arith.c: `cerastes_seq_len(g) + 1` as a measure component.
Each refusal the edg-backend adds gets one more pin when relayed (tag, message).

## C. Rows exercised, and what is redundant

| Row (Part B) | Twin |
|---|---|
| value-clause `fold` row (length, `==`, `!=`) | 8, 9, 11, 13 |
| `_at`/`_take`/`_drop` rows over entry values and getters (`out-of-bounds`) | 22 to 24, `stack_pop_at_one` |
| implied element-range `ensures` of a getter | 6 |
| `_of` element row in a getter | 6 |
| measure row `sq_len(pg_(inst))` at a loop and at a recursive call | 33, 34 |
| item 10 pair row, counted row, non-vacuity | 36, 37, 38, 39 |
| invariant entry and preserved with sequence conjuncts | 27, 29, 31, `stack_reverse_swapped` |
| fact (i) of `__wf` for a sequence application (S60 `wf_no_fact`) | no C twin: the lowering always emits it and no C program can omit it (redundant in C; the Viper twins `s60_a_wf_no_fact_*` and `s60_b_wf_no_fact_fail.vpr` exercise it) |
| implied `requires sq_in` at a getter's value applied to `seq_sum` | same: no C program can violate it (record 0074 item 4) |

## D. Status at report 2 (2026-12-11)

In `tests/` (W): the 9 files of §A; and item 10 (replacing F3's pin; `tests/memory/negative/pred_loop_pair_two_nulls.c` removed with `rm`):
`pred_seq_pair_two_nulls.c` (verified), negative `pred_seq_pair_equal_not_null.c` (permission @ L57), `pred_seq_pair_one_instance.c` (permission @ L57), `pred_seq_pair_check_in_loop.c` (check @ L63),
`pred_seq_pair_check_after_loop.c` (check @ L65), `pred_seq_pair_three_instances.c` (pin: permission @ L64). Native check clean for the positive; the negatives that name a local read only by annotations fail `-Wunused-variable` natively (they carry no `native-ok`).

In `build/m4.5f3/s2/test-mutator/drafts/memory/` (43 files, 14 positives and 29 negatives; headers computed by `gen_rest.py`, one-shot; `mv_drafts.sh` moves them into tests/ without overwriting):
positives `pred_seq_{getter_box,getter_list,getter_char,clause_len,clause_equal,clause_unequal,neq,push,peek,entry_ops,popn,loop_dispose,loop_sum_dispose,measure_function}.c`;
negatives `pred_seq_{getter_box_wrong,getter_list_cons_swapped,getter_char_narrowing,clause_len_cons_no_bound,clause_len_boundary,clause_equal_two_nodes,clause_unequal_violated,neq_wrong,push_swapped,push_no_bound,peek_drops,entry_take_unguarded,entry_at_unguarded,entry_drop_unguarded,entry_sum_wrong,popn_off_by_one,loop_dispose_strict,measure_loop_no_descent,loop_sum_dispose_acc,measure_function_same,pair_call_two_nulls}.c` and the pins `pred_seq_reject_{clause_at,clause_take,clause_drop,clause_arith,getter_seq_param,getter_node_predicate,measure_other_instance,measure_arith}.c`.
Naming differs from §B in places (the list's 14/15 `neq`, 26/27 `popn`, 28 to 34 as above). Total Part B files: 9 + 6 + 46 = 61 (see report 2 addendum for the final pin list).
Native check (gcc/clang C23, g++/clang++ C++20, -Wall -Wextra -Wpedantic -Werror) of every draft positive: clean.
