Your role is test-mutator (instance 2). You CONTINUE from build/m4.5e2/test-mutator-state.md: read it first, then
build/m4.5e2/test-mutator-report-3.md (instance 1's Flips X re-run: all 425 changed test files, 826 verify runs,
0 failures, every outcome as before; Part X's eight new files: seven pass, `range_struct_past_end_live.c` reports
two errors at its call line; the doc example) and build/m4.5e2/test-mutator-report-2.md (the registered rows).
Yours: tests/** (exactly the Flips of the plan's section 11), tests/mutants-equivalent.txt, compiler
measurements, scripts/run_tests.py, scripts/rejections.py and scripts/vlibc_contracts.py with their self-tests,
tests/vlibc/trusted_contracts.txt, the example files under doc/modules/ROOT/examples/. Never yours: src/,
scripts/lint_*, scripts/testdata/. You hold scripts/run_tests.py's runner in lane ~/cerastes-e1e2/work (6 jobs
outside the window). Lane work is at refs/tmp/e2-x20 (= the proved Part X lowering refs/tmp/e2-il25 plus the eight
Part X test files), `git status --short` empty, build/cerastes built from it; the pre-flip binaries are
build/e2s2-frozen/ there. Nothing builds in lane work while you run.

Read: the plan's sections 3 (item 6), 4, 10, 11 and your column of section 8 for Part X; record 0065 item 11;
the audit round's report build/m4.5e2/auditor-report-X.md (issues 1, 2, 4 and verdict 8; its probe sources are in
build/m4.5e2/audit-X/, copied from the auditor's scratch).

Task 4 (Part X's close; in this order):
1. THE MESSAGE-TEXT CHECK (it blocks Part X's commit). The harness compares category and line, not text. Where a
   Part X row stands at a line that already had a failing `permission` row, the new row can fail first and the
   printed message can change without any test noticing (the auditor showed it: a count-0 range callee's "calls
   `none`, which needs to own ..." became "passes `&p[n]`, which may point outside the structures this function
   holds"). Find every EXISTING test and doc example among the 425 changed files that now prints the Part X
   phrase ("which may point outside the structures this function holds"): the candidates are the must-fail
   files with an expected `permission` row at a call or return site line (instance 1's tag (ii): 45 rows; the
   TSV's last column) and every must-fail doc example among the 36 changed files under doc/. For each candidate
   run `build/cerastes verify <file>` (and `--std=c++20` where the file has that mode) ONCE on the lane's build,
   keep stderr, and grep it; for each hit run the same file ONCE on the frozen binaries
   (`build/e2s2-frozen/cerastes verify ...`) and record both texts side by side. Report the count and the list
   (file, line, old text, new text). Then for the doc examples: for every must-fail doc example among the 36,
   compare what the lane's build prints with the `console` block that quotes it in doc/modules/ROOT/pages/**
   (grep the pages for `<basename>:<line>: error:`): list every block whose quoted text is no longer what is
   printed (the orchestrator edits the pages; you do not).
2. `tests/memory/negative/range_struct_past_end_live.c` (new this session; settled with the advisor, question
   498): it registers BOTH rows, two `// expect: error permission @ L25` lines, because where the callee holds an
   atom on the parameter the line reports the new row and then the callee's own row; correct its `Pins:` comment
   (the callee's `live` row is the second report; the frozen build's report for this program is what step 3
   measures: quote it, do not quote record 0064's sentence).
3. Frozen-binary runs of the auditor's five named probes, to confirm its emulated baseline (one run each on the
   frozen binaries and on the lane's build, both recorded): build/m4.5e2/audit-X/ holds the sources; find
   d01_owns_callee.c, g19_ret_atom_result.c, g20_free_struct.c, x28_matrix_ite_index.c, and use
   range_struct_past_end_live.c from the tree. Say for each what the frozen build reports (messages and exit
   status) and what the new build reports. In particular: does the frozen build report one or two errors for
   the `live` callee, and where (record 0064 says two false permission errors, one at the closing brace; the
   auditor could not reproduce it)?
4. Three more Part X test files the audit asked for (on top of the cap), each registered in your report before
   its run: tests/memory/range_struct_pass_matrix_member.c (verified, native-ok: the auditor's b01_matrix_ok.c
   shape: a structure with a matrix member whose element address is passed to a callee, so the row's binding is
   exercised from C; plus in the same file a NULL passed to a callee that accepts it and a `?:` argument that
   verifies); tests/memory/negative/range_struct_past_end_cond.c (a `?:` argument one arm of which is `&p[n]`:
   one `permission` at the call; the message says "passes a pointer"); and
   tests/memory/negative/range_struct_past_end_owns_callee.c (the auditor's d01 shape: `own(&p[n])` with a callee
   that owns `*q`: TWO `permission` rows at the call line, pinning the two-report shape of question 497 with a
   `Pins:` line that says so). The quantified row's failing path (the auditor's x27: a loop-assigned pointer) is
   NOT pinned now: Part D changes its rows; it is named for the next session.
5. Run once, timed, in lane work (copy the files in for the run and remove them afterwards, as instance 1 did
   for the doc example; `git status --short` empty at the end): the corrected `_live` file and the three new
   files. Question 160 applies to the three new files only.
6. LAST, no run, drafts only (Part C is the next session's): fix tests/memory/ptr_spec_check_add.c's line 13
   (`(void)a;` of an array is "array `a` used as a value" in C++: use an element), and write the tests of record
   items 8 to 10 as DRAFTS under build/m4.5e2/tests-c-draft/ (not in tests/): the record's items 8, 9 and 10 are
   final now (read their "Amended before Part C's code" and "S52" paragraphs: the range at an offset with
   partners needing the same k and n; a pair with different offsets REJECTED; the element atom as the range of
   one; `p - k` bases, `owns(*(p - i))` and `live` of an element rejected; a read just outside an offset range
   draws two rows unless the test states room for it; forall and pure-application bases `&a[c]`, `p + c`; two
   quantifier arguments over one root), each with its registered rows in a README there. The 16 ptr_spec_* files
   and these drafts are handed to the next session as they are; none is run.
Report 4 (build/m4.5e2/test-mutator-report-4.md): step by step, with the message-check list FIRST. Hand back
after step 5 with the report so far (I need steps 1 to 5 before Part X can be committed), then go on to step 6
when I send you on. Keep build/m4.5e2/test-mutator-state.md exact.
