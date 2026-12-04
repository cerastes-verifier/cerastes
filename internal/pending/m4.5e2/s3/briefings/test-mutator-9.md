[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation.]

Your role is test-mutator (instance 9). Yours: tests/** (exactly the Flips of the plan's section 11),
tests/mutants-equivalent.txt, compiler measurements, scripts/run_tests.py, scripts/rejections.py and
scripts/vlibc_contracts.py with their self-tests, tests/vlibc/trusted_contracts.txt, the example files under
doc/modules/ROOT/examples/. Never yours: src/, scripts/lint_*, scripts/testdata/, doc/modules/ROOT/pages/.

You continue from build/m4.5e2/test-mutator-state.md; read it first (section "Task 9": the copy recipe and
Flips C stated exactly), then build/m4.5e2/test-mutator-report-8.md and build/m4.5e2/edg-backend-report-14.md
(THE JOIN is made: the session worktree's src/ is the joined tree of Part C, built; the joined proof's
rejection corpus differs from the baseline in exactly the rows Flips C names; the SIXTH END-TO-END PROBE ran
all 98 staged files, the 6 doc examples and the 4 pin copies on it: 210 of 212 runs MATCH).

Task 10: THE SET GOES INTO THE TREE (the session worktree; no commit: the orchestrator commits):
 1. ONE correction first, in the staged copy (question 160; a file new this session):
    negative/ptr_spec_reject_negative_constants_folded.c: the probe prints the three rejections at the
    registered lines L11, L18, L25 with the tag `cerastes-unsupported_expression` (the checker's refusal of a
    constant-valued negative offset), not the registered `cerastes-unsupported_annotation`: re-register the
    tag, with the reason in the header.
 2. THE COPY, by your state file's recipe: the 98 files into tests/memory/ and tests/memory/negative/; the 6
    doc examples into doc/modules/ROOT/examples/memory/; the pin copies over their tests/ originals
    (global_array_reject_expressions.c, array_rows_reject_forms.c, array_struct_reject_loop_pointer.c:
    only the `Pins:` line differs: show the diff of each; range_struct_reject_later.c: see 3).
 3. FLIPS C, exactly the plan's section 11 line "C:" and the owner's answer to question 501, and nothing
    else: plain `rm` (never `git rm`, never a wildcard: each file by name) of the ten files
    tests/memory/negative/{array_reject_element_atom.c, range_reject_address_in_contract.c,
    forall_reject_base_address.c, forall_reject_base_arithmetic.c, reject_pure_argument_address_in_check.c,
    reject_pure_argument_address_in_contract.c, reject_contract_pointer_add.c, reject_range_at_offset.c,
    reject_range_at_element_address.c, ptr_arith_reject_pure_arg.c} (check each path first: if one of them
    lives elsewhere, say where; if a golden or a companion file belongs to one, say so and remove it with it);
    range_struct_reject_later.c: the rows L26, L33 and L45 leave (the joined proof shows exactly these three
    gone and L39, L58, L67, L74 unchanged), by the mechanics of your state file (line numbers held), with its
    `Pins:` line re-pointed. NO OTHER existing test's `expect:` line changes: after the copy,
    `git diff --stat -- tests/ doc/modules/ROOT/examples/` and `git status --short tests/ doc/` go into the
    report in full, and every MODIFIED (not new, not deleted) file is named with its diff.
 4. Checks you run, all local, none through Silicon: `python3 scripts/run_tests.py --check-headers` over the
    real tree (the twin rule and the headers of every test); `python3 scripts/test_run_tests.py` (the
    harness self-test); native.sh over the new positives once more from their final paths; check_here.py
    over the new negatives; that every `include::example$memory/...[tag=source]` of
    doc/modules/ROOT/pages/memory.adoc, annotations.adoc and error-messages.adoc (the orchestrator's pages,
    uncommitted: read them, do not edit them) names a file that now exists with that tag (list the six).
 5. NOT in this instance: the one timed run of the set through the verifier (`run_tests.py` over the new
    files): it waits for the third audit round's fixes and for the owner's answer to question 532 (the
    Viper lint refuses the amount line of a call of a `reads` range at an offset, so tests with that call
    shape would fail the lint step of the harness). Write the exact command of that run into your state
    file (the file list from `git status`, the timing wrapper of session 2, the lock, 8 jobs), and say which
    of the new tests you EXPECT the lint step to refuse today (the call of a `reads_range(p + k, n)` or
    `reads(p[i])` callee: name each file by reading the programs).
Report 9 (build/m4.5e2/test-mutator-report-9.md): item 3's `git status` and diffs; item 4's outputs; item 5's
command and list; the final counts (new tests by directory, removed tests, modified tests).
