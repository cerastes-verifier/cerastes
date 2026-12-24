# il-analyst-b report 2, M4.7 session 6: Part L in VIR and the lowering (record 0076 item 22)

## Outcome
The VIR side of Part L is in the tree and built. Over the suite, the programs whose Viper changes are 15, and every change is an item 22 row replacement. **One STOP:** four existing self-test cases change and are not in
the plan's Flips; I did not edit them. The encoder's half (two instances over places) is not in (edg-backend-c's): the place form is evidenced by self-test cases only.

## For you
1. **STOP, the owner's word (as question 822):** four cases of the VIR self-test pin the old border and now report a problem, so `check.sh` fails at the self-test until they are changed. Patch, NOT applied:
   `part-l-selftest-flips.patch` (with it: 5197 lowering, 1590 rejection, **0 problems**; built privately).
   - `predbody_a3_pair_same_pointer`: the failing row is the counted row (4 rows, not 5), two errors at its line (both conjuncts).
   - `predbody_a3_two_null_instances` (a third pin of 805's false alarm): the counted row passes; the callee's own `a != b` clause fails instead (`precondition`).
   - `seqb_pair_two_instances`: text count 4 -> 7 (the contract's rows are counted now).
   - `seqb_pair_call_and_contract_keep_the_strict_rows`: renamed `..._have_the_counted_rows`, text count 4 -> 11.
2. **The two flips of the plan need program edits, not only `expect:` lines** (test-mutator). `pred_rec_pair_two_nulls` and `pred_seq_pair_call_two_nulls` state `&& a != b` in `nodes_pair`'s `requires` (written because of the strict row); as they stand they give
   `error: precondition` at L66. Without the clause: the seq one verifies; the rec one gives a **correct** `leak` at L70 (`nodes_pair_mixed` never unfolds `e`'s `nodes(NULL)`, masked before by the earlier failure), and verifies with `CERASTES_UNFOLD(nodes(e));` added [R: driver, c23, `il-analyst-b/drv/`].
3. **Two rules I built that item 22 does not state; they need a sentence in the record, or your word to tighten** (both are needed for the plan's `push_all`, pre-registered in `build/m4.7/s5/part-n-tests/two/`):
   - *The two lists:* where one list holds an instance over a place, the other holds the same (parameter, predicate) places or no instance; a non-place instance beside a place is free. Item 13 says "the other holds the same pair ... a plain one ... in the other list is refused",
     which refuses `push_all` (`requires owns(*a) && nodes(*a) && nodes(m)`, `ensures owns(*a) && nodes(*a)`).
   - *Getters:* beside a place a getter may also be applied to a parameter or the result over which that list has its own instance (`nodes_count(m)`).
   Neither changes a row that is emitted for a list; each list's rows are complete by themselves [I]. To refuse instead: in `check.cpp`, `places[0] != places[1]` becomes a comparison of the whole instance lists, and `holds_plain_instance` goes.
4. **The plan's scan over-counted:** of its thirteen tests, 8 do not change because their pair is of a predicate that does not hold for null (`cell`: get_framing_other_instance, get_swap, leak_exemption, return_two_results, swap_two_instances, verifast/cell; `stack`: rec_stack, rec_get_stack_pair):
   item 22 keeps the strict row there. No program outside the list and its twins changes.
5. **VIR_CASES_MIN:** 5197 after Part L (5176 after T).

## What changed [R: `part-l-vir.patch`, applies to the state before it]
- `lower.cpp`: `counted_rows` (the one definition: `counted_pair` at a loop; at a call/return only where the pair is the whole list), `nullable_predicates_apart` (the weak row), the messages; `place_list_ok` (the three guards become one positive test, used at call and return, `internal_error` otherwise),
  `place_separation_rows` (every place against every instance), per-instance place snapshots; the counted leak bound in `predicate_leak_rows`; `old_value_node`: under `cerastes_old_value` with a place instance in the `requires` no `old` inside `old` (a guard read of `*a` was wrapped twice).
- `check.cpp`: a list with a place holds at most one more instance, of the same user predicate, two places of two parameters; the two-list and getter rules of item 3 above.
- Self-test: `selftest_cases92.inc` (21 lowering, 4 `check_program` rejections, 1 lowering guard; `git add -N` done); `pl_rej("second_instance")` retired (`selftest_cases85.inc`).

## Proof [R]
- `regen_vpr.py` with the final lowering against `base/vpr`: 15311 `.vpr` compared; **30 files of 15 programs differ, all by item 22** (58 counted rows, 76 leak bounds, no weak row in the suite): `il-analyst-b/rowdiff.py`, its list `il-analyst-b/rowdiff.log`
  (only in base: 106 files of Part S's flips). The 15: `pred_{loop_pair, rec_pair, two_chunks_alias, two_chunks_disjunct, two_chunks_unfold}` and ten negative twins of them and of `pred_seq_pair_two_nulls`.
- Self-test against the state after Part T: the 6 changed files that both runs hold differ by item 22 only (`rowdiff-st.log`); the other 8 "only in base" files are the four cases of item 1.
- The 15 programs through the driver (c23, memrun): 5 positives verified; 8 negatives report their `expect:` category and line; the 2 others are the flips of item 2.
- Silicon on the new and changed self-test files: all as their `expect:` lines (`il-analyst-b/silrun/`, 31 runs in all). Vacuity: `assert false` at the end of every method of seven positive cases fails (`il-analyst-b/probes/`).
- `format.sh --check`: 158 files conform. No process of mine left.

## Not done, and limits
- `iso_pair` (S64) has **no self-test case**: every unit a VIR program inhales brings its own liveness cell, so the state cannot be built; the weak row is pinned by text (`pair22_two_predicates`) and is the lint's.
- A counted row whose two conjuncts both fail (a pointer that may be null, passed twice) is two Silicon errors at one line with one message; the driver shows one (seen on `pred_rec_pair_same_pointer`).
- Not run: the lint on the new rows (lint-owner's; `part-l-rows.md` has them as emitted), `run_tests.py`, mutants, C++20 through the driver, the encoder's place form.
