# il-analyst report 2 (M4.5f3 session 2, Part B): the lowering is built; self-test passes; regeneration differs only in F3

Outcome: Part B's lowering is built in the live tree (nothing committed, nothing frozen by me). VIR self-test: 4382
lowering and 1086 rejection cases, 0 problems; the 4361 old lowering outputs are byte-identical to
`build/m4.5f3/s2/base/selftest` (`diff -rq` shows only `Only in ...st2: seqb_*` files) [R: `build/cerastes-vir-selftest
build/m4.5f3/s2/il-analyst/st2`, then the diff]. Full regeneration (`regen_vpr.py -j 4`, 10202 files expected, one missing:
`tests/memory/negative/pred_seq_nodes_get_sum_no_add.c.c++20.vpr.map`, the reader's/test-mutator's Part B test, not mine) against
`base/vpr` by `vprdiff.py`: 10164 identical, 10 differences = exactly F3 (the four live F3 programs x 2 modes: vpr and map
differ; `pred_loop_pair_two_nulls` x 2: only in base, the test is retired in the working tree); 29 entries only in new (the
test-mutator's new tests). `scripts/format.sh --check`: 119 files conform. **No Silicon run** (0 of 3 verifier runs used; the
orchestrator holds the 6 `seqb_pair_*` and all other `seqb_*` Silicon runs for the joint frozen build). Nothing running.

