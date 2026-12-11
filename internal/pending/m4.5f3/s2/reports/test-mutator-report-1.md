# test-mutator report 1 (M4.5f3 session 2, Part B), 2026-12-11

**Outcome:** the three whole functions and six twins are written (9 new files, nothing run on the verifier); the Part B test list (about 49 further entries, one per file) is in `build/m4.5f3/s2/test-mutator/part-b-tests.md`. Waiting for your go for the first run (`run_tests.py -j 5` over the 9 files). No process started.

## Files written [R: ls tests/memory/pred_seq_* tests/memory/negative/pred_seq_*]
| File | Expectation |
|---|---|
| tests/memory/pred_seq_stack_reverse.c | verified, native-ok, c23 + c++20 |
| tests/memory/negative/pred_seq_stack_reverse_swapped.c | error invariant-preserved @ L58 (invariant line) |
| tests/memory/negative/pred_seq_stack_reverse_not_reversed.c | error postcondition @ L71 (closing brace) |
| tests/memory/pred_seq_nodes_get_sum.c | verified, native-ok |
| tests/memory/negative/pred_seq_nodes_get_sum_no_add.c | error postcondition @ L53 (`return result;`) |
| tests/memory/negative/pred_seq_seq_sum_no_guard.c | error conversion @ L34 (the `ensures` of `seq_sum`; UNSURE category and one-vs-two) |
| tests/memory/pred_seq_stack_pop.c | verified, native-ok |
| tests/memory/negative/pred_seq_stack_pop_drop_zero.c | error postcondition @ L55 |
| tests/memory/negative/pred_seq_stack_pop_at_one.c | error out-of-bounds @ L47 and error postcondition @ L56 (one cause, two errors; mirrors S60 `pop_at1`) |

Each has the `Pre-registered from record 0074 (Part B), before any run:` line, a `Pins:` line, and (twins) `twin:`. Checks done [R]: all 9 compile clean natively (gcc/clang C23, g++/clang++ C++20, `-Wall -Wextra -Wpedantic -Werror -U__CERASTES__ -I include`); `python3 scripts/run_tests.py --check-headers` -> "8793 of 8793 headers ok". The verifier was not run.

Shapes follow the ports: `nodes` plain for `stack_reverse` (no value clause: cand_b.c); `nodes` with the clause `cerastes_seq_len(node_values(n->next)) < INT_MAX` for `nodes_get_sum` and `stack_pop` (S60 (b)); `seq_sum` total, length guard inside, no `requires`, `ensures` guarded by `INT_MAX < len ||`, lengths written `(long long)cerastes_seq_len(s)` as Part A's seq_sum.c does; `stack_pop`'s `requires` is `0 < cerastes_seq_len(stack_values(s))`.

## Things to know / questions for the orchestrator
1. **Unsure expectations** (corrected only by hand with the reason in the header, question 160): the `seq_sum_no_guard` twin's category and error count; whether the reader accepts `cerastes_old_value(stack_values(s))` in a loop invariant that holds no `stack(s)` (S60 (e) says it should); whether `(long long)cerastes_seq_len(s)` gets its own conversion row that the guard discharges; the unfolded getters after `fold stack(s)` in `stack_pop`.
2. A `stack_pop_no_requires` twin was drafted and dropped: in C the null head gives three errors (`head->value`, `head->next`, the free), unlike S60's one-error Viper twin.
3. In C the pair row and the counted row of item 10 both report at the invariant's line (category `permission`): the two S60 (c) twins are distinguished by their message only, not by the harness. The pin of two nulls at a call duplicates `negative/pred_rec_pair_two_nulls.c`; mine adds sequence getters in the callee's contract.
4. I need from the edg-backend, for the pins (list §B 42 to 49): the tag and message of each refusal it adds, and for the "getter or sequence over a predicate cerastes writes" pin the exact shape (record 0073 items 5, 10).
5. F3: `tests/memory/negative/pred_loop_pair_two_nulls.c` will be `rm`ed only after `pred_seq_pair_two_nulls.c` (its replacement, verified) and the two item-10 twins exist; not done yet, awaiting your go for the rest of the files.
6. Rows with no C twin (redundant): fact (i) of `__wf` for a sequence application, and the implied `requires sq_in` at an application (no C program can omit or violate them; the Viper twins `s60_a_wf_no_fact_*`, `s60_b_wf_no_fact_fail.vpr` exercise them).

State file: `build/m4.5f3/s2/test-mutator-state.md`. Generator (one-shot, not to be re-run): `build/m4.5f3/s2/test-mutator/gen3.py`.
