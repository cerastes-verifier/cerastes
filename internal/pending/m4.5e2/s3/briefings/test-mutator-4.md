[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation.]

Your role is test-mutator (instance 4). Yours: tests/** (exactly the Flips of the plan's section 11),
tests/mutants-equivalent.txt, compiler measurements, scripts/run_tests.py, scripts/rejections.py and
scripts/vlibc_contracts.py with their self-tests, tests/vlibc/trusted_contracts.txt, the example files under
doc/modules/ROOT/examples/. Never yours: src/, scripts/lint_*, scripts/testdata/.

You continue from build/m4.5e2/test-mutator-state.md; read it first, then build/m4.5e2/test-mutator-report-3.md
(the set of 74 files under build/m4.5e2/partC-tests/ and three doc examples; the registered rows; the Flips C
list) and build/m4.5e2/edg-backend-report-8.md IN FULL: it is the second end-to-end probe, every file of your
set run through the real tool on a probe build (47 MATCH, 20 MISMATCH, 10 WAITS), with each mismatching
message quoted. The record's last commit is c99197b3 (item 7: `(p + i)->x` in a contract stays rejected, M8;
the overflow row of a difference: question 528).

Task 5, the set corrected from the probe (work on the copies under build/m4.5e2/partC-tests/; nothing goes into
tests/ or doc/ yet; every changed `expect:` row is of a NEW file and is listed as a correction under question
160 with its reason; a program is repaired where the mismatch is the program's own fault, a row is changed
where the tool's behaviour is the record's):
 1. ptr_spec_struct_values.c: `addr` (0 <= i <= n) and `seek` return a pointer that may be one past the last
    structure, which Part X's explicit row reports (correct): make the positive's functions return a pointer
    INSIDE the range (i < n), and give the one-past form its own twin row in the _wrong file
    (`error permission` at the return; one function).
 2. ptr_spec_reject_diff_qualifiers.c: a bodiless `unconst` with no caller is never encoded ("nothing to
    verify"): add a caller (or a body) so that the refusal at the ensures is reached.
 3. ptr_spec_reject_diff_operands.c: L17 and L25 are `unsupported_expression`; L40's program is wrong (`q - p`
    is long, the pure function's parameter int: forall_argument_mismatch): give the quantifier's function a
    `long` parameter so that the row is the refusal of the difference.
 4. ptr_spec_reject_range_forms.c: drop the `(void)m;` of the row-pointer parameter in `row_add` and
    `row_addr` (it draws its own rejection).
 5. ptr_spec_local_array_pairs.cpp and its _wrong twin: the forms are REFUSED in C++ too (one verdict across
    modes: the encoder refuses an ordering or a difference of two addresses of one object at constant
    offsets): they become pin rows (a .cpp pin, or rows in ptr_spec_reject_static_pairs.c if that file's
    header allows c++20 for them); delete the two files.
 6. ptr_spec_apply_offset_check_wrong.c: its L26 is the ensures of the PURE function `tail_sum`, and a pure
    function's own contract is closed to `p + c` arguments (M4.5f1): restructure so that the contract-position
    application `sum_to(p + 1, n - 1)` stands in an ORDINARY function's requires or ensures (and the same in
    the positive ptr_spec_check_base_offsets.c if it has the same shape); add one pin row for the pure
    function's own contract if no file has it.
 7. ptr_spec_diff_compare_wrong.c: `(q - p) + 1 == k` prints TWO `overflow` errors at L9 (the difference's row
    and the addition's, two messages): register both rows (the harness counts errors).
 8. ptr_spec_elem_atom_zero.c: `use_first` fails `postcondition` at L28 for a reason that is not Part C's (the
    same program written with owns_range(p, 1) fails identically on the base). Find the reason with single-file
    runs and repair the PROGRAM so that it verifies and still exercises `owns(p[0])` at a call: you may run
    `<lane>/build/cerastes verify <file> --std=c23` with the local lane
    /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local (it stands at e2-edg50, the
    closed composition: today's accepted language, so write the probe with owns_range(p, 1) instead of
    owns(p[0])), single files only, nothing else there. Say what the reason was.
 9. The files the probe marked WAITS or "waits for C4" are not touched now. But check each against the record
    once more for a program fault of its own that the loud site hides (the kind items 1 to 8 show): a returned
    pointer that may be one past the end, a bodiless function with no caller, an `int` where a difference is
    `long`, a `(void)` of an array or row, a pure function's own contract holding a new form.
10. A NEW pin row: `(p + i)->x` in a contract is rejected (M8): `requires(owns_range(p, n) && n > 1 &&
    (p + 1)->x == 0)` over a `struct S *p` (unsupported_annotation by the probe's text; unsure).
11. `--check-headers` over the whole set in a scratch copy; check_here.py; native.sh over the changed
    positives; the count; the registered-rows table of every changed file; the Flips C list unchanged or its
    changes.
Report 4 (build/m4.5e2/test-mutator-report-4.md): the corrections under question 160 as one list (file, old
row or program fault, new, reason); item 8's reason; item 9's findings; the count; the rows still unsure. State
file ready for a fresh instance (which copies the set into tests/ and doc/, applies Flips C and runs the set
once when the orchestrator names the joined build).
