# test-mutator report 2 (M4.5f3 session 2, Part B), 2026-12-11

**Outcome:** item 10's six files are in `tests/`, F3's retired pin is `rm`ed, and the rest of Part B (43 files) is drafted under `build/m4.5f3/s2/test-mutator/drafts/memory/`. Nothing run on the verifier; no process started. Total Part B: 58 files (18 positives, 40 negatives). The list with each file's expectation: `build/m4.5f3/s2/test-mutator/part-b-tests.md` (§D is the status). State: `build/m4.5f3/s2/test-mutator-state.md`.

## In tests/ now [R: `python3 scripts/run_tests.py --check-headers` -> 8798 of 8798 headers ok]
- The 9 files of report 1 (unchanged).
- `tests/memory/pred_seq_pair_two_nulls.c`: verified, native-ok (the retired test's program, F3's replacement; no twin line: it is a positive named by the four twins below). Native check clean in gcc/clang C23 and g++/clang++ C++20.
- `tests/memory/negative/pred_seq_pair_equal_not_null.c`: error permission @ L57 (the pair row; `m = n`, `n` not null).
- `.../pred_seq_pair_one_instance.c`: error permission @ L57 (the counted row; `b = a`, both null, one held).
- `.../pred_seq_pair_check_in_loop.c`: error check @ L63; `.../pred_seq_pair_check_after_loop.c`: error check @ L65 (entry and back-edge states not vacuous).
- `.../pred_seq_pair_three_instances.c`: PIN, error permission @ L64 (three null instances keep the strict row; M8).
- `rm tests/memory/negative/pred_loop_pair_two_nulls.c` done (not `git rm`); grep finds no other reference to it except one comment in `internal/status.md:141` and my new header's mention. The orchestrator stages the deletion at Commit 2.

## Drafts (43 files; `mv_drafts.sh` moves them into tests/ without overwriting)
Positives (14): `pred_seq_{getter_box, getter_list, getter_char, clause_len, clause_equal, clause_unequal, neq, push, peek, entry_ops, popn, loop_dispose, loop_sum_dispose, measure_function}.c`. Negatives (29): a twin for each positive (swapped `_concat`, missing/one-past length bounds for the `fold` row, the `_at`/`_take`/`_drop` rows over entry values, off-by-one invariants, non-descending loop and call measures, a `char` narrowing), `pred_seq_pair_call_two_nulls.c` (pin of the strict row at a call, with sequence getters) and 8 refusal pins `pred_seq_reject_{clause_at, clause_take, clause_drop, clause_arith, getter_seq_param, getter_node_predicate, measure_other_instance, measure_arith}.c`. All 14 positives compile clean natively (4 compilers, -Wall -Wextra -Wpedantic -Werror); the negatives that fail natively are three (an unused parameter, an infinite recursion in the measure twin), by design (no `native-ok`). Every positive is named by at least one twin (checked by script).

## Things to know
1. **Unsure expectations** (all marked UNSURE in the header; corrected only by hand with the reason, question 160): `pred_seq_popn.c` (Silicon needs `drop(drop(s,i),1) == drop(s,i+1)`; a miss is a tool limit, not a test mistake), `pred_seq_loop_sum_dispose.c` (the bound of `acc`), `pred_seq_entry_ops.c` (the `2 * len` arithmetic conjunct), `pred_seq_entry_sum_wrong.c` (an `overflow` row beside the postcondition), `pred_seq_getter_char_narrowing.c` (two errors at the getter's line, as Part A's `seq_of_out_of_range.c`), `pred_seq_clause_equal.c`.
2. **The refusal pins' tags and lines are my guesses** (`sequence`, `predicate`, `unsupported_annotation`, at the predicate's definition, the getter or the `decreases` line): please relay the edg-backend's tags, messages and lines, and the shape of "a getter over a predicate cerastes writes" (my draft is a `pure` function returning a sequence with `requires(v == NULL || cerastes_owns_block(v))`: a guess from record 0073 item 5).
3. A multi-error twin assumes Silicon reports two failures of one method (a failed `check` does not end the path for later errors in other clauses); the pairs I registered (`getter_list_cons_swapped`, `push_swapped`, `pop_at_one`, `getter_char_narrowing`) each have errors in different places or at one line, as S60's `push_swapped` (three errors) shows. I kept every `main` to one content check so a path that stops at a failed check changes nothing.
4. Rows still without a C twin: fact (i) of `__wf` for a sequence application and the implied `requires sq_in` at an application (no C program can omit or violate them).
5. Runs: I wait for your go and the frozen build for `run_tests.py -j 5` over the 15 files in tests/ (9 + 6); the drafts move after that run's findings.

## Addendum (after edg-backend-report-2): the refusal pins, rewritten from its tags [R: read edg-backend-report-2.md and probes g_*.c, c_*.c]
Drafts (now 46 files: 14 positives, 32 negatives), all still under `test-mutator/drafts/memory/negative/`, none moved:
- S-B4 (value clause, `rejected cerastes-sequence` at the predicate's definition line, once): `pred_seq_reject_clause_{at, take, drop, arith, negative}.c` (`_at`, `_take`, `_drop`, length + 1, length against `-1`). The `_take`/`_drop` pins use count 0 (rows hold) so the refusal is the only error.
- S-B1 `pred_seq_reject_getter_seq_param.c`, S-B2 `pred_seq_reject_getter_value_param.c`, S-B3 `pred_seq_reject_getter_ensures.c` (at the `ensures` clause): `rejected cerastes-sequence`.
- `pred_seq_reject_getter_node_predicate.c`: `rejected cerastes-pure_function` at the function's line (the shape of `own_list_reject_getter_over_list_param.c` with a sequence result, probe g_owns_list.c).
- `pred_seq_reject_measure_{other_instance, arith}.c`: `rejected cerastes-unsupported_annotation` at the `decreases` line (the existing messages now covering Part B shapes: m_plus.c confirms the arithmetic one).
Not pinned (no new pin needed, covered by existing refusals or not named by plan section 1): `?:` and a member read inside `_of` in a clause, a length of no getter application, a getter over two pointers (same message as S-B2).
Each pin's header names home M8. Total Part B files: 9 + 6 + 46 = 61.
