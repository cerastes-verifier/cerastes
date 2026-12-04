# Audit A5r (M4.5e2 session 4): scoped re-read of the freeze's fix round, snapshot f62b4e46 (refs/tmp/e2-s4-frz2)
(Saved by the orchestrator; probes copied to build/m4.5e2/s4/audit-A5r/.)
VERDICT: NOT CLEAN, on one point (issue 1). Everything else A5 raised holds as built. ~22 of 35 minutes.
1. BLOCKING: a Viper string literal hides `[A, B]` from the item 15 (a) rule. STRING_LITERAL_RE (:390, used :12468)
   strips "[^"\n]*" per line; split_source (:436-467) strips comments without knowing strings; Silicon's string literal
   (FastParser.scala:444, annotations :446) may span lines and hold /* or //. Repro A (multi-line string) and B
   (`@a("x /*") true && [false, true] && @b("*/ y") true`) on array_literal_decay.c.c23.vpr:56: frozen lint "1 files
   clean, 1 warnings", exit 0 (the allow-list text, marked, at a warning position); the committed lint (f5ed560b) refuses
   that finding (exit 1); Silicon with `assert false` after the call: both mutants verify, the base fails. The encoder
   never writes a string or an annotation (no `"` in the 8,188 files of final/regen; no `"` or `@` in A5's 8,098).
   Fix: one G rule refusing any `"` in src.code, never marked; delete STRING_LITERAL_RE; refusing `@` costs nothing;
   must-fail tests for both repros.
2. Should fix (OLDER than the fix round, same root cause): a string hides `inhale` from the invariant-4 rule:
   `@a("x //") inhale false` or `@a("x /*") inhale false  // */` after :154: 0 refusals, 0 warnings; Silicon verifies a
   later `assert false`; a plain `inhale false` is refused. Issue 1's fix closes it; add a must-fail test.
3. Should fix (tests): the string branch of the bracket rule has no test (test_lint_viper.py:21196 has only comments).
4. Should fix or ruling: range_lens_members is G in the table (lint-classes.md:150 "G, shared so G") but its own texts
   print as warnings through lint_range_length_facts, range_atom_row_problem, block_row_problem (record 0067 item 14
   says so; the table row and item 15 (c) do not). Repro e2c3b5_x3b_range_below_ok.vpr:90 `== 1)` -> `== 5)`: 0
   refusals, 2 warnings. All at checked positions of bodied methods: not a soundness hole. Mark the row a split line or
   decorate the function.
5. Note: a G check used as a predicate inside an R helper is invisible to the registration (_is_struct_wf_guarded_lens
   :7647-7662 in block_clause_problem :7723, :7741); no G text is marked; positions checked.
6. Note: _G_TEXTS is a module global (:324) cleared at each lint_vpr (:12328): a threaded in-process caller could mark
   a G text; none exists today.
7. Note: _row_position_ok's docstring (:12866-12869) still lists an exhale as a warning position.
8. Note: A5's issue 6 remainder unchanged (tearDownModule compares counts only).
9. Note: perm(...) conjuncts still warning-only (A5: Silicon rejects perm in a postcondition; not re-run).
Checks: issue 1 fixed for every spelling except strings (839/839 `[false, true]` conjuncts refused over 150 files);
issue 2 fixed (0 warning-only of 704 over 400 files; 366 not caught as before); issue 3 fixed for every function A5
named (call-graph scan); issue 4 fixed; U4 as built; second keyword as built; r_rows.txt = the table's R set (126 rows,
G 94, R 32); sweep: 23,472 mutants at assumed positions, 13,438 caught by the unfrozen lint, all still refused; 47
freeze tests OK.
