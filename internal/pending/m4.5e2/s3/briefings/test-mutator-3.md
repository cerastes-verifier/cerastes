[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md: the box is down.
THIS TASK IS DESK WORK: you run nothing through the verifier, here or anywhere; only --check-headers in a
scratch copy of the harness, check_here.py and native.sh, as your predecessors did.]

Your role is test-mutator (instance 3). Yours: tests/** (exactly the Flips of the plan's section 11),
tests/mutants-equivalent.txt, compiler measurements, scripts/run_tests.py, scripts/rejections.py and
scripts/vlibc_contracts.py with their self-tests, tests/vlibc/trusted_contracts.txt, the example files under
doc/modules/ROOT/examples/. Never yours: src/, scripts/lint_*, scripts/testdata/.

You continue from build/m4.5e2/test-mutator-state.md; read it first, then build/m4.5e2/test-mutator-report-2.md
(the set of 53 files under build/m4.5e2/partC-tests/, the registered rows, the Flips C list). Then read what the
first runs of item 7 showed: build/m4.5e2/edg-backend-report-4.md (the end-to-end probe: its three findings and
its table with the messages as printed) and build/m4.5e2/auditor-report-C-a.md ("Findings", "Staged tests that
will fail for authoring reasons", "Messages not in source terms"). Record 0065 items 1 and 7 have new paragraphs
(the record's last commit is 3915a8a5): questions 510, 515 and 522.

Task 4, the set brought to what was decided and seen (all on the copies under build/m4.5e2/partC-tests/; nothing
goes into tests/ yet; every changed `expect:` row is of a NEW file and is listed in your report as a correction
under question 160 with its reason):
 1. Question 522 (record item 7): a pointer DIFFERENCE in an annotation draws the one-object row only; the
    `overflow` rows the probe saw at ptr_spec_result_order.c L18 and L26 and ptr_spec_diff_no_order.c L10 go
    away with the lowering's fix. ptr_spec_diff_no_order.c also printed `lifetime` at L15: that is the
    program's own flaw; repair the program so that it fails ONCE, with `pointer-comparison` at the contract.
    Add one positive with a twin for an operation on a difference in an annotation: `check((q - p) + 1 == 3)`,
    a conversion `(int)(q - p)`, and the difference as a pure application's argument (each verifies over two
    pointers into one array of 4; the twin states a wrong value).
 2. ptr_spec_order_check_no_leak_wrong.c: the L17 row cannot print (Silicon ends the path at the failed check
    on L16). Remove the function `leak` and keep `leak_negated` (its L30 row printed and IS the leak test); add
    a second leak function in which the annotation HOLDS and a later code comparison is wrong: a function that
    holds one array a and one array b, states `check(a <= a + 1)` (true), then `if (a < b)`: one
    `pointer-comparison` at the `if`.
 3. ptr_spec_result_add_bound_wrong.c printed an extra `lifetime` at L40 (neighbor_unbounded's requires takes
    the range and gives nothing back): repair the program (the ensures returns the range) so that only the
    three registered `out-of-bounds` rows remain.
 4. ptr_spec_check_add_wrong.c: C++ rejects `(void)a;` of an array (record 0059 item 10). Remove that
    statement (use the array in another way or not at all) so that both modes give the registered row.
 5. Question 515, settled as REFUSED: the new forms inside an index stay refused in a `check` and a loop
    invariant. The case pair ptr_spec_check_index_diff.c and ..._two_arrays_wrong.c becomes ONE pin row in
    ptr_spec_reject_diff_operands.c (the probes saw the encoder refuse it; tag as the file's other
    `unsupported_expression` rows unless the reports show another).
 6. ptr_spec_reject_global_null_c.c: the tag the audit saw is `array_address_null_test`, not
    `unsupported_expression`.
 7. Question 501's fourth file: tests/memory/negative/ptr_arith_reject_pure_arg.c has ONE `expect:` row, so
    with it lifted nothing is left: it is DELETED with the other three (standing answer 404). Update the Flips
    C list.
 8. New pins and tests from audit round C-a (each on top of the cap: an audit's requested files):
    - finding 3: an ordering or a difference of two addresses of static-storage objects at constant offsets in
      an annotation is REFUSED in every shape and both modes: `check(&g[1] < &g[2])`, `check(g + 1 < g + 2)`,
      `check(&g[3] - g == 3)`, each alone, as a later conjunct and in a loop invariant (pin rows; the tag will
      be the folded form's, `unsupported_expression`, unsure until the first run); and the non-refused
      neighbours in a positive: `check(q < g + 2)` with a local pointer q into g, `g + i < g + n` with
      variables;
    - finding 4: `&p[e]` as a VALUE inside a contract's index and a quantifier's trailing argument, in a
      `pure` function's own contract and in a function's `decreases`: refused (pin rows);
    - finding 5: an ordering as a statement in the invariant of a `do { } while (0)` loop: a positive
      (`CERASTES_INVARIANT(!(p < q))` over two arrays verifies) with a twin;
    - finding 1 (built by the lowering's C4): a `pure` application whose callee does NOT read through its
      pointer argument, given `p + 1`, `&p[1]`, `a + 1` of a local array and `g + 1` of a global array, in a
      requires, a check and a loop invariant: a positive (`pick(p + 1, 0) == 0`) with a twin;
    - finding 6: the value form over a pointer to STRUCTURES in a contract and in a loop invariant
      (`result == p + i`, `p <= r && r < p + n` over `struct S *`): a positive with a twin, MARKED "waits on the
      orchestrator" (whether it is built or refused with its own text is being settled);
    - finding 2: `check(!(p < q))` over `&s.x` and `&s.y` of one structure: do NOT write a test yet (the
      meaning across members is a question for the owner); note it in your state file;
    - finding 10: `owns(p[0])` (the element atom at a constant zero) with a caller, positive and twin, if your
      set has none.
 9. THE DOC EXAMPLES of item 7 (yours: doc/modules/ROOT/examples/memory/; each is a test with `expect:` rows
    and `// tag::source[]` ... `// end::source[]` around what the page shows; follow the neighbouring examples'
    header conventions, e.g. pointer_compare_order.c and range_set.c): write them as files under
    build/m4.5e2/partC-tests/doc-examples/memory/ for now:
    - pointer_arithmetic_contract.c (verified): a function `at(p, n, i)` with
      `requires(reads_range(p, n) && 0 <= i && i < n)` and `ensures(r, reads_range(p, n) && r == p + i)`; a
      function `find(p, n, v)` whose ensures places its result with an ordering,
      `p <= r && r <= p + n`, and a difference, `r - p <= n`; a caller that uses both;
    - pointer_arithmetic_contract_error.c: the same `at` WITHOUT `i < n` in its requires: expected
      `error out-of-bounds` at the ensures line that forms `p + i` (the probe's ptr_spec_result_add_bound_wrong
      shows the message);
    - pointer_order_statement_error.c: a short function with two arrays and
      `CERASTES_CHECK(!(p < q)); CERASTES_CHECK(q <= p);`: the first holds, the second is `error check`.
10. `--check-headers` over the whole set again; the count of files; the registered-rows table for every new or
    changed file; the Flips C list in full.
Report 3 (build/m4.5e2/test-mutator-report-3.md) with all of it, the corrections under question 160 as one list,
and the rows still unsure. Your state file ready for a fresh instance, which copies the set into tests/ and
doc/, applies Flips C and runs it once when the orchestrator names the joined build.