Binaries at hand-back (live build, not frozen): sha256 prefixes `build/cerastes` 667d7aa9d59b, `build/cerastes-vir-selftest`
7986e367f6eb (they include the edg-backend's concurrent encode.cpp state).

## What changed (files: src/vir/{lower.cpp,check.cpp,lowered.h,lowered.cpp}, src/viper/{selftest.cpp,selftest_cases62.inc})

1. **Item 10** (lower.cpp `instance_rows`, `counted_pair`, `kNoOwner`; `loop_unit_rows`; lowered.h/.cpp `perm_twice`). For a loop
   (`LoopEntry`/`LoopEdge`) pair of instances of ONE predicate that is a user predicate (`!is_list_predicate`), nullable, and
   has exactly two instances in the invariants: pair row `(a != b) || (a == null)` and the later instance's counted held row
   `perm(P(b)) >= ((a == b) ? (2 * write) : write)`, before that instance's liveness row, in the S60 (c) order; no fold; the
   strict row for that pair is not emitted. Everything else is byte-identical (checked by the regeneration above). `instance_rows`
   gained an optional `owners` out-vector (the instance each row belongs to; item 10's rows: the later instance; strict pair rows
   `kNoOwner`, reported at the last instance as before); `loop_unit_rows` uses it instead of counting rows. Map texts as in report
   1 (counted row: "this loop's invariant needs `nodes(b)`, held twice when `nodes(a)` is for the same object, which the function
   does not hold when the loop begins / when an iteration ends"; pair row text unchanged). `perm_twice(E)` = `bin(Mul, 2, a)`, no
   new BinOp (so emit.cpp is unchanged; the text is the fixture's `(2 * write)`).
2. **Sequence-valued getters and entry values** (check.cpp `seq_type_gate`): `Unfolding` and `OldValue` added to the node kinds that
   may have a sequence type; where each may stand stays `unfolding_node`'s (the whole value of a getter) and `old_value_node`'s
   (`ensures`, a `while`/`for` invariant, bare-parameter arguments) rules, which run on the node itself. **The lowering needed no
   change**: A3's `pure_function`/`pf_lines`/`apply_node`/`wf_method` already lower a getter of type `Seq[Int]` (implied `ensures
   sq_in`, `Seq[Int]` ghosts with fact (i), `sq_empty()` defaults) [R: `st2/seqb_getters_alone.vpr` lines of `pg_node_values__2`,
   `pg_stack_values__3` and their `__wf` methods; `seqb_old_value_ensures.vpr`; `seqb_old_value_loop_invariant.vpr`: `old(...)`
   of the guarded application inside the loop invariant]. A getter with a sequence parameter stays refused (check.cpp:2672 rule,
   case `seqb_rej_getter_takes_a_sequence`).
3. **Measures** (check.cpp `getter_measure_rules`): a component that is exactly `SeqLen{len_exact}(Apply(sequence-valued getter))`
   is admitted like a getter application alone (the application inside it is entered in `measure_getters_`); anything else (a
   non-exact length, an unheld instance) still reaches `apply`'s refusal. Lowering is the general path: `decreases
   sq_len((p == p) ? pg_node_values(p) : sq_empty())` on a method [R: `st2/seqb_len_measure_function.vpr` line 121] and on a loop
   [R: `st2/seqb_stack_reverse.vpr`: `decreases sq_len(((v_n__1 == v_n__1) || (v_n__1 == v_m__2)) ? pg_node_values__2(v_n__1) :
   sq_empty())`]; the termination row and note as an integer getter's.
4. **Value clause** (check.cpp `value_clause_rules`; lower.cpp `clause_operand`, `clause_operand_text`): operands now also `SeqLen{len_exact}(Apply
   (seq getter on the link))` (length against a constant of the same type) and, for `==`/`!=` of two sequences of one integer type,
   `Apply` of a sequence getter on the link or `SeqEmpty` (at least one `Apply`). Emitted `... && (sq_len(pg_node_values__2(loc(
   member(p, 1), 0).v_ptr_struct_0_node)) < 2147483647)` in the predicate, the `fold` row (category `fold`, same note), the getter's
   `__wf` assumption `(p != null) ==> (sq_len(hva_...(...)) < 2147483647)` [R: `st2/seqb_push.vpr` lines 75, 190, 228]. Any other
   operand (`_at`, `_take`, `_drop`, a non-exact length, an order on sequences, a sequence against an integer) is a checker error.
5. **Self-test cases**: `src/viper/selftest_cases62.inc` (`git add -N` done by the orchestrator), included by selftest.cpp, defined
   by `define_seqb_cases()`. 31 new lowering cases and 11 rejection cases:
   - item 10: `seqb_pair_two_instances`, `_alias_fails_at_the_pair_row`, `_two_nulls_one_held_fails_at_the_counted_row`,
     `_two_nulls_verifies`, `_three_instances_keep_the_strict_rows`, `_call_and_contract_keep_the_strict_rows`.
   - getters/entry values/measures/clauses: `seqb_getters_alone`, `seqb_old_value_ensures` (+ `_wrong_claim_fails`),
     `seqb_old_value_loop_invariant` (+ `seqb_loop_invariant_false_at_entry_fails`), `seqb_len_measure_function`
     (+ `_not_descending_fails`), `seqb_len_measure_loop` (+ `_not_descending_fails`), `seqb_value_clause_alone`,
     `seqb_value_clause_sequence_comparison`, `seqb_push` (+ `_no_length_bound_fails`), and the whole of reverse.c:
     `seqb_stack_reverse` (+ `_swapped_invariant_fails`).
   - rejections (`seqb_rej_*`): clause length not exact / of a concatenation / `_take` operand / order of sequences / two empty
     sequences / sequence against integer; measure length not exact / over an unheld instance; `cerastes_old_value` of a sequence in
     a `requires`; an `unfolding` of a sequence outside a getter; a getter that takes a sequence.
   Each `*_fails` case's expectation (category, line, index) is MY unverified expectation: only the self-test's map checks ran
   (that the row exists at that line); whether Silicon fails exactly there is not run (see "Not run").

## First emitted files (for the lint-owner; the orchestrator was told in messages)
`build/m4.5f3/s2/il-analyst/st2/`: item 10: `seqb_pair_two_instances.vpr` (and regen of `tests/memory/pred_loop_pair.c.c23.vpr` in
`build/m4.5f3/s2/il-analyst/regen1`); pg_ of Seq[Int]: `seqb_getters_alone.vpr`; entry values: `seqb_old_value_ensures.vpr`,
`seqb_old_value_loop_invariant.vpr`; measures: `seqb_len_measure_function.vpr`, `seqb_len_measure_loop.vpr`; clause: `seqb_push.vpr`,
`seqb_value_clause_alone.vpr`; the lot together: `seqb_stack_reverse.vpr`. New line shapes the lint must accept: `assert (a != b) ||
(a == null)`; `assert perm(P(b)) >= ((a == b) ? (2 * write) : write)`; `decreases sq_len(<guarded app>)`; `invariant sq_in(old(<guarded
app>), lo, hi)` and `invariant sq_in(((x == x) || (x == y)) ? pg(x) : sq_empty(), lo, hi)` (A3's application-range rows in a loop
invariant, here with `old` and with a two-instance guard); `sq_len(pg_...(leaf)) < N` in a predicate body and in an `assert`.

## Things to know (deviations and observations)
- **S60 shape difference [R]**: my `pg_node_values` has the leaf read guarded, `sq_one((p != null) ? loc(member(p, 0), 0).v_int : 0)`,
  as an integer getter's leaf is (S57's form); S60 (a)'s fixture (`s60_a_reverse_loop.vpr:93`) has it unguarded. Same meaning, not the
  same text: Silicon has not seen this text (joint run). The default `0` is in every integer type's range (enums are refused), so
  the implied `sq_in` still holds.
- Predicted outcomes for the 5 F3 programs (report 1 section 1) now rest on the regenerated rows: the alias test's first failing row
  is the pair row (S60 (c) order), the two-chunks test's the counted row (`a != b` known, so it asks `write`).
- The `value_clause_rules` for sequences is new rule text; a positive-identification mutant battery for items 10 (`counted_pair`:
  nullable / not-node / exactly-two) is covered by outputs, not by mutants: a mutant dropping `!is_list_predicate`, `nullable` or
  `same == 2` would change the old outputs of `listpc_two_lists`, `pl_two_instances` (strict row), and
  `seqb_pair_three_instances_keep_the_strict_rows` (a text check `2 * write` absent), which the base diff / the case's text check
  catch [I: not run as mutants].

## Not run (nothing here was run in Silicon)
Every `seqb_*` case's verdict in Silicon (the six `seqb_pair_*`, `seqb_push`, `seqb_stack_reverse`, the `*_fails` twins), the
orchestrator's joint run on a frozen build; the F3 programs' five outcomes; the lint on any new file (the lint-owner's). A
`pred_seq_*` test of the test-mutator that the reader (edg-backend) has not sent yet is untested here.

## Handoff
State file `build/m4.5f3/s2/il-analyst-state.md`. Scratch: `build/m4.5f3/s2/il-analyst/{st1,st2,regen1,regen2,*.py,*.txt}` (outputs
only; deletable). Context used: moderate; a fresh instance is not needed for Part B's remaining work (fixes after the joint run).
