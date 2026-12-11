# test-mutator report 3 (M4.5f3 session 2, Part B): the first run on the frozen build b1, 2026-12-11

**Outcome: STOP and tool findings.** The run is `python3 scripts/run_tests.py -j 5` over the 15 Part B files, F3's 4 programs
and the 21 `b1/selftest/seqb_*.vpr` cases: 61 passed, 22 failed [R: `build/m4.5f3/s2/test-mutator/run1.out`, 02:08:07 to
02:10:37 UTC, 2.5 min; `build/cerastes` sha 667d7aa9d59b before and after, `cerastes-fe` 8d9536c69f05; no other runner running;
b1 = live binary]. Of the 22: 4 are test mistakes of mine (corrected by hand, rerun, green), the rest are findings:
**(A) one lowering bug found twice (the loop's leak rows of item 10's counted pair), which also changes the outcome of F3's
`pred_loop_pair_back_edge.c` (a STOP by rule 2: nothing changed there)**; **(B) 9 self-test cases of the il-analyst whose
programs or expectations are wrong (their `*_fails` expectations were unverified, il-analyst report 2)**. Rerun budget used: the
first run plus 4 small reruns (4 files, 4 files, 1 file, 4 files, 1 file: all `run_tests.py`, one at a time).

## A. Tool finding (il-analyst; the same day): the leak rows at the loop's back edge ignore the counted pair
Item 10's pair row and counted held row are emitted (`assert (a != b) || (a == null)`, `assert perm(P_nodes(b)) >= ((a == b) ? (2 * write) : write)`),
but the leak rows that follow at the back edge still say `assert perm(P_nodes(a)) <= write` and `assert perm(P_nodes(b)) <= write` [R:
`build/vpr/tests/memory/pred_seq_pair_two_nulls.c.c23.vpr:192-193`; same in `b1/selftest/seqb_pair_two_instances.vpr` lines
~118-119 and `seqb_pair_two_nulls_verifies.vpr:126`]. With `a == b == NULL` two units are held (`2 * write`), so `perm <= write` fails:
```
FAIL tests/memory/pred_seq_pair_two_nulls.c [c23] and [c++20]   (expect: verified)
  leak @ L64: ... error: leak: an iteration of this loop may end while it still holds a second `nodes` over the pointer that the loop's invariant carries once (an instance of a null pointer too: unfold it)
FAIL tests/memory/negative/pred_seq_pair_check_after_loop.c [c23] and [c++20]   (expect: error check @ L65)
  unexpected error: leak @ L64: (the same message)
FAIL tests/memory/negative/pred_loop_pair_back_edge.c [c23] and [c++20]   (F3 file, expect: error permission @ L76 only; NOT changed)
  unexpected error: leak @ L76: (the same message)  and  unexpected error: permission @ L76: this loop's invariant needs `nodes(c)`, held twice when `nodes(a)` is for the same object, which the function does not hold when an iteration ends
```
Reading [I]: the counted pair makes the legal state "two units of one null instance" at the back edge, so the leak bound for the
pair's instances must be `<= ((a == b) ? 2 * write : write)` (or the leak row must be skipped for the counted pair); the
il-analyst's own case `seqb_pair_two_nulls_verifies` shows the same row failing, but it also fails on a second, unrelated defect
(B1). `pred_loop_pair_back_edge.c`: the old test's one error (the pair row) now has the leak row's error beside it: F3 changes
its Viper (expected) but its outcome gains an error; that is the STOP, so I changed nothing. `pred_loop_pair.c`,
`pred_loop_pair_alias.c`, `pred_loop_back_edge_two_chunks_dropped.c` passed unchanged (both modes, native-ok clang and GCC for the first).
`pred_seq_pair_check_in_loop.c` (error at the check in the body, before the back edge) and `pred_seq_pair_three_instances.c` (pin) pass.
Open question for the orchestrator: is the extra leak error at `pred_loop_pair_back_edge.c:76` accepted by F3 (then that file's expect is the
orchestrator's to name; I do not touch it) or is it fixed in the lowering (my reading: fixed, since the retired false alarm is the same row)?

## B. The il-analyst's self-test cases (b1/selftest): 9 failures
1. **The six `seqb_pair_*` cases that reach `__wf`** (`two_instances`, `alias_fails_at_the_pair_row`, `call_and_contract_keep_the_strict_rows`,
   `three_instances_keep_the_strict_rows`, `two_nulls_one_held_fails_at_the_counted_row`, `two_nulls_verifies`): Silicon reports
   `assert:assertion.false @ L135..177: Assertion p_c__0 != null might not hold` in `method pg_cell_value__1__wf` (e.g.
   `seqb_pair_two_instances.vpr@142`, body `assert p_c__0 != null`). The getter `cell_value` of the case's nullable predicate `cell`
   has the body `(p_c != null) ? loc(member(p_c,0),0).v_int : 0` but its `__wf` asserts `p_c != null` (a read through a pointer that
   the nullable predicate does not make non-null); contrast `get_cell.vpr`'s `__wf` (nothing to check). Reading [I]: the case's getter
   reads the field through the nullable pointer without a null branch in the VIR (a case bug: the lowering is right to refuse),
   or the `__wf` row should be guarded. Not a C-level finding: the C tests (`node_values` over `nodes`) pass their `__wf`.
   The four alias/one-held expectations (`@ L96`, `@ L99`) were met (no "missing"), plus this extra error.
2. `seqb_len_measure_function_not_descending_fails`: expected `termination:tuple.false @ L141`; got `assert:assertion.false @ L138:
   perm(P_nodes__0(v_n__0)) >= write` (the recursive call on the unfolded `n` without a refold: the permission row fails before the
   termination row). The case's program must refold before the call (a case bug) [R: vpr lines 130-141].
3. `seqb_loop_invariant_false_at_entry_fails`: the expected `invariant-entry @ L136` was reported, plus an unexpected
   `assert:assertion.false @ L153` (the `ensures` `node_values(n) == old(...)` does not follow from the invariant `... len == 5` that
   the loop carries): the case's postcondition is unprovable: a case bug, or add the second error to the expectation.
4. `seqb_stack_reverse_swapped_invariant_fails`: expected `invariant-entry:assertion.false @ L180`, got `invariant-preserved @ L180`.
   The invariant with swapped `_concat` operands holds at the entry (`m = NULL`, the left operand is empty) and fails at the back edge: the
   case's expectation is wrong; my C twin `negative/pred_seq_stack_reverse_swapped.c` (expect `invariant-preserved @ L58`) PASSES and
   agrees with the got.
5. `seqb_pair_*` details are in item 1; `seqb_pair_two_nulls_verifies` additionally fails the leak row (A).
Passed (12 of 21): `getters_alone`, `len_measure_function`, `len_measure_loop`, `len_measure_loop_not_descending_fails`, `old_value_ensures`,
`old_value_ensures_wrong_claim_fails`, `old_value_loop_invariant`, `push`, `push_no_length_bound_fails`, `stack_reverse`, `value_clause_alone`,
`value_clause_sequence_comparison`.

## C. My Part B files (15 in tests/): 11 pass as written, 4 corrected (test mistakes), listed
| File | First run | Reason (in the file's header, question 160) | After |
|---|---|---|---|
| `pred_seq_nodes_get_sum_no_add.c` | C++20: rejected, `unsupported_expression` "a member access used as anything but a value" at L50 | `(void)n->value;` (a discarded member access) is not accepted in C++20 (C23 took it); line 50 is now `if (n->value < 0) { abort(); }` (a `(void)` of a local was tried first: the C++20 front end still warns #550-D "set but never used"). Expect unchanged (`postcondition @ L53`). | both modes PASS |
| `pred_seq_pair_equal_not_null.c` | warning #550-D `m` set but never used (a warning in a run that reached Silicon fails) | line 55 `struct node *m = n; if (m == NULL) { abort(); }` (unreachable: `n != NULL`). Line numbers and expect (`permission @ L57`) unchanged | both PASS |
| `pred_seq_pair_one_instance.c` | warning #550-D `b` set but never used | line 55 `... if (b != NULL) { abort(); }` (`b == a == NULL`). Expect unchanged (`permission @ L57`) | both PASS |
| `pred_seq_seq_sum_no_guard.c` | `expect: conversion @ L34` only; got THREE errors at L34 | `conversion` ("in `cerastes_seq_len(...)`: the length of the sequence may not fit in `unsigned long`", item 6's row), `conversion` ("the value may not fit in `long long`"), `overflow` ("signed `long long` multiplication may overflow"), one cause (no guard); two expect lines added (`conversion`, `overflow`), the Pins line folded into the Pre-registered line, the blank line after the includes removed so L34 stays | both PASS |
Passed as written (both modes unless noted): `pred_seq_stack_reverse.c` (verified, native-ok clang and GCC), `pred_seq_nodes_get_sum.c`, `pred_seq_stack_pop.c`,
and the twins `stack_reverse_swapped` (invariant-preserved @ L58), `stack_reverse_not_reversed` (postcondition @ L71), `stack_pop_drop_zero` (@ L55), `stack_pop_at_one` (out-of-bounds @ L47 and postcondition @ L56: one cause, two errors, as predicted), `pair_check_in_loop` (check @ L63), `pair_three_instances` (the pin, permission @ L64), and `nodes_get_sum_no_add` C23 first. Not yet green because of (A): `pred_seq_pair_two_nulls.c` (verified), `pred_seq_pair_check_after_loop.c` (check @ L65: the leak error beside it).
The unreached assumptions of report 1 all held: the reader accepts `cerastes_old_value(stack_values(s))` in a loop invariant without `stack(s)`; `(long long)len` with the guard verifies; the unfolded getters after `fold stack(s)` verify; no refusal and no false alarm in the three whole functions.

## D. Lessons for the 46 drafts (to apply on your word)
- `(void)n->value;` is refused in C++20: draft `pred_seq_loop_sum_dispose_acc.c:72`. `(void)<local>;` does not silence #550-D in C++20 (a local only read by `(void)`): drafts `pred_seq_measure_loop_no_descent.c:63` (`next`), `pred_seq_pair_call_two_nulls.c:58-59` (`a`, `b`), `pred_seq_reject_measure_{other_instance,arith}.c:66` (`m`), and every draft with a local used only by annotations. `(void)param;` on parameters (`entry_*`, `neq*`, `reject_clause_*`) is probably fine (parameters are not "set"): to be seen in the second run. Fix: use the local in a real condition on the same line (as above) or a branch.
- Multi-error twins: list every row at the line (the harness matches one `expect:` line per error, equal categories need equal lines).
- No new Part B rows without a C twin beyond report 1's: fact (i) of `__wf` and the implied `requires sq_in` stay redundant in C.

State: `build/m4.5f3/s2/test-mutator-state.md` (updated). Processes: none running (checked `ps`). Nothing committed; no existing test's `expect:` touched.
Files changed this run: the four corrected tests above.
