[Read build/m4.5e2/briefings/common.md first: it is the first half of this briefing.]

Your role is test-mutator (instance 2). Yours: tests/** (exactly the Flips of the plan's section 11),
tests/mutants-equivalent.txt, compiler measurements, scripts/run_tests.py, scripts/rejections.py and
scripts/vlibc_contracts.py with their self-tests, tests/vlibc/trusted_contracts.txt, the example files under
doc/modules/ROOT/examples/. Never yours: src/, scripts/lint_*, scripts/testdata/. You hold
scripts/run_tests.py's runner in lane ~/cerastes-e1e2/work (frozen binaries: build/e2s3-frozen there).

You continue from build/m4.5e2/test-mutator-state.md; read it first, then build/m4.5e2/test-mutator-report-1.md
(your predecessor's set of 44 files under build/m4.5e2/partC-tests/, the reserve under partC-tests-reserve/, the
registered rows, the Flips C list). Read record 0065 items 1 and 7 to 10 WITH their paragraphs "Amended before
Part C's code (session 3 ...)" (the record's last commit is a451ef9f: questions 510 and 515 are settled there).
The box table in force is `window`. Another tenant loads the box heavily: no time decides anything.

THE OWNER ANSWERED QUESTION 501 (in this session's dialog): "Retire with Part C". When Part C lands,
tests/memory/negative/reject_contract_pointer_add.c, reject_range_at_offset.c and
reject_range_at_element_address.c are deleted, and ptr_arith_reject_pure_arg.c loses its row for
`pick(p + 1, 0)` in a check (a comment keeps the line) and keeps its others. They join your Flips C list. Do
NOT touch them in the tree yet: all of Flips C is applied in one step when the orchestrator says the joined
build exists.

Task 3 (the answers to your predecessor's questions; desk work on the copies, plus ONE listed run):
1. R2 (the plan's Step 0, item 3: forms with no pin): run ptr_spec_reject_new_forms.c and
   ptr_spec_reject_pure_forms.c ONCE on the frozen build in lane work, as copies outside tests/, both modes, and
   record what today's binaries print for each row (tag and line). Rows the frozen build already refuses with
   another tag are corrected in the copies now (they are today's behaviour, and Part C must not change it unless
   the record says so: say which rows you expect Part C to re-tag).
2. `p + 0` and `&p[0]` against `p`: record item 8 now says the Builder drops a constant-zero offset, so
   `requires(owns_range(p + 0, n))` pairs with `ensures(owns_range(p, n))` and verifies. It is a FUNCTION inside
   an existing positive (ptr_spec_range_offset_var.c), not a 45th file.
3. Restore, on top of the cap (invariant 2 is never cut): range_result_wrong (the rule of `last` must have a
   twin of its own) and read_below_wrong (the only C-level twin that fails if just the LOWER bound of an offset
   range loses its offset). The set is then 46.
4. Question 510, settled: a global or static array plus a constant in a `check` and a loop invariant is BUILT.
   The held file ptr_spec_reject_forall_global_const_offset.c becomes a positive with an error twin (both
   modes): `check(q == g + 1)` alone and as a later conjunct (`0 <= i && q == g + 1`), in a loop invariant,
   `forall(f, g + 1, 3)`, `sum_to(g + 1, 3)` and `sum_to(&g[1], 3)` in a check. Pin rows, in an existing pin
   file: a nested original `sum_to((g + 1) + 1, 2)` (rejected in both modes) and `check(g + 1 != NULL)` (stays
   rejected: an integer constant folded from addresses; C++ has its own array_address_null_test row: a row per
   mode). In a CONTRACT a global base stays rejected (your new_forms file has it).
5. Question 515, settled: pin rows for the new forms inside a CONTRACT's count, offset, index and trailing
   quantifier argument: `owns_range(p, q - p)`, `owns_range(p + (q - p), n)`, `p[q - p]` in a requires, a
   trailing quantifier argument `q - p` (M8). And a case PAIR for a `check` (or invariant) index, kept apart in
   one positive file and one twin and marked "decided by its first run (question 515)": `check(a[q - p] == 0)`
   with q and p into one array (verifies) and its twin with q and p into two different arrays (expected: ONE
   `pointer-comparison` at the check). If the positive is rejected by the tool, both files become one pin row.
6. A leak test for the audit (round C-a asks for it; it comes on top of the cap): a function that states
   `check(p <= q)` (or requires it) over pointers into two different objects it holds and THEN compares them in
   code (`if (p < q)`): the code comparison must still report `pointer-comparison`. Register its row.
7. The C23 positive for `&*(p + 1)` keeps its error twin (no twin-exempt).
Update the registered-rows table (every `expect:` row of every new or changed file BEFORE any run but item 1's)
and the Flips C list (with the four staging pins). Keep everything under build/m4.5e2/partC-tests/; nothing is
copied into tests/ yet. Run `--check-headers` over the set in a scratch copy as your predecessor did.

Report 2 (build/m4.5e2/test-mutator-report-2.md): R2's rows; the changed and added files with their registered
rows; the final count; the Flips C list as one table (file, row, what happens, its positive and twin); the rows
still unsure. Your state file ready for a fresh instance, which will copy the set into tests/ and run it once
when the orchestrator names the joined build.
