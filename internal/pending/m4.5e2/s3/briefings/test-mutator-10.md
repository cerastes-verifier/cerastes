[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation.]

Your role is test-mutator (instance 10). Yours: tests/** (exactly the Flips of the plan's section 11),
tests/mutants-equivalent.txt, compiler measurements, scripts/run_tests.py, scripts/rejections.py and
scripts/vlibc_contracts.py with their self-tests, tests/vlibc/trusted_contracts.txt, the example files under
doc/modules/ROOT/examples/. Never yours: src/, scripts/lint_*, scripts/testdata/, doc/modules/ROOT/pages/.

You continue from build/m4.5e2/test-mutator-state.md; read it first (section "Task 10": the set is IN THE TREE,
uncommitted: 98 new tests under tests/memory/ and tests/memory/negative/, 6 doc examples, Flips C applied),
then build/m4.5e2/test-mutator-report-9.md and build/m4.5e2/auditor-report-C-c.md, sections T1, T2 and the
notes (audit round three on the joined tree; its probe sources and outputs: build/m4.5e2/audit-C-c/, and in
the local lane /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local/build/audit-C-c/
st-out/ the output of every staged file, READ ONLY: never write into that worktree).

THE AUDITOR'S T1: THE NEW TESTS ARE NOT GREEN IN scripts/run_tests.py although the session's end-to-end probes
called them MATCH (the probes compared sets of categories and lines and never read warnings):
 (a) FIFTEEN files print the front end's warning #550-D ("variable ... was set but never used") with no
     `frontend-warning` row, which the harness reports as a failure: positives ptr_spec_check_add.c,
     ptr_spec_check_base_offsets.c, ptr_spec_diff_operations.c, ptr_spec_global_const_offset.c,
     ptr_spec_order_do_once.c, ptr_spec_static_neighbours.c (c++20 each); negatives
     ptr_spec_check_add_wrong.c, ptr_spec_diff_operations_wrong.c, ptr_spec_order_members_wrong.c,
     ptr_spec_reject_diff_operands.c, ptr_spec_static_neighbours_wrong.c (c++20), ptr_spec_order_do_once_
     wrong.c, ptr_spec_reject_static_pairs.c, ptr_spec_static_neighbours_vars_wrong.c (both modes); the doc
     example pointer_order_statement_error.c (both modes).
 (b) negative/ptr_spec_offset_struct_range_short_wrong.c prints TWO `permission` errors at L33 and two at
     L42 against one registered row each.

Task 11, in the tree (tests/ and doc/modules/ROOT/examples/; no commit):
 1. T1 (a): REPAIR THE PROGRAMS so that no warning is printed (the variable is used: returned, or read in a
     later statement; tests are warning-free by the harness's rule; do NOT add a `frontend-warning` row to
     silence a test of this session), keeping every registered row's line number (if a line must move,
     re-register and list it under question 160). To see what the harness says you may run SINGLE FILES
     through it ON THE LOCAL LANE'S BUILD, not the session worktree's (the il-analyst is rebuilding there,
     so its binary may be half-built at any moment): the lane
     /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local stands at the joined tree
     refs/tmp/e2-edg56, built: `cd <lane> && . build/env.sh && python3 scripts/run_tests.py -v <the absolute
     path of the test file in the session worktree>` (one file per call; TMPDIR OUTSIDE both worktrees:
     /tmp/claude-1000/s/074123931779/scratchpad). If the harness refuses a path outside its tree, copy the
     file into the lane's build/e2s3-tm10/ (the one directory you may create and write in the lane; never
     its tests/, src/ or build/e2s3-base/) and run it from there. For the sixteen files of T1 and the new
     files of item 3 only, each at most three times; a file with a call of a `reads` range or element at an
     offset may be refused by the harness's LINT step (the owner's open question 532): that is expected and
     is reported, not repaired.
 2. T1 (b): the second `permission` error at L33 and at L42: read both messages (the lane's st-out): if the
     two errors are the record's (a range of structures reports the range and "(the member `x` of every
     element)": two rows by the zero-offset precedent: name the existing test that has the same pair), register
     two rows per line (question 160: a new file's row count); if the second error is not explained by a
     precedent, STOP on this file and describe it (it would be the lowering's matter).
 3. THE AUDITOR'S T2: C-LEVEL TESTS FOR THE RULES OF RECORD 0065 ITEM 10 THAT HAVE ONLY SELF-TEST CASES
     (invariant 2). New files in the set's naming, every `expect:` row registered from the auditor's
     observed outcome on the audited build (its probes ran in both modes: audit-C-c/a/ and b/: a6_check_pos.c,
     a7_wf.c, a9_*.c, b1_apply_contract.c, b2_apply_check.c, b3o_n_ok1.c, b4_apply_quant.c, b6*.c: cut your
     tests from them and say which probe each function comes from):
     - a quantifier at an offset in a LOOP INVARIANT (positive and twin), and a READING application at an
       offset in a loop invariant: ONE application per invariant (the auditor's note N2: two applications
       over one local array in one invariant do not finish in 300 s, at offset zero too: do not write that);
     - the argument's own `out-of-bounds` row at a quantifier and at an application (`a + 5` over `int a[4]`);
     - the FRAMING `permission` row of a quantifier and of an application at an offset (a read below and one
       past a held range);
     - the flag row (`uninitialized`) of a quantifier at an offset in a check;
     - a quantifier at an offset in an ENSURES (positive; twin: the body breaks it);
     - a `pure` callee with a quantified clause applied at an offset where the clause indexes every read
       (the auditor's b4/b5f shapes: positive and twin). NOT the b5a/b5b/b5d shape (a read the bound
       variable does not index): the checker's refusal for it is being built: write the three pin rows for
       it (`rejected`, at the application's line; tag unsure: say so) in a pin file.
 4. Owed since earlier instances: a pin for `CERASTES_OWNING_N(n)` on a parameter beside
     `cerastes_owns_range(p + 1, n)` on the same parameter (the auditor's round C-b probes
     build/m4.5e2/audit-C-b/r/r46.c, r47.c: refused by the encoder; take the tag and line from the lane's
     build/audit-C-b/ outputs if they are there, else unsure); the three `// <- here` markers of the lifted
     rows L26, L33, L45 in tests/memory/negative/range_struct_reject_later.c go (a comment; the rows are
     already gone); pins for V1's spellings (a constant negative offset the checker's evaluator cannot
     compute: `p + (-1 >> 1)`, `p + (-(1 << 3))`, and in a .cpp pin an enumerator inside an operator
     `p + (QM + 0)`): the checker's refusal is being built: `rejected` at the atom's line, tag unsure.
     STILL NOT: `1 + p` as an argument (question 539).
 5. `python3 scripts/run_tests.py --check-headers` over the tree; native.sh over new and changed positives;
     check_here.py over new and changed negatives; `git status --short tests/ doc/modules/ROOT/examples/`
     and `git diff --stat -- tests/` in the report; the merged question-160 list extended.
 6. NOT in this instance: the one timed run of the whole set. Bring its command in your state file up to
     date (the new files included).
Report 10 (build/m4.5e2/test-mutator-report-10.md): item 1's repairs file by file with the harness's verdict
after the repair; item 2's decision with the two messages quoted; item 3's files in full with their rows and
the probe each comes from; item 4; the counts.
