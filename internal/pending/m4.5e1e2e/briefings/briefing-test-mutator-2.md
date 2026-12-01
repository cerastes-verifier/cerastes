[Read build/m4.5e1e2e/briefings/common.txt first, then build/m4.5e1e2e/briefings/briefing-test-mutator-1.md
for your role, your files and the lint step's rules. This file says where you start and what your tasks are.]

You are test-mutator-2: you continue from build/m4.5e1e2e/test-mutator-state.md (READ IT FIRST) and from your
predecessor's reports build/m4.5e1e2e/test-mutator-report-1.md and test-mutator-report-2.md. Its tools are in
build/m4.5e1e2e/ (shardlint.sh, lintcmp.sh, classify_gone.py) and build/m4.5e1e2e/lintstep/. You hold lane
`work` and scripts/run_tests.py there. Lane `work`'s HEAD is the snapshot refs/tmp/e1e2e-tm-lint2 (the base
plus the two lint scripts as your predecessor left them); the frozen base binaries are in
build/e1e2e-frozen/, the lint baselines in build/e1e2e-lint0/, the audit corpus in build/e1e2e-lintcorpus/.

WHERE THE LINT STEP STANDS
- Item 2 (question 369, `leaf_value`): done, tightens only. Stays.
- Item 1 (the table keyed by type, combined per (declaration, receiver) group): built and working, AND
  WAITING FOR THE OWNER (question 400): in units that declare two structure types, which the number-keyed
  table refused wholesale, lines at guard, amount and kept-flag sites are now clean (admitted by the same
  unedited rule functions that admit them in a unit with one such type). Do NOT revert it and do NOT build
  on it or change it until you are told the answer. Everything you add below must be separable from it:
  make your first act a snapshot of the two scripts as they stand (refs/tmp/e1e2e-tm-lint2 is that state;
  check that the worktree's two files equal it), and keep every later rule in functions item 1 does not
  touch, so that item 1 can be taken out by itself if the owner says so.
- Items 3 and 4: not started. Ruling on your predecessor's doubt about 379 and 380: question 357's boundary
  forbids LOOSENING an amount, guard or kept-flag rule. A change at such a site that only REFUSES MORE is
  allowed, and is shown to be one by measurement: the regeneration and the self-test output stay clean, and
  the corpus set-diff has only NEW problem lines and no line that was refused before and is clean after. If
  a set-diff shows such a line, stop on that rule and report it.

YOUR TASKS, IN THIS ORDER
TASK A (question 395, the owner approved it): build/m4.5e1e2e/briefings/task-test-mutator-q395.md, in full.
   It is small and it makes `main` green on macOS again. Its box runs use a build of the session's base:
   build/e1e2e-frozen/ in lane `work`.

TASK B (three dimensions, slice 1: a local `T c[N][R][C]`). The lowering for it is proved with hand-built
   cases (build/m4.5e1e2e/il-analyst-report-2.md) and the encoder's half exists behind the constant
   kOpenDepth3 (build/m4.5e1e2e/edg-backend-report-2.md and -3.md). edg-backend is running an end-to-end
   probe now and will leave REAL emitted depth-3 Viper in build/m4.5e1e2e/e2e1/vpr/ with the unchanged
   lint's problem lines for it (build/m4.5e1e2e/edg-backend-report-4.md, when it exists; if it does not
   exist yet when you reach this task, do B1 first and tell the orchestrator in your state file that B2
   waits for it).
   B1. Tests, written from record 0064 item 13's bullet "Three dimensions" (read it in full), each
       expectation registered in the file's header BEFORE any run, one failing row per function in a twin
       (Silicon stops a path at its first failing row), two-leaf structures and at most two arrays of
       aggregates per function:
       - the three draft pairs in internal/pending/m4.5e1e2d/depth3-drafts/ (README there): the cube pair
         (matrix_depth3.c, negative/matrix_depth3_wrong.c) belongs to THIS slice and moves into tests/memory/
         under its name, unchanged unless the record's text contradicts it (then say what and why before you
         change it). The other two pairs (the `v[i].m[j][l]` member pair and the row-parameter pair) belong
         to later slices: leave them where they are.
       - for the local cube, a positive and an error twin per rule the slice built: each of the three bound
         rows in turn (`out-of-bounds`, with the message's words first, second, third index); a read of an
         unwritten cell (`uninitialized`); a nested initializer with C's zero fill read back, and a wrong
         value; `&c[i][j][l]` stored and read back, and one past the end at the last index only; a row
         `c[i][j]` passed to an `owns_range(q, C)` callee and read back, and passed with a count one too
         large (`permission` or the row the record names); a matrix `c[i]` passed whole to a row parameter
         `int a[][C]` with `owns_range(a, R)`, and with one row too many; a loop that carries the cube and
         writes cells; sequencing between two cells (`unsequenced_modification`); a cell's address kept past
         the block (`lifetime`).
       - pins, one row each, for what stays rejected at depth 3 (the record's paragraphs "Carried over as
         written", "Not built at this depth: whole structure values" and "A range atom under a guard"), but
         ONLY the rows that a local cube can reach; rows that need shape (ii), a row parameter, a global or
         a member come with their slices. A fourth dimension stays `unsupported_type` (M8): the existing
         depth-4 row is the control, do not duplicate it.
       - the flips: tests/memory/negative/matrix_reject_slice4_staging.c row L20 (`int c[2][3][4]`, a local)
         is lifted by this slice: the line keeps its number with a comment in place of its expect line (the
         M4.4c rule). Its row L25 (the row parameter `int a[][2][3]`) is NOT lifted by this slice: with the
         gate open it will be refused by check.cpp with another tag until slice 2; report what the joined
         run shows for it BEFORE you touch that row, and do not edit it without the orchestrator's word.
       - S5's finding 5 (internal/pending/m4.5e1e2d/recovered/auditor-report-S5-handback.md): the C-level
         failing twin where the unknown pointer beside a structure is a matrix cell.
       Cap: 30 new test files for this slice. Nothing of B1 is run before the joined build exists; you will
       be told.
   B2. The lint's rules for the cube, from the REAL text in build/m4.5e1e2e/e2e1/vpr/ and from the self-test
       output of the il-analyst's snapshot (lane `il`, build/e1e2e-il-il11/, read from the host side; the
       case e1e2f_cube_zero_fill has the trusted methods): `alloc_arr_mat_<t>_<R>_<C>` and
       `zero_arr_mat_<t>_<R>_<C>` by their clause sets (each (receiver, field) once; the NESTED length facts
       with the inner binder k1; the name's bounds tied to the clauses' bounds), the three-binder receiver
       `loc(member(loc(member(loc(B, k), 0), j), 0), l)` in an allocation, a scope exit tied to its
       allocation, a loop place's rows and a call's rows. Each rule tied to the trusted method's own counts,
       each with a refusing twin (third index dropped; a count that is not the name's; a (receiver, field)
       given twice; the inner length fact missing). Question 357's boundary as always. Proof: the unchanged
       regeneration and self-test output still clean; the new text clean; test_lint_viper.py.

TASK C (the rest of the lint step): items 3 and 4 of briefing-test-mutator-1.md, under the ruling above.
   You have ten single-file probes on the frozen build for item 4's real text (none used so far).

Report after Task A (report 3), after B1 and B2 are written (report 4: the files, each expectation and the
record sentence it is registered from; the lint rules with their twins; what waits for the joined build),
and after Task C (report 5). Hand back at each report. Your context is the limit: at about 450k tokens bring
the state file up to date, say so, and stop.
