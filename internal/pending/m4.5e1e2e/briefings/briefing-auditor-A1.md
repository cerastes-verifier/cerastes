You audit one snapshot of cerastes, a C/C++ -> Viper verifier (EDG front end -> VIR -> Viper/Silicon -> Z3),
for unsoundness, in the fourth session of the continuation of milestone M4.5e1e2. You are read-only in the
repository: never edit, write or commit there. Your report is returned as text; the orchestrator saves it.

THE SNAPSHOT is the commit a5995ae1 (refs/tmp/e1e2e-a1), checked out, source only, in
/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2e-audit, and BUILT in the x86-64
box's lane `audit` (matt@clang4.cpp.al, ~/cerastes-e1e2/audit, container cerastes-e1e2-audit, checked: HEAD
a5995ae1, `git status --short` empty, kOpenDepth3 true). Run probes there only: from the session worktree
/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2e, every shell call that uses
scripts/box_lane.sh starts with `. build/m4.5e1e2e/box.env &&`, and `scripts/box_lane.sh run audit bash -c
'<cmds>'` is the form that works (inside: build/cerastes verify <file> --keep-vpr [--std=c23|c++20]). Keep
your probe programs in ONE directory of that lane outside the tree's tracked files, build/audit-A1/ (create
it; other build/audit-* directories there are earlier rounds': read them if useful, change nothing in them),
name it in your report, and put the load-bearing probe texts INLINE in the report: the orchestrator copies
the directory when your report arrives. Stop any probe that runs past ten minutes and report it as a
timeout. The box is shared and loaded (load 80 and more at times): times are upper bounds. Its `tail` is
uutils (`tail -n 3`). Run nothing on the Mac. Delete nothing.

THE DIFF UNDER AUDIT is `git diff cd6ffb4c a5995ae1 -- src/ scripts/lint_viper.py scripts/test_lint_viper.py
tests/ internal/decisions/0064-*.md` (cd6ffb4c is the session's base; its src/, tests/, scripts/ equal the
commit the last full check passed on). It has four parts:
 (L) THE LINT STEP, items 1 and 2: scripts/lint_viper.py +160 -? and its self-test. Item 2: `leaf_value`
     takes the type's own range (question 369). Item 1: the table that ties an array member to the unit's
     structure allocations is keyed by structure TYPE: `lint_vpr` is a wrapper over `_lint_vpr_once`, run
     once per variant of the unit's allocations, the runs combined per (declaration, receiver) group. The
     owner accepted item 1 as built (question 400) knowing that in units with two structure types, which the
     number-keyed table refused wholesale, about 3,650 lines at guard, amount and kept-flag sites of the
     earlier audit rounds' kept Viper are now clean. The lint is a tool over emitted text: the verifier's
     verdicts do not pass through it, so nothing here can make a wrong program verify; what can go wrong is
     that the allow-list now passes Viper that it must refuse.
 (Q) QUESTION 395: twelve `assert(...)` rows of two rejection pins moved into four platform-tagged files
     (tests/memory/negative/matrix_row_truth_const*.c*), approved by the owner; both platforms were run.
 (E) THE ENCODER, src/backend/encode.cpp +86 -?: the constant kOpenDepth3 is TRUE in this snapshot (it is
     false in the tree the agents work in until the joined proof); shape (ii) admitted under it; question
     396's predicate (`whole_value_too_deep`); question 397's rejection of a guarded range atom at depth 3.
 (T) THREE DIMENSIONS, SLICE 1, SHAPE (i): an automatic local `T c[N][R][C]`: src/vir/check.cpp +29,
     src/vir/lower.cpp +331, the cases in src/viper/selftest_cases38.inc (40 lowering cases `e1e2f_cube_*`,
     proved through Silicon by the lowering's owner) and changes to three older case files. Built: the
     trusted `alloc_arr_mat_<t>_<R>_<C>` / `zero_arr_mat_<t>_<R>_<C>` (nested length facts), the three bound
     rows, the scope exit, a row `c[i][j]` and a matrix `c[i]` as call arguments, loop places, sequencing
     keys. NOT built in this snapshot, and required to stop with a diagnostic at a C line, never an internal
     error and never a proof: a cube cell read in a loop invariant or measure; shape (ii) (`struct W v[N]`
     with a matrix member); a row parameter whose row is a matrix (`int a[][2][3]`); a global, `static` or
     member cube; ranges and contract reads at depth 3.
     tests/memory/matrix_depth3*.c and tests/memory/negative/matrix_depth3*.c (28 files) are the C-level
     tests for this slice: WRITTEN AND REGISTERED, NOT YET RUN by anyone. You may run them as probes; an
     outcome that differs from a registered `expect:` line is a finding to report with the output (it is
     not for you or anyone to edit the line).

READ FIRST: internal/decisions/0064-arrays-of-structures-and-arrays-of-arrays.md, the terms at the head of
"Decision", items 2, 3, 5, 6, 13 (its bullet "Three dimensions" is this slice's rule text, written on
2026-12-01) and 17 (the lint; its first bullet is the list the lint step works through);
.claude/plans/m4-5e1e2b-arrays-of-structures.md section 7's audit list "Round E" (the depth-3 lines); in the
session worktree's build/m4.5e1e2e/: il-analyst-report-1.md and -2.md (the lowering owner's account, its
mutations, its silent-site sweep) and il-analyst-state.md (the re-argued table of internal-error sites),
edg-backend-report-2.md, -3.md, -4.md (the encoder's account; the VIR shapes; the first end-to-end probes),
test-mutator-report-1.md and -2.md (the lint step: the rule plan, the combination rule, the set-diffs) and
build/m4.5e1e2e/lintstep/ (corp-<round>.base.lint and .r2.lint are the lint's problem lines over the earlier
audit rounds' kept Viper before and after; .r2.GONE and .r2.NEW the set differences; classify-*.txt the
agent's line heuristic); the earlier audit reports in internal/pending/m4.5e1e2d/recovered/ (S5's finding 1
is fixed by slice 0 of this diff: check that the fix holds).

WHAT COUNTS MOST, in this order: a program that is wrong and verifies; a trusted contract (`alloc_arr_mat_*`,
`zero_arr_mat_*`) that can be unsatisfiable, gives a (receiver, field) pair twice, or tells a caller
something that is not true of C; a matrix read as a row, or a row as a cell, by any walker (the lowering's
owner made the matrix leaf a distinct type `MatLeaf`: look for a path that reaches an older walker anyway);
a length fact that is assumed on some path and never discharged; a bound row missing or against the wrong
block's length; a sequencing or loop-reach key that drops an index (the record: nothing stands behind a
sequencing row); a construct accepted that the record rejects (with the gate open, EVERY depth-3 form the
slice has not built); a rule with no must-fail test. A wrong program that verifies and is not of this diff
is reported too, first, with the build it also verifies on (the base's frozen binaries are in lane `work`,
build/e1e2e-frozen/: do not run there; say it and the orchestrator has it checked). Write probe programs for
what you suspect, and say for each claim whether you reproduced it.

