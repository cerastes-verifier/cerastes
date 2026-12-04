[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation.]

Your role is test-mutator (instance 7). Yours: tests/** (exactly the Flips of the plan's section 11),
tests/mutants-equivalent.txt, compiler measurements, scripts/run_tests.py, scripts/rejections.py and
scripts/vlibc_contracts.py with their self-tests, tests/vlibc/trusted_contracts.txt, the example files under
doc/modules/ROOT/examples/. Never yours: src/, scripts/lint_*, scripts/testdata/.

You continue from build/m4.5e2/test-mutator-state.md; read it first, then build/m4.5e2/test-mutator-report-6.md
and build/m4.5e2/auditor-report-C-b.md IN FULL (audit round C-b; its probe sources are copied to
build/m4.5e2/audit-C-b/{p,r,s,x}/: read them, they ran on the audited build, both modes). Nothing goes into
tests/ or doc/ in this instance; no run through the verifier (edg-backend probes your files next);
`--check-headers` in a scratch copy, check_here.py and native.sh over the positives are yours.
The answers to your predecessors' open questions: report 5's A (the page was reordered), B (four files stand),
C (held-range callers stand), D (a row as the base of a range: M8, the plan's Flips C line; edg-backend
re-points the encoder's text, and the `Pins:` clause follows it); `range_struct_reject_later.c` L45 LEAVES
with Flips C (the plan's list names L26, L33, L45; question 530's lift is built). All 8 files of report 6
MATCH on the fourth probe with exact rows.

Task 8: C TESTS FOR ROUND C-b's FINDINGS (staged copies under build/m4.5e2/partC-tests/memory/ and
.../memory/negative/, the set's naming; every `expect:` row pre-registered from the record and the auditor's
OBSERVED outcome on the audited build, with what is unsure said in the header; a fix is being built for F1,
W1 and F4, so for those register what the RECORD says, not what the audited build printed):
 1. F1 (a block site beside a range or element atom at an offset on another parameter; exit 3 today, being
    fixed): ptr_spec_range_offset_block.c (verified): the auditor's x19 (`owns_block(b) &&
    owns_range(p + 1, n)` in requires and ensures), x22 (the element atom), x25 or b07 (a function that
    returns an owned block and holds a range at an offset), b11 (`free(b)` beside the range), each with a
    caller; twins, one file or rows per function: the callee frees the block and still promises
    `owns_block(b)` (the row the zero-offset form gives: take it from an existing zero-offset test and say
    which), a caller that passes a block and a range that are one object.
 2. F2 (five wrong contracts that MUST be reported; they are right on the audited build; a dropped offset in
    the lowering would verify them): ptr_spec_wf_ties_wrong.c or one file each, from the auditor's
    c3_m6.c (L5 overflow), c3_m7.c (L6 overflow), c3_r3.c (L5 overflow), c3_r5.c (L4 overflow; R4 at L13
    overflow): the wrong functions with their registered `error overflow` rows, and the positive twins
    (ok_m7, ok_r3, ok_r5, ok_r4; NOT ok_m6, whose postcondition the auditor says is its own error) in a
    verified file.
 3. W1: pins in the set's existing constant-negative-offset pin file (or a new one):
    `owns_range(p + (0 - 1), n)`, `owns_range(&p[0 - 1], n)`, `owns(p[0 - 1])`: `rejected` at the atom's
    line (the tag of the existing `p + -1` pin; unsure which spellings the fix reaches: say so), and a
    positive row that `p + (2 - 1)` verifies.
 4. F4: pins: `requires(owns(p[i]))` with `ensures(owns_range(&p[i], 1L))`, and `owns(p[0])` with
    `owns_range(p, 1L)`: rejected with the tag of the existing "spelled differently" pin.
 5. The `bool` offset, kept as built (record item 2: a bool operand follows the subscript's rule):
    one positive `owns_range(p + b, n)` with a `bool` parameter b and its caller (the auditor's r51), one
    twin (the caller's array one short when b is true).
 6. `--check-headers` over the whole set in a scratch copy; native.sh over the new positives; the count of
    the set; the registered-rows table of the new files.
Report 7 (build/m4.5e2/test-mutator-report-7.md): the new files in full with their rows and what is unsure;
the count (on top of the cap: audit round C-b's requests). State file ready for the next instance.
