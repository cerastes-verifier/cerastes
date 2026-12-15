# test-mutator-d (M4.5f3 session 5): Part D's doc examples (about 2 hours of writing, then one run when told)

Read first: `build/m4.5f3/s5/briefings/common.md` (the rules for every agent; they bind you). **Your files:**
`doc/modules/ROOT/examples/` only (new files; never edit an existing example). The pages (`doc/modules/ROOT/pages/`)
are the orchestrator's: do not edit them. `tests/` belongs to test-mutator-a this session. **Machine share:** 4
concurrent verifier runs; **one `run_tests.py` runner at a time in the session**: write everything first, hand back,
and the orchestrator resumes you with the go for the run. State `build/m4.5f3/s5/test-mutator-d-state.md`; report
`build/m4.5f3/s5/test-mutator-d-report-<k>.md`; scratch `build/m4.5f3/s5/test-mutator-d/`.

## Why

Part D (the plan's §6, `.claude/plans/m4-5f3-lemmas-and-ghost-sequences.md`) documents everything M4.5f3 built:
ghost sequences (`cerastes_seq(T)` and its operations), sequence-valued pure functions and getters, ghost locals,
lemmas, and the preprocessor rule. Invariant 8: every code example in `doc/` is a test with `expect:` lines, included
into a page through a tagged region (`scripts/check_doc_examples.py`'s header states the rules: read it; and
`doc/modules/ROOT/pages/dev/documentation.adoc`). Each example is **derived from an existing test** that already
passes, so its outcome is known: say which in a header line `// Derived from tests/....` as the existing examples do
(`doc/modules/ROOT/examples/tutorial/trees_bst.c` is a model: header lines, then `// tag::source[]` around the whole
program, and finer tags inside). Read record 0074 (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`) items
1 to 10 and 13 to 17 for the rules the examples show. **A lemma is spelled `CERASTES_LEMMA(...)` in every example**
(the owner's answer of today, record 0074 item 13's last paragraph). **Keep every must-fail example away from a
sequence operation's row inside a lemma's contract** (that row is reported at the lemma's first line today, a listed
limit, `tests/annotations/negative/lemma_ensures_at_end.c`). Write C (`.c`, `// mode: c23, c++20` where the source
test has both); every verified example that builds natively carries `native-ok` (check the source test's header).
A must-fail example names one error at one line for one cause, the line marked `// <- here` only if the existing
examples do so (look at `doc/modules/ROOT/examples/tutorial/*_error.c`). Keep the programs short: an example is read
by a person; drop what the point does not need, but keep the program verifying (or failing) for the same reason as
its source.

## The examples (names fixed; tags as listed: the pages include exactly these)

**Tutorial chapter "What a list holds"** (`doc/modules/ROOT/examples/tutorial/`):
1. `sequences_stack.c`, verified: `tests/memory/verifast/reverse.c` (the VeriFast port) without its port header, the
   same program. Tags: `struct` (both structures), `values` (the forward declaration of `nodes`, the getter
   `node_values`, the predicate `nodes`), `stack` (the predicate `stack` and the getter `stack_values`), `create`,
   `push`, `pop`, `reverse` (`seq_reverse` and `stack_reverse`), `dispose`, `main`; `source` around everything.
2. `sequences_pop_wrong_ensures_error.c`: `stack_pop` whose `ensures` forgets the `cerastes_seq_drop` (the stack's
   values claimed unchanged): one `postcondition`. Derive from a negative twin of `tests/memory/pred_seq_stack_pop.c`
   if one exists, else from that test. Tag `source` (the whole file) and `pop`.
3. `sequences_pop_empty_error.c`: a `main` that pushes once and pops twice: one `precondition` at the second
   `stack_pop` call. Tag `source`, `main`.
4. `sequences_sum.c`, verified: `seq_sum` written total over `cerastes_seq(int)` and a function whose `check`s need
   the two written steps (`seq_sum` of `[10]` is 10, then of `[20, 10]` is 30), from
   `tests/memory/verifast/sum_full.c`'s `main` or `tests/annotations/seq_sum.c`. Tags `sum`, `steps`.
5. `sequences_sum_no_step_error.c`: the same without the first written step: one `check` error. Tag `steps`.
6. `sequences_ghost_local.c`, verified: `tests/memory/ghost_loop_prefix.c` (a ghost local `pre` that records the
   elements a loop has passed). Tag `source`.
7. `sequences_sum_prefix.c`, verified: `tests/memory/lemma_sum_prefix_loop.c`. Tags `sum`, `lemma`, `loop`.
8. `sequences_sum_prefix_no_lemma_error.c`: the same loop without the lemma call: one error (the invariant not kept),
   derived from the twin of `lemma_sum_prefix_loop.c` in `tests/` if there is one. Tag `loop`.

**Annotations page** (`doc/modules/ROOT/examples/annotations/`):
9. `seq_operations.c`, verified: one or two functions whose contracts use `cerastes_seq_empty`, `_of`, `_len`, `_at`,
   `_concat`, `_take`, `_drop`, `==`, `!=` and `?:` (from `tests/annotations/seq_take_drop_cat.c`, `seq_of.c`,
   `seq_equal.c`, `seq_cond.c`; pure functions or ordinary contracts, as the sources have them). Tag `ops`.
10. `seq_at_out_of_bounds_error.c`: an index that may be outside the sequence: one `out-of-bounds` at the
    `cerastes_seq_at` (from the twin of `tests/annotations/seq_at.c`). Tag `source`.
11. `seq_len_conversion_error.c`: the length used as an integer (a `return` or arithmetic) without a bound: one
    `conversion` (from the twin of `seq_len_return.c` or `seq_len_arith.c`). Tag `source`; and `seq_len_conversion.c`,
    verified, the fixed form (tag `source`).
12. `seq_pure_functions.c`, verified: `seq_reverse` (a sequence-valued pure function with
    `CERASTES_DECREASES(cerastes_seq_len(s))`) and a pure function from an array range to a sequence (from
    `seq_reverse.c` and `seq_range_to_seq.c`). Tags `reverse`, `range`.
13. `seq_callee_ensures_error.c` and `seq_callee_ensures.c`: `cerastes_seq_at(tbl(), 2)` in a contract, where `tbl`
    is a pure function: without an `ensures` that states `tbl`'s length the row fails (`out-of-bounds`), with it the
    program verifies (from the test-mutator's report 9 of session 1, `internal/pending/m4.5f3/s1/reports/`, and the
    tests it names; grep `tests/annotations` for `tbl`). Tag `source` each.
14. `ghost_local.c`, verified: an integer ghost local that records an earlier value, an assignment to it, and a
    `check` that uses it (from `tests/annotations/ghost_int_earlier_value.c`). Tag `source`.
15. `ghost_spelled_out.c`, verified and `native-ok`: the same ghost statement written with the macro and written as
    the raw attribute `[[cerastes::ghost(...)]];` inside `#ifdef __CERASTES__` (as
    `doc/modules/ROOT/examples/annotations/spelled_out.cpp` guards its raw attribute). Tag `raw`.
16. `lemma.c`, verified: a recursive lemma with `requires`, `ensures` and `decreases`, and an ordinary function
    that calls it with `CERASTES_GHOST(...)` and relies on its `ensures` (from `tests/annotations/lemma_sum_cat_call.c`
    or `lemma_dbl_twice.c`; prefer the one without a sequence row in the lemma's contract). Tags `lemma`, `call`.
17. `lemma_over_predicate.c`, verified: a lemma that unfolds and folds a predicate and relates two getters (from
    `tests/memory/lemma_nodes_count_values.c`). Tag `lemma`.
18. `lemma_wrong_ensures_error.c`: a lemma whose `ensures` does not follow from its body: one `postcondition`
    (from `tests/annotations/negative/lemma_else_postcondition.c` or a sibling without a sequence row in the
    contract). Tag `source`.
19. `lemma_no_decreases_rejected.c`: a recursive lemma without `decreases`: rejected `missing_decreases` (from
    `tests/annotations/negative/lemma_dbl_no_decreases.c`). Tag `source`.
20. `ghost_getter_check.c`, verified: a getter application in a `check` (from `tests/memory/ghost_getter_check.c`).
    Tag `source`.

**Memory page** (`doc/modules/ROOT/examples/memory/`):
21. `pred_seq_values.c`, verified: a list predicate whose body bounds the length of the rest,
    `cerastes_seq_len(node_values(n->next)) < INT_MAX` (from `tests/memory/pred_seq_clause_len.c`), and a function
    whose measure is `cerastes_seq_len(node_values(n))` (from `pred_seq_measure_function.c`). Tags `predicate`,
    `measure`.

**Verifying page** (`doc/modules/ROOT/examples/verifying/`):
22. `pp_counter_rejected.c`: a program whose file uses `__COUNTER__`: rejected `preprocessor_state_change` (from
    `tests/annotations/negative/pp_counter*.c`). Tag `source`.

If a source test does not exist or does not show what the item says, pick the closest one, say which, and why. If
an item cannot be made short and still true, report it rather than force it.

## When you are told to run (step 2, after the go)

`scripts/run_tests.py -j 4 doc/modules/ROOT/examples` restricted to your new files (name them), timed; `scripts/run_tests.py
--check-headers`; `scripts/check_doc_examples.py` (it checks only the includes the pages make, so expect nothing new
until the pages exist). **For every must-fail example and for examples 1, 4, 6, 7 run `build/cerastes verify <file>`
once (C23 mode, the default) and paste its exact output** in your report: the pages show it in `console` blocks. A
first-run correction of an `expect:` line follows question 160 (the reason in the header), each listed.