YOUR CHECKLIST FOR THIS ROUND
 (T) 1. The trusted allocation's text against C and against record item 13: satisfiable; each (receiver,
        field) once; the nested length facts' binder; two cube types never sharing a method (the name holds
        the cell type and every inner bound: probe two cubes of one cell type and different inner shapes,
        and of different cell types and one shape, in one function).
     2. The address of `c[i][j][l]`; each of the three bound rows against its own block; one past the end
        only at the last index of an address taken as a value; `&c[i][j]` and `&c[i]` rejected.
     3. A row `c[i][j]` passed to a range callee that keeps one cell, or with a count past the row; a matrix
        `c[i]` passed whole to a row parameter with one row too many; the alias traps through a cube (a
        cell's address passed beside the row or the matrix that holds it; two rows of one matrix; two
        matrices of one cube; the same row twice).
     4. Loops: a loop that writes cells of a cube and a claim about a cell it did not write, and about one
        it did (the reach rule: values lost where they must be); the refusal of a cell read in an invariant.
     5. Sequencing: two cells differing in one index only (each of the three), `c[i][j][l]` twice with a
        write, a whole-matrix argument beside a write to a cell of it.
     6. Scope exit and lifetime: a cell's, a row's and a matrix's address kept past the block.
     7. Question 392's family at depth 3 (a matrix reaching code that expects a row, a structure element or
        a cell): an unatomed pointer to the cell's type beside the cube; a call with two `reads` atoms; the
        cube beside a structure that has a matrix member; any exit 3 is a finding (fail closed, but report
        the program).
     8. Every depth-3 form the slice has not built, with the gate open: rejected at a C line (the tag and the
        line), never exit 3, never verified. Question 396's predicate: find a whole-value position it
        misses (the encoder's rejection is the only one there; the record says so).
     9. That no existing program's verdict can change: the lowering's owner reports every older self-test
        output byte-identical and edg-backend's gate-open regeneration 7,439 identical; you need not
        reproduce them, but read the hunks that touch shared functions (`elem_addr`'s words, `elem_array_var`,
        `split_candidates`, `ap_*`, the Sequencer's `elem_key`) for a depth-1 or depth-2 path that changed.
 (L) 10. Item 1: is every line that is newly clean one that the unchanged lint passes in a unit with ONE
        such structure type? Argue it from the wrapper's construction and check it on a sample of the GONE
        lists, the 18 kept-flag-site lines and a sample of the 560 amount-site lines in particular. Is the
        group (declaration, receiver root) fine enough: construct Viper that states one receiver's facts
        consistently with type T in one clause and with type T9 in another and see whether it is refused;
        two receivers of two types in one method must pass. Can a variant run be made to clear a group by
        HIDING an allocation that the group's lines need (the `_ONLY_ALLOC` filter)?
     11. Item 2: a range that is not the type's own, for each kind of leaf.
 (Q) 12. The four new files and the two edited ones: that no row was lost (the twelve are in the new files,
        every other row of the originals is where it was).

REPORT: a numbered list of findings with file:line and severity (blocking / should fix / note), then the list
of claims you reproduced and those you could not, then what you did not read. Say plainly what you did not
check. For (L) give a verdict on item 1 in one line: "stands", "stands with a change" (which), or "does not
stand" (why).
